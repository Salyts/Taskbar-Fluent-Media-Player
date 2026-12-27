// Tests the progress colors: "played>rest|progress" in text, backgrounds, the taskbar, the visualizer and the color picker.
#include "common.h"
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("progress.txt", "w");
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    try {
        WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = inst; wc.lpszClassName = L"progt"; RegisterClassW(&wc);
        HWND wnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"progt", L"", WS_POPUP | WS_VISIBLE, 40, 40, 900, 900, nullptr, nullptr, inst, nullptr);
        auto mgr = winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
        winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource src;
        auto native = src.as<IDesktopWindowXamlSourceNative>(); native->AttachToWindow(wnd);
        HWND island = nullptr; native->get_WindowHandle(&island); SetWindowPos(island, nullptr, 0, 0, 900, 900, SWP_SHOWWINDOW);
        StackPanel page; page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 32, 32, 32 })); page.Padding({ 16, 16, 16, 16 }); page.Spacing(14); page.RequestedTheme(ElementTheme::Dark);
        page.VerticalAlignment(VerticalAlignment::Top); page.HorizontalAlignment(HorizontalAlignment::Left); page.Width(760); src.Content(page);
        { TextBlock warm; warm.Text(L"warm"); page.Children().Append(warm); Pump(800); page.Children().Clear(); }
        int checks = 0, bad = 0;
        auto Is = [&](bool ok, const char* what, double got = 0) { checks++; if (!ok) { bad++; fprintf(g_out, "FAILED %s (%.3f)\n", what, got); } };
        auto Set = [&](const wchar_t* k, const wchar_t* v) { auto key = WholeSettingKey(k); if (key.empty()) { fprintf(g_out, "NO KEY %ls\n", k); bad++; } SetSettingOverrideRaw(key, v); };
        auto at = [&](double ratio) { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = true; g_media.isPlaying = false; g_media.title = L"Paper Lanterns at Low Tide"; g_media.artist = L"The Harbor Lights"; g_media.durationTicks = 2000000000ll; g_media.positionTicks = (int64_t)(2000000000ll * ratio); g_mediaPositionTimestamp = std::chrono::steady_clock::now(); };
        auto near1 = [](double a, double b) { return std::abs(a - b) < 0.02; };
        auto edge = [](Brush const& b) { auto g = b.try_as<LinearGradientBrush>(); return g && g.GradientStops().Size() == 4 ? g.GradientStops().GetAt(2).Offset() : -1; };
        const winrt::Windows::UI::Color red{ 255, 255, 0, 0 }, green{ 255, 0, 255, 0 }, blue{ 255, 0, 0, 255 };
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);

        // The value itself
        Is(IsProgressColor(L"255 0 0>0 0 255|progress") && !IsProgressColor(L"255 0 0>0 0 255") && !IsProgressColor(L"255 0 0|progress"), "what a progress color is");
        Is(NormalizeColorText(L"#f00>rgb(0,0,255)|progress$1,2,3>4,5,6") == NormalizeColorText(L"#f00>rgb(0,0,255)") + L"|progress$1 2 3>4 5 6", "typed any way, by theme");
        Is(ParseColorWithSpecialValues(L"255 0 0>0 0 255|progress", 255) == red, "one color of it: what's played");
        winrt::Windows::UI::Color a, b, m; Is(ColorSettingEnds(L"#ff0000>#00ff00>#0000ff|progress", 255, a, b, &m) == 3 && a == red && m == green && b == blue, "three colors, hex too");

        // Its brush, and the song going on
        at(0.25); auto two = ColorSettingBrush(L"255 0 0>0 0 255|progress", 255).as<LinearGradientBrush>(); auto stops = two.GradientStops();
        Is(near1(edge(two), 0.25), "where the song is", edge(two)); Is(stops.GetAt(0).Color() == red && stops.GetAt(1).Color() == red && stops.GetAt(2).Color() == blue && stops.GetAt(3).Color() == blue, "played, then the rest");
        auto three = ColorSettingBrush(L"255 0 0>0 255 0>0 0 255|progress", 255).as<LinearGradientBrush>(); Is(three.GradientStops().GetAt(0).Color() == red && three.GradientStops().GetAt(1).Color() == green && three.GradientStops().GetAt(2).Color() == blue, "a gradient in what's played");
        auto faded = FadedBrush(two, 0.4); auto plain = ColorSettingBrush(L"255 0 0>0 0 255", 255).as<LinearGradientBrush>(); auto up = ColorSettingBrush(L"255 0 0>0 0 255|progress", 255, true).as<LinearGradientBrush>();
        Is(up.StartPoint().Y == 0 && up.EndPoint().Y == 1 && up.EndPoint().X == up.StartPoint().X, "top to bottom");
        for (const double r : { 0.0, 0.6, 1.0, 0.1 }) { at(r); MoveProgressBrushes(nullptr); for (auto const& w : { Brush(two), Brush(three), faded, Brush(up) }) Is(near1(edge(w), r), "it moves along", edge(w)); Is(plain.GradientStops().Size() == 3 && plain.GradientStops().GetAt(1).Offset() == 0.5, "a gradient stays"); }
        at(0); MoveProgressBrushes(nullptr); Is(stops.GetAt(1).Offset() == 0 && stops.GetAt(2).Offset() == 0, "nothing played yet: all the rest");
        at(1); MoveProgressBrushes(nullptr); Is(stops.GetAt(1).Offset() == 1 && stops.GetAt(2).Offset() == 1, "all played");
        Is(ColorSettingBrush(L"255 0 0>0 0 255|progress", 255) == two && ColorSettingBrush(L"255 0 0>0 0 255|progress", 100) != two, "one brush for one color");
        const size_t kept = g_progressBrushes.size(); g_progressSettings++; ColorSettingBrush(L"255 0 0>0 0 255|progress", 255); MoveProgressBrushes(nullptr); Is(kept == 5 && g_progressBrushes.size() == 1, "new settings: only what's asked for again stays", (double)g_progressBrushes.size());
        ColorSettingBrush(L"-2 -2 -2>0 0 255|progress", 255); const auto was = g_progressBrushes.back().brush; g_cachedAlbumPalette.primary = green; g_cachedPaletteHash = 7; Is(ColorSettingBrush(L"-2 -2 -2>0 0 255|progress", 255) != was && g_progressBrushes.size() == 2, "a new album: new colors in the same place", (double)g_progressBrushes.size());

        // The player: text and its background
        at(0.4); Set(L"titleColor", L"255 90 90>255 255 255|progress"); Set(L"artistColor", L"90 200 255>150 150 150|progress"); Set(L"backgroundType", L"gradient"); Set(L"solidColor2", L"40 90 140>70 60 130>30 30 30|progress"); Set(L"solidOpacity", L"100"); Set(L"gradientAngle", L"45"); Set(L"enableTitleScrolling", L"0");
        LoadSettings(); Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left); Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row); Pump(200); RefreshPlayerContents(); Pump(700);
        int moving = 0; std::function<void(DependencyObject const&)> walk = [&](DependencyObject const& o) {
            Brush paint{ nullptr }; if (auto t = o.try_as<TextBlock>()) paint = t.Foreground(); else if (auto p = o.try_as<Panel>()) paint = p.Background(); else if (auto x = o.try_as<Border>()) paint = x.Background(); else if (auto c = o.try_as<Control>()) paint = c.Background();
            if (paint && near1(edge(paint), 0.7)) moving++; for (int i = 0; i < VisualTreeHelper::GetChildrenCount(o); i++) walk(VisualTreeHelper::GetChild(o, i)); };
        at(0.7); MoveProgressBrushes(nullptr); walk(row); Is(moving >= 3, "title, artist and background move", moving); Shot(page, L"progress_player.bmp"); Pump(3000, true);

        // The visualizer
        for (const wchar_t* color : { L"255 0 0>0 0 255|progress", L"255 0 0>0 255 0>0 0 255|progress" }) {
            Set(L"vizEnabled", L"1"); Set(L"vizColorMode", L"solid"); Set(L"vizColor", color); Set(L"vizColorOpacity", L"100"); LoadSettings(); g_vizBaseColorDirty = true; at(0.5);
            Is(VizShowsProgress(IsProgressColor(g_settings.vizColor)), "the visualizer shows it");
            Grid holder; holder.Height(48); auto viz = BuildVisualizerElement(false, false); holder.Children().Append(viz); page.Children().Append(holder); Pump(200); VizApplyFrame();
            const size_t n = g_vizBrushes->size(); auto color1 = [&](size_t i) { return (*g_vizBrushes)[i].as<SolidColorBrush>().Color(); };
            Is(n > 3 && color1(0) == red && color1(n - 1) == blue, "its first bars are played, its last ones not"); Is(wcschr(wcschr(color, L'>') + 1, L'>') ? color1(n / 2 - 1).G > 100 : color1(n / 2 - 1) == red, "up to the middle color", color1(n / 2 - 1).G);
            holder.Children().Clear();
        }

        // Dots and blocks: filled from where the anchor says, flat blocks
        Set(L"vizColor", L"120 200 255"); Set(L"vizBarSize", L"4 4"); Set(L"vizBarCountGap", L"16 2"); page.Children().Clear();
        for (const wchar_t* style : { L"dots", L"blocks" }) for (const wchar_t* anchor : { L"middle", L"bottom", L"top" }) {
            Set(L"vizStyle", style); Set(L"vizAnchor", anchor); LoadSettings(); g_vizBaseColorDirty = true;
            Grid holder; holder.Height(48); auto viz = BuildVisualizerElement(false, false); holder.Children().Append(viz); page.Children().Append(holder); Pump(100);
            for (int b2 = 0; b2 < VIZ_NUM_BANDS; b2++) g_vizBands[b2] = 0.75f - 0.08f * b2; for (int i = 0; i < 40; i++) VizApplyFrame();
            const std::string name = ToUtf8(style) + ", " + ToUtf8(anchor); int lit = 0; bool inRow = true, flat = true;
            for (auto const& column : *g_vizCells) for (size_t k = 0; k < column.size(); k++) {
                lit += column[k].Opacity() == 1; if (!k) continue;
                const double up = Controls::Canvas::GetTop(column[k - 1]) - Controls::Canvas::GetTop(column[k]);
                inRow = inRow && (anchor[0] == L'm' || (anchor[0] == L't' ? up < 0 : up > 0)) && column[k].Opacity() <= column[k - 1].Opacity(); flat = flat && column[k].Height() < column[k].Width();
            }
            Is(inRow, (name + ": filled from its end").c_str()); Is(lit > 8, (name + ": some are lit").c_str(), lit); Is(flat == (style[0] == L'b'), (name + ": its shape").c_str());
        }
        Pump(200); Shot(page, L"progress_cells.bmp"); Pump(3000, true); for (auto& b2 : g_vizBands) b2 = 0; page.Children().Clear();

        // Its popup: the same visualizer, big, in its own colors, the song's controls and the four styles
        g_cachedAlbumPalette.primary = { 255, 190, 70, 160 }; g_cachedAlbumPalette.secondary = { 255, 50, 90, 200 }; g_cachedPaletteHash = 5;
        Set(L"vizColor", L"255 90 160>90 200 255"); Set(L"vizAnchor", L"middle"); Set(L"titleColor", L"0 0 0$255 255 255"); Set(L"artistColor", L"90 90 90$170 170 170");
        for (int run = 0; run < 6; run++) {   // the styles on dark, one on light, one with the music paused
            const bool light = run == 4, playing = run != 5; const wchar_t* style = VIZ_STYLES[run % 4].key; g_testLight = light;
            { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = true; g_media.isPlaying = playing; g_media.title = L"A song"; g_media.artist = L"Someone"; g_media.durationTicks = 2000000000; g_media.positionTicks = 700000000; g_media.thumbnailBytes = run == 2 || run == 4 ? MakeGeneratedCover(L"lanterns2") : std::vector<BYTE>(); g_media.thumbnailHash = run == 2 || run == 4; }
            Set(L"vizStyle", style); LoadSettings(); g_vizBaseColorDirty = true; auto viz = Taskbar::BuildClickableVisualizer(false, false); Is(viz.IsHitTestVisible(), "it takes the click"); page.Children().Append(viz); Pump(200);
            for (int b2 = 0; b2 < VIZ_NUM_BANDS; b2++) g_vizBands[b2] = playing ? 0.85f - 0.07f * b2 : 0.f; for (int i = 0; i < 60; i++) VizApplyFrame();
            Taskbar::ShowVisualizerFlyout(viz); Pump(1200); int on = 0, all = 0, buttons = 0; std::wstring said, words; bool seen = false, stage = false, colors = false;
            for (auto const& pop : VisualTreeHelper::GetOpenPopupsForXamlRoot(page.XamlRoot())) if (auto panel = pop.Child() ? FindChildByName(pop.Child().as<FrameworkElement>(), L"FluentMedia_VisualizerPanel") : nullptr) {
                seen = true;
                std::function<void(DependencyObject const&)> look = [&](DependencyObject const& o) {
                    if (auto b = o.try_as<Button>()) buttons += b.IsEnabled(); if (auto x = o.try_as<TextBlock>()) words += L"|" + x.Text();
                    if (auto b = o.try_as<Controls::Primitives::ToggleButton>()) { all++; if (b.IsChecked().Value()) { on++; said = winrt::Windows::UI::Xaml::Automation::AutomationProperties::GetName(b); } }
                    for (int i = 0; i < VisualTreeHelper::GetChildrenCount(o); i++) look(VisualTreeHelper::GetChild(o, i)); };
                look(panel);
                if (auto grid = FindChildByName(panel, L"FluentMedia_VisualizerStage").try_as<Grid>()) if (auto canvas = grid.Children().GetAt(0).try_as<Controls::Canvas>(); canvas && canvas.Children().Size()) {
                    stage = true; const auto a = g_vizShown[0], z = g_vizShown[g_vizBars->size() - 1]; auto first = canvas.Children().GetAt(0).as<winrt::Windows::UI::Xaml::Shapes::Shape>(), last = canvas.Children().GetAt(canvas.Children().Size() - 1).as<winrt::Windows::UI::Xaml::Shapes::Shape>();
                    if (auto line = first.Stroke().try_as<LinearGradientBrush>()) colors = line.GradientStops().GetAt(0).Color() == a && line.GradientStops().GetAt(line.GradientStops().Size() - 1).Color() == z;
                    else colors = first.Fill().as<SolidColorBrush>().Color() == a && last.Fill().as<SolidColorBrush>().Color() == z;
                    colors = colors && a != z;
                }
                Shot(VisualTreeHelper::GetParent(panel).as<FrameworkElement>(), (L"viz_popup" + std::to_wstring(run) + L".bmp").c_str()); Pump(2000, true);
            }
            Is(seen && all == 4 && on == 1 && said == std::wstring(run % 4 == 0 ? L"Bars" : run % 4 == 1 ? L"Line" : run % 4 == 2 ? L"Dots" : L"Blocks"), "its popup: four styles, the one in use marked", all);
            Is(buttons == 3, "previous, play and next", buttons); Is(words.find(L"|A song|Someone|") != std::wstring::npos && words.find(L"|1:") != std::wstring::npos && words.find(L"|3:20") != std::wstring::npos, ToUtf8(words).c_str()); Is(stage && colors, "the big one has the taskbar's colors");
            Taskbar::ShowVisualizerFlyout(viz); Pump(700); page.Children().Clear();
        }
        g_testLight = false; g_cachedPaletteHash = 0; { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.thumbnailBytes.clear(); g_media.thumbnailHash = 0; } for (auto& b2 : g_vizBands) b2 = 0;

        // The picker
        const std::wstring key = WholeSettingKey(L"titleColor"); xs::s_light = false; SetSettingOverrideRaw(key, L"255 255 255"); page.Children().Clear();
        xs::ColorPickerState st; st.key = key; st.value = L"255 255 255"; auto value = [&] { return GetSettingOverride(key, L""); };
        xs::PickFill(st, xs::FillProgress); Is(value() == L"-1 -1 -1>255 255 255|progress" && st.end == 0, "Progress: the old color is the rest");
        xs::CommitColorEnd(st, L"255 0 0"); Is(value() == L"255 0 0>255 255 255|progress", "the played color picked"); xs::AddMiddleColor(st); Is(value() == L"255 0 0>255 128 128>255 255 255|progress", "a middle color");
        xs::PickFill(st, xs::FillGradient); Is(value() == L"255 0 0>255 128 128>255 255 255", "a gradient of the same colors"); xs::PickFill(st, xs::FillProgress); xs::RemoveMiddleColor(st); Is(value() == L"255 0 0>255 255 255|progress", "and back, without the middle one");
        Is(xs::IsColorValue(value()) && NormalizeColorText(L"255 0 0|progress") == L"255 0 0" && xs::ColorValueName(value()).starts_with(L"Progress: "), "its name"); st.end = 1; xs::PickFill(st, xs::FillSolid); Is(value() == L"255 255 255", "solid again: the color being edited");
        st.dual = true; st.editingDark = true; st.value = L"1 1 1$2 2 2"; xs::PickFill(st, xs::FillProgress); Is(value() == L"1 1 1$-1 -1 -1>2 2 2|progress", "one theme only");
        SetSettingOverrideRaw(key, L"255 90 90>255 255 255|progress"); auto btn = xs::MakeColorButton(key); page.Children().Append(btn); auto panel = xs::MakeColorPickerPanel(key, btn); panel.Visibility(Visibility::Visible); panel.Opacity(1); page.Children().Append(panel); Pump(900); Shot(page, L"progress_picker.bmp"); Pump(4000, true);
        auto fills = [&](const wchar_t* k) { auto of = xs::MakeColorPickerPanel(WholeSettingKey(k), btn); int n = 0; std::function<void(DependencyObject const&)> look = [&](DependencyObject const& o) { if (auto t = o.try_as<TextBlock>(); t && t.Text() == L"Progress") n++; for (int i = 0; i < VisualTreeHelper::GetChildrenCount(o); i++) look(VisualTreeHelper::GetChild(o, i)); }; page.Children().Append(of); Pump(500); look(of); page.Children().RemoveAtEnd(); return n; };
        Is(fills(L"artistColor") == 1, "offered for text"); Is(fills(L"progressBarColor") == 0 && fills(L"miniPlayerSeekBarColor") == 0, "not for the seek bars, which are the progress");
        g_pictureThread = GetCurrentThreadId(); at(0); const size_t before = g_progressBrushes.size(); auto picture = ColorSettingBrush(L"255 0 0>0 0 255|progress", 255); Is(near1(edge(picture), 0.45) && g_progressBrushes.size() == before, "the settings window's pictures stand still");
        fprintf(g_out, "%d checks, %d failed\n", checks, bad);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
