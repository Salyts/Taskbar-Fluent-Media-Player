// Tests the glow and the Glass edge are the size of the player.
#include "common.h"
static const SettingValue NARROW[] = {
#include "narrow_neon.inc"
};
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("glow.txt", "w");
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    try {
    WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = inst; wc.lpszClassName = L"lookt"; RegisterClassW(&wc);
    HWND wnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP | WS_VISIBLE, 40, 40, 900, 900, nullptr, nullptr, inst, nullptr);
    auto mgr = winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
    winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource src;
    auto native = src.as<IDesktopWindowXamlSourceNative>(); native->AttachToWindow(wnd);
    HWND island = nullptr; native->get_WindowHandle(&island); SetWindowPos(island, nullptr, 0, 0, 900, 900, SWP_SHOWWINDOW);
    StackPanel page; page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 32, 32, 32 })); page.Padding({ 16, 16, 16, 16 }); page.Spacing(10); page.RequestedTheme(ElementTheme::Dark);
    page.VerticalAlignment(VerticalAlignment::Top); page.HorizontalAlignment(HorizontalAlignment::Left); page.Width(700);
    src.Content(page);
    struct Case { const char* name; bool theirs; std::vector<std::pair<const wchar_t*, const wchar_t*>> set; };
    std::vector<Case> cases = {
        { "their settings", true, {} },
        { "defaults with the glow", false, { { L"playerGlow", L"1" } } },
        { "glass with the glow", false, { { L"playerGlow", L"1" }, { L"backgroundType", L"glass" } } },
        { "visualizer behind", false, { { L"playerGlow", L"1" }, { L"vizEnabled", L"1" }, { L"vizBehindPlayer", L"1" }, { L"backgroundType", L"solid" } } },
        { "no height limit", false, { { L"playerGlow", L"1" }, { L"playerHeight", L"0 0" }, { L"backgroundType", L"glass" } } },
        { "30 tall with margins", false, { { L"playerGlow", L"1" }, { L"playerHeight", L"30 30" }, { L"playerMarginVertical", L"2 6" }, { L"backgroundType", L"glass" } } },
        { "moved with Player offset", false, { { L"playerGlow", L"1" }, { L"playerOffset", L"120 -6" }, { L"backgroundType", L"glass" } } },   // GitHub #141
        { "hit area as tall as the player", false, { { L"playerGlow", L"1" }, { L"fullHeightHitArea", L"0" }, { L"backgroundType", L"glass" } } },
    };
    { TextBlock warm; warm.Text(L"warm"); page.Children().Append(warm); Pump(800); }
    for (auto& c : cases) {
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
        if (c.theirs) for (auto& d : NARROW) SetSettingOverrideRaw(d.k, d.v);
        for (auto& [k, v] : c.set) { auto key = WholeSettingKey(k); if (key.empty()) fprintf(g_out, "NO KEY %ls\n", k); SetSettingOverrideRaw(key, v); }
        LoadSettings(); g_mediaButtons = { {MediaButtonType::Previous, MediaCommand::Previous}, {MediaButtonType::PlayPause, MediaCommand::PlayPause}, {MediaButtonType::Next, MediaCommand::Next} };
        g_media.hasMedia = true; g_media.isPlaying = true; g_media.title = L"Christmas Special.mkv"; g_media.artist = L"";
        Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left); row.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 40, 40, 150 }));
        Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row);
        Pump(150); RefreshPlayerContents(); Pump(700);
        fprintf(g_out, "%s: %.0f x %.0f\n", c.name, player.ActualWidth(), player.ActualHeight());
        auto rect = [&](FrameworkElement const& e) { auto p = e.TransformToVisual(player).TransformPoint({ 0, 0 }); char b[96]; sprintf(b, "x %.1f y %.1f w %.1f h %.1f", p.X, p.Y, e.ActualWidth(), e.ActualHeight()); return std::string(b); };
        const auto want = rect(FindMediaChild(L"FluentMedia_OuterBorder")); fprintf(g_out, "  the player: %s\n", want.c_str());
        auto check = [&](const char* what, FrameworkElement const& e) { if (!e) return; e.Visibility(Visibility::Visible); e.UpdateLayout(); auto r = rect(e); fprintf(g_out, "  %s %s: %s\n", r == want ? "ok" : "FAILED", what, r.c_str()); };
        check("glow", FindMediaChild(L"FluentMedia_Glow")); check("glass edge", FindMediaChild(L"FluentMedia_GlassEdge")); check("background", FindMediaChild(L"FluentMedia_Background"));
        for (auto const& ch : player.Children()) if (auto cv = ch.try_as<Canvas>()) check("visualizer behind", cv);
    }
    Shot(page, L"glow.bmp"); Pump(5000, true);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
