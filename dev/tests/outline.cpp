// Tests the progress bar as the player's outline.
#include "common.h"

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("outline.txt", "w");
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    int checks = 0, bad = 0;
    try {
    WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = inst; wc.lpszClassName = L"lookt"; RegisterClassW(&wc);
    HWND wnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP | WS_VISIBLE, 40, 40, 700, 900, nullptr, nullptr, inst, nullptr);
    auto mgr = winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
    winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource src;
    auto native = src.as<IDesktopWindowXamlSourceNative>(); native->AttachToWindow(wnd);
    HWND island = nullptr; native->get_WindowHandle(&island); SetWindowPos(island, nullptr, 0, 0, 700, 900, SWP_SHOWWINDOW);
    StackPanel page; page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 32, 32, 32 })); page.Padding({ 16, 16, 16, 16 }); page.Spacing(12); page.RequestedTheme(ElementTheme::Dark);
    src.Content(page);
    { TextBlock warm; warm.Text(L"warm"); page.Children().Append(warm); Pump(800); }

    auto at = [](double ratio) { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = true; g_media.isPlaying = false; g_media.durationTicks = 2000000000ll; g_media.positionTicks = (int64_t)(2000000000ll * ratio); g_mediaPositionTimestamp = std::chrono::steady_clock::now(); };
    struct Case { const char* name; double ratio; std::vector<std::pair<const wchar_t*, const wchar_t*>> set; };
    const std::vector<Case> cases = {
        { "defaults, a quarter", 0.25, {} },
        { "a pill, two colors, 60%", 0.6, { { L"cornerRadius", L"50%" }, { L"progressBarColor", L"255 45 149>0 229 255" }, { L"progressBarHeight", L"3" }, { L"backgroundType", L"solid" } } },
        { "square, 85%", 0.85, { { L"cornerRadius", L"0" }, { L"progressBarColor", L"255 180 60" } } },
        { "the start", 0.0, {} },
        { "the end", 1.0, { { L"progressBarColor", L"120 220 140" } } },
        { "margins, with the glow and text line on", 0.5, { { L"playerGlow", L"1" }, { L"playerHeight", L"30 30" }, { L"playerMarginVertical", L"2 6" }, { L"progressBarDisplayMode", L"text_line" } } },
        { "thick", 0.4, { { L"progressBarHeight", L"20" }, { L"cornerRadius", L"50%" } } },
    };
    for (auto& c : cases) {
        auto check = [&](const char* what, bool ok, double got) { checks++; if (!ok) { bad++; fprintf(g_out, "FAILED %s: %s (%.2f)\n", c.name, what, got); } };
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
        auto set = [](const wchar_t* k, const wchar_t* v) { auto key = WholeSettingKey(k); if (key.empty()) fprintf(g_out, "NO KEY %ls\n", k); SetSettingOverrideRaw(key, v); };
        set(L"showProgressBar", L"1"); set(L"progressBarPosition", L"outline");
        for (auto& [k, v] : c.set) set(k, v);
        LoadSettings(); g_mediaButtons = { {MediaButtonType::Previous, MediaCommand::Previous}, {MediaButtonType::PlayPause, MediaCommand::PlayPause}, {MediaButtonType::Next, MediaCommand::Next} };
        g_media.title = L"Paper Lanterns"; g_media.artist = L"Low Tide"; at(c.ratio);
        Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left);
        ForgetPlayerHandles(); Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row);
        Pump(150); RefreshPlayerContents(); RefreshMainProgressBar(); Pump(500);
        auto& o = g_progressOutline; auto body = FindMediaChild(L"FluentMedia_OuterBorder").as<FrameworkElement>();
        if (!o.host) { check("built", false, 0); continue; }
        const auto p = o.host.TransformToVisual(body).TransformPoint({ 0, 0 });
        check("sits on the player", std::abs(p.X) < 0.1 && std::abs(p.Y) < 0.1 && std::abs(o.host.ActualWidth() - body.ActualWidth()) < 0.1 && std::abs(o.host.ActualHeight() - body.ActualHeight()) < 0.1, o.host.ActualHeight());
        const double t = o.played.StrokeThickness(); 
        double x0 = 1e9, y0 = 1e9, x1 = 0, y1 = 0; auto point = [&](winrt::Windows::Foundation::Point q) { x0 = std::min(x0, (double)q.X); y0 = std::min(y0, (double)q.Y); x1 = std::max(x1, (double)q.X); y1 = std::max(y1, (double)q.Y); };
        for (auto const& s : o.played.Data().as<PathGeometry>().Figures().GetAt(0).Segments()) { if (auto l = s.try_as<LineSegment>()) point(l.Point()); else point(s.as<ArcSegment>().Point()); }
        check("the line stays inside", std::abs(x0 - t / 2) < 0.1 && std::abs(y0 - t / 2) < 0.1 && std::abs(x1 - body.ActualWidth() + t / 2) < 0.1 && std::abs(y1 - body.ActualHeight() + t / 2) < 0.1, y1);
        check("never over the buttons", t <= 6, t);
        const double shown = o.length - o.played.StrokeDashOffset() * t;
        check("filled as far as the song", std::abs(shown - o.length * c.ratio) < 0.5, shown / o.length);
        check("nothing at the start", (o.played.Visibility() == Visibility::Visible) == (c.ratio > 0), c.ratio);
        check("no glow over it", !FindMediaChild(L"FluentMedia_Glow"), 0);
        check("no straight bar", !g_mainProgressFillRef, 0);
        // The song goes on, the player gets wider
        at(0.75); RefreshMainProgressBar(); const double was = o.length, wide = body.ActualWidth();
        player.Width(player.ActualWidth() + 60); Pump(120);
        check("longer with a wider player", std::abs(o.length - was - 2 * (body.ActualWidth() - wide)) < 0.5 && o.length > was, o.length - was);
        check("still as far as the song", std::abs(o.length - o.played.StrokeDashOffset() * t - o.length * 0.75) < 0.5, o.played.StrokeDashOffset());
        at(c.ratio); RefreshMainProgressBar();
        ShowProgressOutline(o, c.ratio);
    }
    {   // hidden without a song, and the straight bar as before
        auto check = [&](const char* what, bool ok) { checks++; if (!ok) { bad++; fprintf(g_out, "FAILED %s\n", what); } };
        g_settings.progressBarHideIdle = true; { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = false; } RefreshMainProgressBar(); check("hidden without a song", g_progressOutline.host.Visibility() == Visibility::Collapsed);
        at(0.3); RefreshMainProgressBar(); check("back with one", g_progressOutline.host.Visibility() == Visibility::Visible);
        g_settings.progressBarHideIdle = false; g_settings.progressBarPosition = ProgressBarPosition::UnderBoth; ForgetPlayerHandles();
        Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left); Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row); Pump(200); RefreshPlayerContents(); RefreshMainProgressBar(); Pump(300);
        check("the straight bar still fills", g_mainProgressFillRef && !g_progressOutline.host && std::abs(g_mainProgressFillRef.RenderTransform().as<ScaleTransform>().ScaleX() - 0.3) < 0.01);
    }
    {   // The round handle: hidden until the pointer comes, then on the line where the song is, whole at both ends
        auto check = [&](const char* what, bool ok, double got = 0) { checks++; if (!ok) { bad++; fprintf(g_out, "FAILED handle: %s (%.2f)\n", what, got); } };
        for (const bool top : { false, true }) for (const double ratio : { 0.0, 0.45, 1.0 }) {
            g_settings.progressBarKnob = true; g_settings.progressBarHeight = 2; g_settings.progressBarPosition = top ? ProgressBarPosition::AboveBoth : ProgressBarPosition::UnderBoth; g_settings.progressBarColor = L"255 40 70"; at(ratio); ForgetPlayerHandles();
            Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left); Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row); Pump(200); RefreshPlayerContents(); RefreshMainProgressBar(); Pump(300);
            auto knob = g_mainProgressKnob; check("there", (bool)knob); if (!knob) continue;
            check("hidden", knob.Opacity() == 0, knob.Opacity());
            const double w = g_mainProgressFillRef.ActualWidth(), d = knob.ActualWidth(); const auto p = knob.TransformToVisual(g_mainProgressFillRef.Parent().as<UIElement>()).TransformPoint({ 0, 0 });
            check("at the song's place", w > 50 && d == 10 && std::abs(p.X - std::clamp(ratio * w - d / 2, 0.0, w - d)) < 1, p.X);
            check("on the line", std::abs(p.Y + d / 2 - g_mainProgressFillRef.ActualHeight() / 2) < 1, p.Y);
            knob.Opacity(1);   // for the photo
        }
        g_settings.progressBarSeekable = false; { auto bar = BuildMainProgressBar(); check("not on a bar that can't be dragged", bar && !g_mainProgressKnob); }
        g_settings.progressBarSeekable = true; g_settings.progressBarKnob = false; { auto bar = BuildMainProgressBar(); check("off", bar && !g_mainProgressKnob); }
    }
    Shot(page, L"outline.bmp"); Pump(5000, true);
    {   // its settings: only what an outline uses
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
        SetSettingOverrideRaw(WholeSettingKey(L"showProgressBar"), L"1"); SetSettingOverrideRaw(WholeSettingKey(L"progressBarPosition"), L"outline"); SetSettingOverrideRaw(WholeSettingKey(L"progressBarViz"), L"1"); LoadSettings();
        page.Children().Clear(); xs::s_light = false; SetSettingOverrideRaw(xs::ACCENT_KEY, L"57 193 253"); xs::s_pagePanel = page;
        for (const auto& cat : CollectSettingsForDisplay()) if (cat.label == L"Progress bar") xs::BuildPage(cat);
        Pump(600); Shot(page, L"outlinepage.bmp"); Pump(5000, true);
    }
    fprintf(g_out, "%d checks, %d failed\n", checks, bad);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
