// Tests the text takes the next song's width.
#include "common.h"
static const SettingValue NARROW[] = {
#include "narrow_neon.inc"
};
static const wchar_t OLD_SETTINGS[] =
#include "old_settings.inc"
;
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("glide.txt", "w");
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
        { "no fixed width", 0, { { L"playerWidth", L"0 0" } }, L"" },
        { "no fixed width, not scrolling", 0, { { L"playerWidth", L"0 0" }, { L"enableTitleScrolling", L"0" } }, L"" },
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
        for (const wchar_t* song : { L"Hi", L"A much longer song title", L"Mid length", L"Episode 04 - Test.mkv" }) {
            { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.title = song; } RefreshPlayerContents(); Pump(1200);
            auto box = FindMediaChild(TEXT_CONTAINER_NAME); auto tb = FindMediaChild(TITLE_BLOCK_NAME); const double w = box.ActualWidth(), want = tb.ActualWidth();
            fprintf(g_out, "  %s song %ls: box %.0f, title %.0f, held width %.0f, glide %s\n", std::abs(w - want) < 2 ? "ok" : "STUCK", song, w, want, box.Width(), g_trackChangeSb ? "still there" : "done"); }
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
    {   // Settings someone copied out of an older build: they're all taken, and the title keeps its room from song to song
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
        const int taken = SettingsUI::xs::ImportSettingsText(OLD_SETTINGS); LoadSettings();
        fprintf(g_out, "%s old settings: %d taken, title up to %d, position %d\n", taken > 300 && g_settings.textAreaMaxWidth == 100 && g_settings.position == PlayerPosition::TaskbarAfterWidgetsRight ? "ok" : "FAILED", taken, (int)g_settings.textAreaMaxWidth, (int)g_settings.position);
        g_media.title = L"First song"; g_media.artist = L"Someone";
        Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left); Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row);
        Pump(150); RefreshPlayerContents(); Pump(900);
        for (auto [song, by, playing] : std::initializer_list<std::tuple<const wchar_t*, const wchar_t*, bool>>{ { L"First song", L"Someone", true }, { L"", L"", false }, { L"A much longer title than fits in there", L"Somebody Else", true }, { L"Hi", L"X", true }, { L"Another rather long song title", L"Someone with a long name too", true } }) {
            { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.title = song; g_media.artist = by; g_media.isPlaying = playing; } RefreshPlayerContents(); Pump(700);
            auto box = FindMediaChild(TEXT_CONTAINER_NAME); TextBlock probe; probe.FontSize(14); probe.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold()); probe.Text(song); probe.Measure({ 9999, 99 });
            const double w = box.ActualWidth(), want = std::min(100.0, (double)probe.DesiredSize().Width);
            fprintf(g_out, "  %s old settings, song %ls: %.0f wide of %.0f, player %.0f\n", w >= want - 2 ? "ok" : "FAILED", song, w, want, player.ActualWidth()); }
    }
    Shot(page, L"glideA.bmp"); Pump(50);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
