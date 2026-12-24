// Tests the player showing only its cover, and the morphing cover.
#include "common.h"
static const SettingValue NARROW[] = {
#include "narrow_neon.inc"
};
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("peek.txt", "w");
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
        { "peek, no fixed width", 0, { { L"playerWidth", L"0 0" }, { L"playerPeek", L"1" }, { L"morphArtShape", L"1" } }, L"" },
        { "peek, 250 at most", 0, { { L"playerWidth", L"0 250" }, { L"playerPeek", L"1" }, { L"morphArtShape", L"1" } }, L"" },
    };
    { TextBlock warm; warm.Text(L"warm"); page.Children().Append(warm); Pump(800); }
    for (auto& c : cases) {
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
        for (auto& d : NARROW) SetSettingOverrideRaw(d.k, d.v);
        
        for (auto& [k, v] : c.set) { auto key = WholeSettingKey(k); if (key.empty()) fprintf(g_out, "NO KEY %ls\n", k); SetSettingOverrideRaw(key, v); }
        LoadSettings(); g_mediaButtons = { {MediaButtonType::Previous, MediaCommand::Previous}, {MediaButtonType::PlayPause, MediaCommand::PlayPause}, {MediaButtonType::Next, MediaCommand::Next} };
        g_media.hasMedia = true; g_media.title = L"Episode 04 - Test.mkv"; g_media.artist = c.artist;
        Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left);
        Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row);
        Pump(150); RefreshPlayerContents(); Pump(900);
        const double full = player.ActualWidth();
        for (int i = 0; i < 2; i++) {
            ApplyPlayerPeek(false, true); Pump(700); const double shut = player.ActualWidth(); ApplyPlayerPeek(true, true); Pump(700); const double open = player.ActualWidth();
            fprintf(g_out, "  %s peek: full %.0f, closed %.0f of %.0f, open %.0f\n", std::abs(open - full) < 2 && std::abs(shut - PlayerPeekWidth()) < 2 ? "ok" : "STUCK", full, shut, PlayerPeekWidth(), open);
        }
        FrameworkElement art{nullptr};
        auto walk = [&](auto&& self, DependencyObject const& o) -> void { if (auto f = o.try_as<FrameworkElement>(); f && winrt::unbox_value_or<winrt::hstring>(f.Tag(), L"") == L"FluentMediaArtContainer") art = f; for (int i = 0; i < VisualTreeHelper::GetChildrenCount(o); i++) self(self, VisualTreeHelper::GetChild(o, i)); };
        walk(walk, player);
        if (art) { const double own = art.ActualWidth(); MorphArtBox(art, own + 24); Pump(60); const double early = art.ActualWidth(); Pump(1200); const double end = art.ActualWidth();
            fprintf(g_out, "  %s cover: own %.0f, starts %.0f, ends %.0f\n", std::abs(end - own) < 1 && early > own + 1 ? "ok" : "STUCK", own, early, end); }
        else fprintf(g_out, "  no cover\n");
 for (auto const& b : *g_vizBars) b.Height(6 + 3 * (int)((size_t)winrt::get_abi(b) / 16 % 7)); Pump(100);
        auto box = [&](const wchar_t* n) { auto e = FindMediaChild(n); if (!e) { fprintf(g_out, "  %ls -\n", n); return; }
            auto p = e.TransformToVisual(player).TransformPoint({ 0, 0 }); fprintf(g_out, "  %-32ls x %6.1f y %6.1f w %6.1f h %6.1f vis %d\n", n, p.X, p.Y, e.ActualWidth(), e.ActualHeight(), e.Visibility() == Visibility::Visible); };
        fprintf(g_out, "%s: %0.f x %0.f\n", c.name, player.ActualWidth(), player.ActualHeight());
        box(TEXT_CONTAINER_NAME); box(TITLE_BLOCK_NAME); box(ARTIST_BLOCK_NAME); box(PREV_BTN_NAME); box(NEXT_BTN_NAME);
        { auto view = FindMediaChild(TITLE_SCROLL_VIEW_NAME); auto text = FindMediaChild(TEXT_CONTAINER_NAME); auto prev = FindMediaChild(PREV_BTN_NAME); auto shownEl = view ? view : text;
          auto l = [&](FrameworkElement const& e) { return e.TransformToVisual(player).TransformPoint({ 0, 0 }).X; }; const double r = l(shownEl) + shownEl.ActualWidth();
          const bool over = l(shownEl) < l(prev) + 48 && r > l(prev) + 0.5; const bool room = shownEl.ActualWidth() >= 39 || player.ActualWidth() < 200;
          fprintf(g_out, "  %s: title %.0f wide, %d bars of %d\n", over ? "FAILED over the buttons" : room ? "ok" : "FAILED no room", shownEl.ActualWidth(), VizBarCount(), g_settings.vizBars); }
    }
    Shot(page, L"glideP.bmp"); Pump(50);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
