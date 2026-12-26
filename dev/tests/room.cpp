// Tests "Shrink when the taskbar is full" on a stand-in for Windows' taskbar.
#include "common.h"
static int g_checks, g_bad;
static void Check(const char* what, bool ok, double got = 0) { g_checks++; if (!ok) { g_bad++; fprintf(g_out, "FAILED %s (%.1f)\n", what, got); fflush(g_out); } }

struct Taskbar1 {
    Grid root; StackPanel list; Grid tray;
    Taskbar1(bool vertical, double length) {
        root.Name(L"RootGrid"); list.Name(L"TaskbarFrameRepeater"); tray.Name(L"SystemTrayFrameGrid");
        if (vertical) { root.Width(48); root.Height(length); list.HorizontalAlignment(HorizontalAlignment::Stretch); tray.Height(100); tray.VerticalAlignment(VerticalAlignment::Bottom); }
        else { root.Width(length); root.Height(48); list.Orientation(Orientation::Horizontal); tray.Width(120); tray.HorizontalAlignment(HorizontalAlignment::Right); }
        root.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 40, 40, 40 })); tray.Background(SolidColorBrush(winrt::Windows::UI::Color{ 60, 255, 255, 255 }));
        root.Children().Append(list); root.Children().Append(tray);
    }
    void Apps(int n) {
        while ((int)list.Children().Size() > n) list.Children().RemoveAtEnd();
        while ((int)list.Children().Size() < n) { Border b; b.Width(44); b.Height(44); b.Background(SolidColorBrush(winrt::Windows::UI::Color{ 90, 120, 170, 240 })); list.Children().Append(b); }
    }
};

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("room.txt", "w");
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    try {
    WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = inst; wc.lpszClassName = L"lookt"; RegisterClassW(&wc);
    HWND wnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP | WS_VISIBLE, 40, 40, 1040, 900, nullptr, nullptr, inst, nullptr);
    auto mgr = winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
    winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource src;
    auto native = src.as<IDesktopWindowXamlSourceNative>(); native->AttachToWindow(wnd);
    HWND island = nullptr; native->get_WindowHandle(&island); SetWindowPos(island, nullptr, 0, 0, 1040, 900, SWP_SHOWWINDOW);
    StackPanel page; page.Padding({ 20, 20, 20, 20 }); page.Spacing(10); page.RequestedTheme(ElementTheme::Dark); page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 20, 20, 20 })); src.Content(page);
    { TextBlock warm; warm.Text(L"warm"); page.Children().Append(warm); Pump(800); page.Children().Clear(); }
    auto set = [&](const wchar_t* k, const wchar_t* v) { const auto key = WholeSettingKey(k); if (key.empty()) { fprintf(g_out, "NO KEY %ls\n", k); g_bad++; } SetSettingOverrideRaw(key, v); };
    auto song = [](const wchar_t* title, const wchar_t* artist) { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = true; g_media.title = title; g_media.artist = artist; };
    auto looks = [](int n) { for (int i = 0; i < n; i++) { KeepPlayerRoom(nullptr); Pump(400); } };
    auto shown = [](const wchar_t* name) { auto e = FindMediaChild(name); return e && e.Visibility() == Visibility::Visible && e.ActualWidth() > 0; };
    struct Case { const char* name; PlayerPosition at; bool vertical; int fits, full; };   // apps that fit next to the whole player, and that don't
    for (const Case& c : { Case{ "right edge", PlayerPosition::TaskbarRightEdge, false, 6, 18 }, Case{ "middle", PlayerPosition::TaskbarCenterEdge, false, 5, 12 },
                           Case{ "tray", PlayerPosition::TrayLeft, false, 6, 16 }, Case{ "standing, at the bottom", PlayerPosition::TaskbarRightEdge, true, 3, 12 } }) {
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
        set(L"playerMakeRoom", L"1"); set(L"playerWidth", L"160 400"); LoadSettings();
        auto buttons = [] { g_mediaButtons = { { MediaButtonType::Previous, MediaCommand::Previous }, { MediaButtonType::PlayPause, MediaCommand::PlayPause }, { MediaButtonType::Next, MediaCommand::Next } }; }; buttons();
        song(L"Paper Lanterns at Low Tide", L"The Northern Pier"); g_media.thumbnailBytes = MakeGeneratedCover(L"lanterns2"); g_media.thumbnailHash = 1;
        g_sidebarMode = c.vertical;
        Taskbar1 bar(c.vertical, c.vertical ? 760 : 1000); page.Children().Append(bar.root); bar.Apps(c.fits); page.UpdateLayout();
        Grid player = BuildPlayerGrid(); g_playerGrid = player; g_injectionParent = bar.root; g_playerColumn = -1; g_playerInjectedPosition = (int)c.at;
        if (c.at == PlayerPosition::TrayLeft) {   // in the tray, which gets wider with it
            StackPanel row; row.Orientation(Orientation::Horizontal); Border clock; clock.Width(120); row.Children().Append(player); row.Children().Append(clock);
            bar.tray.Width(std::nan("")); bar.tray.Children().Append(row);
        } else {
            if (c.vertical) player.VerticalAlignment(VerticalAlignment::Bottom); else player.HorizontalAlignment(c.at == PlayerPosition::TaskbarCenterEdge ? HorizontalAlignment::Center : HorizontalAlignment::Right);
            player.Margin(EdgeMargin(c.at, bar.root, bar.tray, c.vertical)); bar.root.Children().Append(player);
        }
        Pump(150); RefreshPlayerContents(); UpdateVisibility(); Pump(700);
        auto name = [&](const char* what) { return std::string(c.name) + ": " + what; };
        const double whole = PlayerLength();
        looks(3); Check(name("there's room: it stays whole").c_str(), !g_playerSmall && std::abs(PlayerLength() - whole) < 1, PlayerLength());
        bar.Apps(c.full); Pump(100); KeepPlayerRoom(nullptr); Pump(500);
        const double small = PlayerLength();
        Check(name("full: it shrinks").c_str(), g_playerSmall && small < whole - 60, small);
        Check(name("to the cover and play").c_str(), shown(PLAY_BTN_NAME) && !shown(PREV_BTN_NAME) && !shown(NEXT_BTN_NAME) && FindMediaChild(TEXT_CONTAINER_NAME).Visibility() == Visibility::Collapsed, shown(PLAY_BTN_NAME));
        if (!c.vertical) { auto play = FindMediaChild(PLAY_BTN_NAME); double x = 0, y = 0; LayoutOffsetWithin(play, player, x, y); Check(name("the button is inside it").c_str(), x > 20 && x + play.ActualWidth() <= small + 1, x + play.ActualWidth()); }
        Shot(page, (L"room_" + std::to_wstring((int)c.at) + (c.vertical ? L"v" : L"") + L".bmp").c_str());
        RefreshPlayerContents(); UpdateVisibility(); Pump(100); Check(name("a refresh leaves it small").c_str(), std::abs(PlayerLength() - small) < 1, PlayerLength());
        int changes = 0; bool was = g_playerSmall; for (int i = 0; i < 14; i++) { KeepPlayerRoom(nullptr); Pump(330); if (was != g_playerSmall) { changes++; was = g_playerSmall; } }
        Check(name("and stays that way").c_str(), changes == 0 && g_playerSmall, changes);
        bar.Apps(c.fits); Pump(100); looks(4);
        Check(name("room again: it grows back").c_str(), !g_playerSmall && std::abs(PlayerLength() - whole) < 1, PlayerLength());
        Check(name("with everything").c_str(), (shown(PREV_BTN_NAME) && shown(NEXT_BTN_NAME) && shown(TITLE_BLOCK_NAME)), PlayerLength());
        if (c.at == PlayerPosition::TaskbarRightEdge && !c.vertical) {   // another song while small: its title counts
            Pump(2000); song(L"Ox", L"Io"); RefreshPlayerContents(); Pump(700); song(L"Paper Lanterns at Low Tide", L"The Northern Pier"); RefreshPlayerContents(); Pump(700); Check("a short title, then a long one: all its room", std::abs(PlayerLength() - whole) < 2, PlayerLength());
            song(L"Ox", L"Io"); RefreshPlayerContents(); Pump(700); const double brief = PlayerLength(); bar.Apps(18); Pump(100); KeepPlayerRoom(nullptr); Pump(500);
            const double shut = PlayerGrowth(); song(L"Paper Lanterns at Low Tide", L"The Northern Pier"); RefreshPlayerContents(); Pump(100);
            Check("a longer title while it's small", std::abs(PlayerLength() + PlayerGrowth() - whole) < 3 && brief < whole - 20 && shut < PlayerGrowth(), PlayerLength() + PlayerGrowth());
            set(L"playerMakeRoom", L"0"); LoadSettings(); buttons(); KeepPlayerRoom(nullptr); Pump(500);
            Check("switched off: whole again, over the apps", !g_playerSmall && std::abs(PlayerLength() - whole) < 2, PlayerLength());
        }
        g_playerGrid = nullptr; g_injectionParent = nullptr; page.Children().Clear(); Pump(2100);
    }
    fprintf(g_out, "%d checks, %d failed\n", g_checks, g_bad); fflush(g_out);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
