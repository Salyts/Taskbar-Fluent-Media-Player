// Tests a narrow player: the title has room and stays off the buttons.
#include "common.h"
static const SettingValue NARROW[] = {
#include "narrow_neon.inc"
};
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("narrow.txt", "w");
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
    struct Case { const char* name; int look; std::vector<std::pair<const wchar_t*, const wchar_t*>> set; const wchar_t* artist; };
    std::vector<Case> cases = {
        { "theirs", 0, {}, L"" }, { "theirs, long title song with time", 0, {}, L"Someone" }, { "theirs, visualizer off", 0, { { L"vizEnabled", L"0" } }, L"" },
        { "theirs, title not scrolling", 0, { { L"enableTitleScrolling", L"0" } }, L"Someone" },
        { "theirs, no fixed width", 0, { { L"playerWidth", L"0 0" } }, L"" },
        { "theirs, cover off", 0, { { L"showAlbumArt", L"0" } }, L"" },
        { "theirs, buttons first", 0, { { L"buttonsOrder", L"1" }, { L"infoOrder", L"4" }, { L"vizOrder", L"3" }, { L"albumArtOrder", L"2" } }, L"" },
        { "GitHub #152", 1, { { L"textAreaWidth", L"7 120" }, { L"textAreaHeight", L"0 50" }, { L"textAreaMargin", L"5 5" }, { L"enableArtistScrolling", L"0" }, { L"scrollSpeed", L"1" },
                              { L"vizEnabled", L"1" } }, L"Dikz" },
        { "theirs, 180 wide", 0, { { L"playerWidth", L"180 180" } }, L"" },
    };
    { TextBlock warm; warm.Text(L"warm"); page.Children().Append(warm); Pump(800); }
    for (auto& c : cases) {
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
        if (!c.look) for (auto& d : NARROW) SetSettingOverrideRaw(d.k, d.v);
        
        for (auto& [k, v] : c.set) { auto key = WholeSettingKey(k); if (key.empty()) fprintf(g_out, "NO KEY %ls\n", k); SetSettingOverrideRaw(key, v); }
        LoadSettings(); g_mediaButtons = { {MediaButtonType::Previous, MediaCommand::Previous}, {MediaButtonType::PlayPause, MediaCommand::PlayPause}, {MediaButtonType::Next, MediaCommand::Next} };
        g_media.hasMedia = true; g_media.title = c.look ? L"Best Of Modern Hindi Rap - Sirf Tum (Official Video)" : L"Episode 04 - Test.mkv"; g_media.artist = c.artist;
        Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left);
        Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row);
        Pump(150); RefreshPlayerContents(); Pump(900); for (auto const& b : *g_vizBars) b.Height(6 + 3 * (int)((size_t)winrt::get_abi(b) / 16 % 7)); Pump(100);
        auto box = [&](const wchar_t* n) { auto e = FindMediaChild(n); if (!e) { fprintf(g_out, "  %ls -\n", n); return; }
            auto p = e.TransformToVisual(player).TransformPoint({ 0, 0 }); fprintf(g_out, "  %-32ls x %6.1f y %6.1f w %6.1f h %6.1f vis %d\n", n, p.X, p.Y, e.ActualWidth(), e.ActualHeight(), e.Visibility() == Visibility::Visible); };
        fprintf(g_out, "%s: %0.f x %0.f\n", c.name, player.ActualWidth(), player.ActualHeight());
        box(TEXT_CONTAINER_NAME); box(TITLE_BLOCK_NAME); box(ARTIST_BLOCK_NAME); box(PREV_BTN_NAME); box(NEXT_BTN_NAME);
        { auto view = FindMediaChild(TITLE_SCROLL_VIEW_NAME); auto text = FindMediaChild(TEXT_CONTAINER_NAME); auto prev = FindMediaChild(PREV_BTN_NAME); auto shownEl = view ? view : text;
          auto l = [&](FrameworkElement const& e) { return e.TransformToVisual(player).TransformPoint({ 0, 0 }).X; }; const double r = l(shownEl) + shownEl.ActualWidth();
          const bool over = l(shownEl) < l(prev) + 48 && r > l(prev) + 0.5; const bool room = shownEl.ActualWidth() >= 39 || player.ActualWidth() < 200;
          fprintf(g_out, "  %s: title %.0f wide, %d bars of %d\n", over ? "FAILED over the buttons" : room ? "ok" : "FAILED no room", shownEl.ActualWidth(), VizBarCount(), g_settings.vizBars); }
    }
    Shot(page, L"bugz2.bmp"); Pump(5000, true);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
