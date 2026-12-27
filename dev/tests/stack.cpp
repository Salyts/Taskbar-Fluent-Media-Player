// Tests stacks: several parts in one container, from the setting's text to a stand-in taskbar and the settings rows.
#include "common.h"
static int g_checks, g_bad;
static void Check(const char* what, bool ok, const std::wstring& got = {}) { g_checks++; if (!ok) { g_bad++; fprintf(g_out, "FAILED %s (%ls)\n", what, got.c_str()); fflush(g_out); } }

static int Named(DependencyObject const& n, std::wstring_view prefix) {   // how many of the mod's containers are in there
    int c = 0;
    for (int i = 0; i < VisualTreeHelper::GetChildrenCount(n); i++) {
        auto k = VisualTreeHelper::GetChild(n, i);
        if (auto f = k.try_as<FrameworkElement>(); f && std::wstring_view{ f.Name() }.starts_with(prefix)) c++;
        c += Named(k, prefix);
    }
    return c;
}

static void Texts() {
    auto is = [](const char* what, const std::wstring& got, const wchar_t* want) { Check(what, got == want, got); };
    auto tidy = [](const wchar_t* t) { return StackPart(t, 0, -1); };   // takes the cover out: these have none
    is("read and written the same", tidy(L"clock+weather, stats+battery"), L"clock+weather, stats+battery");
    is("spaces, capitals, unknown words, repeats", tidy(L" Clock + nope+weather+clock ,volume, weather+text,,"), L"clock+weather");
    is("nothing", tidy(L""), L"");
    is("a new stack", StackPart(L"", 5, 4), L"weather+clock");
    is("onto a stack: right after that one", StackPart(L"clock+weather+text", 9, 4), L"clock+weather+volume+text");
    is("from one stack to another", StackPart(L"clock+weather+text, stats+battery", 4, 8), L"clock+text, stats+battery+weather");
    is("the last one left isn't a stack", StackPart(L"clock+weather, stats+battery", 4, 8), L"stats+battery+weather");
    is("the first brings the others", StackPart(L"clock+weather, stats+battery", 5, 7), L"stats+clock+weather+battery");
    is("reordered in its own stack", StackPart(L"clock+weather+text", 4, 10), L"clock+text+weather");
    is("onto its own first", StackPart(L"clock+weather+text", 10, 5), L"clock+text+weather");
    is("the first onto one of its own", StackPart(L"clock+weather+text", 5, 4), L"weather+clock+text");
    is("onto itself: out of it", StackPart(L"clock+weather+text", 4, 4), L"clock+text");
    is("taken out", StackPart(L"clock+weather+text", 4, -1), L"clock+text");
    is("the first taken out", StackPart(L"clock+weather+text", 5, -1), L"weather+text");
    const auto s = ParsePartStacks(L"clock+weather, stats+battery");
    Check("who leads", PartLead(s, 4) == 5 && PartLead(s, 5) == 5 && PartLead(s, 8) == 7 && PartLead(s, 0) == 0);
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("stack.txt", "w");
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    try {
    Texts();
    WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = inst; wc.lpszClassName = L"lookt"; RegisterClassW(&wc);
    HWND wnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP | WS_VISIBLE, 40, 40, 1040, 420, nullptr, nullptr, inst, nullptr);
    auto mgr = winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
    winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource src;
    auto native = src.as<IDesktopWindowXamlSourceNative>(); native->AttachToWindow(wnd);
    HWND island = nullptr; native->get_WindowHandle(&island); SetWindowPos(island, nullptr, 0, 0, 1040, 420, SWP_SHOWWINDOW);
    StackPanel page; page.Padding({ 20, 20, 20, 20 }); page.Spacing(10); page.RequestedTheme(ElementTheme::Dark); page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 20, 20, 24 })); src.Content(page);
    { TextBlock warm; warm.Text(L"warm"); page.Children().Append(warm); Pump(800); page.Children().Clear(); }
    auto set = [&](const wchar_t* k, const wchar_t* v) { const auto key = WholeSettingKey(k); if (key.empty()) { fprintf(g_out, "NO KEY %ls\n", k); g_bad++; } SetSettingOverrideRaw(key, v); };
    for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
    for (auto k : { L"clockWidgetEnabled", L"statsWidgetEnabled", L"batteryWidgetEnabled", L"volumeWidgetEnabled" }) set(k, L"1");
    set(L"partStacks", L"clock+volume+battery"); set(L"clockWidgetPosition", L"taskbar_left_edge"); set(L"clockWidgetBackgroundType", L"solid");
    set(L"clockWidgetBackgroundPadding", L"10 6"); set(L"hideFullscreen", L"0"); LoadSettings();   // a video in full screen on this PC would hide them
    { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = true; }
    auto text = [](int part, const wchar_t* t) { { std::lock_guard<std::mutex> lk(g_textPartsMtx); g_textPartViews[part].text = t; } if (TEXT_PARTS[part].state->grid) PaintTextPart(part, TEXT_PARTS[part].state->grid); };
    text(TEXT_PART_STATS, L"CPU 12%"); text(TEXT_PART_VOLUME, L"40%"); text(TEXT_PART_BATTERY, L"88%");

    auto groups = WantedPartGroups();
    Check("a stack and a part alone", groups.size() == 2 && groups[0].stacked && groups[0].lead == 5 && groups[0].parts == std::vector<int>{ 5, 9, 8 } && !groups[1].stacked && groups[1].lead == 7);

    // On a stand-in taskbar, the way InjectPartGroup does it once it has found the real one.
    Grid root; root.Name(L"RootGrid"); root.Width(1000); root.Height(48); root.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 40, 40, 40 }));
    StackPanel list; list.Name(L"TaskbarFrameRepeater"); root.Children().Append(list);
    Grid tray; tray.Name(L"SystemTrayFrameGrid"); tray.Width(120); tray.HorizontalAlignment(HorizontalAlignment::Right); root.Children().Append(tray);
    page.Children().Append(root); page.UpdateLayout();
    auto put = [&](const PartGroup& g) {
        const DetachedPart& look = DETACHED_PART_TABLE[g.lead];
        DetachedWidgetState& state = g.stacked ? g_partStacks[0] : *look.state;
        if (g.stacked) state.lead = g.lead;
        DetachedContentBuilderFn build = [&](HWND h) { return g.stacked ? BuildPartStack(g.parts, state, h) : look.build(); };
        InjectDetachedWidgetCtx ctx{ build, &(g_settings.*look.bg), g.stacked ? -1 : g.lead, &(g_settings.*look.position), &state, wnd, false };
        PutDetachedWidgetIn(root, &ctx);
        return ctx.success;
    };
    Check("they go in", put(groups[0]) && put(groups[1]));
    UpdateVisibility(); Pump(300);
    DetachedWidgetState& st = g_partStacks[0];
    Check("one container for the three, one for the other", Named(root, L"FluentMediaDetached") == 2 && Named(root, L"FluentMedia_DetachedBackground") == 2);
    auto box = [&](DetachedWidgetState const& d) { double x = 0, y = 0; LayoutOffsetWithin(d.grid, root, x, y); return std::pair{ x, x + d.grid.ActualWidth() }; };
    auto c = box(g_detachedClock), v = box(g_detachedVolume), b = box(g_detachedBattery), all = box(st);
    auto near1 = [](double a, double want) { return std::abs(a - want) < 1.5; };
    Check("side by side, in order, the padding apart", near1(v.first - c.second, 10) && near1(b.first - v.second, 10), std::to_wstring(v.first - c.second) + L" " + std::to_wstring(b.first - v.second));
    Check("the first one's padding around them", near1(c.first - all.first, 10) && near1(all.second - b.second, 10), std::to_wstring(c.first - all.first) + L" " + std::to_wstring(all.second - b.second));
    Check("a widget on that taskbar", TaskbarWndForElement(g_detachedVolume.grid) == wnd);
    int seen = 0; EachPlacedPart([&](const DetachedPart& look, const DetachedWidgetState& at) { seen += &at == &st ? (&look == &DETACHED_PART_TABLE[5] ? 10 : 100) : &at == &g_detachedStats ? 1 : 1000; });
    Check("what's placed: the stack by its first part, and the other", seen == 11, std::to_wstring(seen));
    Shot(root, L"stack_bar.bmp"); Pump(3000, true);

    const double whole = st.grid.ActualWidth(), battery = g_detachedBattery.grid.ActualWidth();
    text(TEXT_PART_BATTERY, L""); UpdateVisibility(); Pump(200);
    Check("one with nothing to show leaves no gap", near1(st.grid.ActualWidth(), whole - battery - 10), std::to_wstring(whole - st.grid.ActualWidth()) + L" " + std::to_wstring(battery));
    text(TEXT_PART_VOLUME, L""); g_settings.clockWidgetOnlyWhenIdle = true; { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.isPlaying = true; } g_playerIdleHidden = false;
    for (int i = 0; i < 3; i++) { UpdateVisibility(); Pump(100); }
    const bool clockGone = g_detachedClock.grid.Visibility() == Visibility::Collapsed;
    Check("all of them hidden: the container too", clockGone && st.grid.Visibility() == Visibility::Collapsed, clockGone ? L"clock hidden" : L"clock shown");
    Check("the other part stays", g_detachedStats.grid.Visibility() == Visibility::Visible);
    text(TEXT_PART_BATTERY, L"88%"); UpdateVisibility(); Pump(100);
    Check("one back: so is the container", st.grid.Visibility() == Visibility::Visible);
    g_settings.clockWidgetOnlyWhenIdle = false;

    RemoveAllDetachedContainers(); Pump(100);
    bool forgotten = true; EachPartContainer([&](DetachedWidgetState& d) { forgotten = forgotten && !d.grid && !d.stack && !d.injectionParent && d.lead == -1; });
    Check("taken out, nothing left behind", Named(root, L"FluentMedia") == 0 && forgotten);

    // The visualizer ahead of the player on the same spot: it's in before the player is built, and its bars still move.
    for (const wchar_t* style : { L"bars", L"line", L"dots" }) {
        set(L"vizEnabled", L"1"); set(L"vizDetached", L"1"); set(L"vizStyle", style); set(L"vizDetachedPosition", L"taskbar_left_edge"); LoadSettings();
        const std::string name = "visualizer (" + ToUtf8(style) + ") before the player: ";
        const PartGroup viz{ 3, { 3 }, false }; Check((name + "it goes in").c_str(), put(viz)); Pump(200);
        const auto bars = *g_vizBars; const auto line = g_vizLine; const auto cells = *g_vizCells;
        auto lit = [&] { double sum = 0; for (auto const& b : bars) sum += b.Height(); if (line) { sum = 0; for (auto const& q : line.Points()) sum += std::abs(q.Y - VizZoneExtent(false) / 2); } if (!cells.empty()) { sum = 0; for (auto const& col : cells) for (auto const& c : col) sum += c.Opacity(); } return sum; };
        for (auto& band : g_vizBands) band = 0.f;
        for (int i = 0; i < 60; i++) VizApplyFrame();
        const double rest = lit();
        Grid player = BuildPlayerGrid(); Check((name + "the player is built").c_str(), (bool)player);
        for (auto& band : g_vizBands) band = 0.8f;
        for (int i = 0; i < 60; i++) VizApplyFrame();
        Check((name + "the bars on the taskbar move").c_str(), !bars.empty() && lit() > rest * 1.5, std::to_wstring(rest) + L" -> " + std::to_wstring(lit()));
        RemoveAllDetachedContainers(); Pump(50); BuildPlayerGrid(); Check((name + "taken out, they're forgotten").c_str(), g_vizBars->empty() && !g_vizLine && g_vizCells->empty());
    }
    set(L"vizEnabled", L"0"); set(L"vizDetached", L"0"); set(L"vizStyle", L"bars"); LoadSettings();

    // The first one off: the others keep its place and look.
    set(L"clockWidgetEnabled", L"0"); LoadSettings(); groups = WantedPartGroups();
    Check("the first one off", !groups.empty() && groups[0].stacked && groups[0].lead == 5 && groups[0].parts == std::vector<int>{ 9, 8 });
    set(L"clockWidgetEnabled", L"1"); LoadSettings();

    // A side taskbar: above each other.
    g_sidebarMode = true; st.lead = 5; text(TEXT_PART_VOLUME, L"40%");
    if (auto up = BuildPartStack({ 5, 9 }, st, wnd)) {
        st.grid = Grid(); ShowPartStacks(); page.Children().Append(up); Pump(200); double x = 0, y1 = 0, y2 = 0; LayoutOffsetWithin(g_detachedClock.grid, up, x, y1); LayoutOffsetWithin(g_detachedVolume.grid, up, x, y2);
        Check("above each other on a side taskbar", near1(y2 - y1 - g_detachedClock.grid.ActualHeight(), 10), std::to_wstring(y2 - y1));
    } else Check("above each other on a side taskbar", false, L"none built");
    g_sidebarMode = false; EachPartContainer([](DetachedWidgetState& d) { d.Forget(); }); page.Children().Clear();

    // The settings window.
    using namespace SettingsUI;
    auto shown = [](const wchar_t* k) { return xs::IsRowShown(k, L"", L""); };
    const std::wstring w = L"MainSettings.VolumeWidgetSetting.volumeWidget", cl = L"MainSettings.ClockWidgetSetting.clockWidget";
    Check("in a stack: the row says with whom", RowValue(L"__stack.volume") == L"clock" && RowValue(L"__stack.clock").empty() && RowValue(L"__stack.stats").empty(), RowValue(L"__stack.volume"));
    Check("its own place and look are gone", !shown((w + L"Position").c_str()) && !shown((w + L"Monitor").c_str()) && !shown((w + L"BackgroundType").c_str()) && !shown((w + L"BackgroundPadding").c_str()));
    Check("the rest isn't", shown((w + L"Format").c_str()) && shown(L"__stack.volume"));
    Check("the first one keeps them", shown((cl + L"Position").c_str()) && shown((cl + L"BackgroundType").c_str()) && shown((cl + L"BackgroundColor").c_str()));
    Check("a part that's off has no row", !shown(L"__stack.weather") && !shown(L"__stack.art"));
    Check("offered: those on their own that lead", xs::StackOffers(7, L"clock") && !xs::StackOffers(7, L"volume") && !xs::StackOffers(7, L"weather") && xs::StackOffers(7, L"") && xs::StackOffers(9, L"clock"));
    SetOverrideLive(L"__stack.stats", L"clock");
    Check("picked", PartStacksNow() == L"clock+stats+volume+battery", PartStacksNow());
    SetOverrideLive(L"__stack.stats", L"");
    Check("and out again", PartStacksNow() == L"clock+volume+battery" && shown(L"MainSettings.StatsWidgetSetting.statsWidgetPosition"), PartStacksNow());
    // The layout preview: a part over another one's middle is stacked with it, at its sides it goes beside it.
    {
        xs::LpStrip strip; strip.y0 = 6; strip.ih = 30; strip.trayX = strip.groupX = 1000;
        auto on = [&](double x, int part) { xs::LpStrip::Mover m; m.x = x; m.w = 40; m.part = part; strip.movers.push_back(m); };
        on(100, 0); on(150, 6); on(200, 10); on(300, 8);   // one of Windows', clock and volume (a stack), stats
        auto at = [&](int dragged, float x, float y = 20, int was = 0) { return xs::LpStackTarget(strip, dragged, { x, y }, was); };
        Check("over its middle", at(8, 170) == 6 && at(8, 220) == 10 && at(9, 320) == 8);
        Check("at its sides, above it, over Windows' own: no", !at(8, 153) && !at(8, 187) && !at(8, 170, 40) && !at(8, 120));
        Check("it keeps it a little longer", at(8, 156, 20, 6) == 6 && !at(8, 152, 20, 6));
        Check("never the player, itself, or the first one onto its own", !at(0, 170) && !at(8, 320) && !at(6, 220) && at(10, 170) == 6);
        xs::LpCommit(8, 3, 0, L"", 10);
        Check("dropped", PartStacksNow() == L"clock+volume+stats+battery", PartStacksNow());
        xs::LpCommit(8, 2, 0, L""); xs::LpCommit(8, 0, 1, L"tray_left");
        Check("hidden and back: still in it", PartStacksNow() == L"clock+volume+stats+battery" && xs::LpOn(L"MainSettings.StatsWidgetSetting.statsWidgetEnabled"));
        SetOverrideLive(L"__stack.stats", L"");
    }
    xs::g_testTaskbars = true; set(L"clockWidgetPosition", L"tray_left"); set(L"statsWidgetPosition", L"tray_left");
    for (const auto& [name, light] : { std::pair{ L"stack_dark.bmp", false }, std::pair{ L"stack_light.bmp", true } }) {
        xs::s_light = light; page.RequestedTheme(light ? ElementTheme::Light : ElementTheme::Dark);
        page.Background(SolidColorBrush(light ? winrt::Windows::UI::Color{ 255, 243, 243, 243 } : winrt::Windows::UI::Color{ 255, 32, 32, 32 }));
        page.Children().Clear(); page.Children().Append(xs::BuildLayoutPreviewAt(980)); Pump(500); Shot(page, name); Pump(3000, true);
    }
    {   // The open apps are one box on the copy, where they are on the taskbar, and the player at the start stays there
        xs::s_light = false; page.RequestedTheme(ElementTheme::Dark); page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 32, 32, 32 }));
        for (const wchar_t* k : { L"clockWidgetEnabled", L"volumeWidgetEnabled", L"batteryWidgetEnabled", L"statsWidgetEnabled" }) set(k, L"0");
        set(L"barStyle", L"1"); set(L"hideNativeWidgetsButton", L"1"); set(L"position", L"taskbar_after_widgets_left");
        const std::wstring tip = Loc(L"App icons") + L"\n";
        for (const auto& [where, name] : { std::pair{ L"left", L"apps_left.bmp" }, std::pair{ L"middle", L"apps_middle.bmp" }, std::pair{ L"right", L"apps_right.bmp" }, std::pair{ L"end", L"apps_end.bmp" } }) {
            set(L"barApps", where); LoadSettings();
            page.Children().Clear(); page.Children().Append(xs::BuildLayoutPreviewAt(980)); Pump(500);
            std::vector<std::pair<double, double>> boxes;
            std::function<void(DependencyObject const&)> look = [&](DependencyObject const& d) {
                if (auto fe = d.try_as<FrameworkElement>()) if (auto t = Controls::ToolTipService::GetToolTip(fe))
                    if (std::wstring(winrt::unbox_value_or<winrt::hstring>(t, L"")).starts_with(tip)) boxes.push_back({ Controls::Canvas::GetLeft(fe), fe.ActualWidth() });
                for (int i = 0, n = VisualTreeHelper::GetChildrenCount(d); i < n; i++) look(VisualTreeHelper::GetChild(d, i));
            };
            look(page);
            const double middle = boxes.empty() ? -1 : boxes[0].first + boxes[0].second / 2;
            Check((std::string("one box for the apps, ") + ToUtf8(where)).c_str(), boxes.size() == 1 && (where[0] == L'l' ? middle < 250 : where[0] == L'm' ? middle > 400 && middle < 650 : where[0] == L'r' ? middle > 580 : middle > 800), std::to_wstring(middle));
            Shot(page, name); Pump(3000, true);
        }
        for (const wchar_t* where : { L"left", L"middle", L"right", L"end" }) {   // the player in the middle, with room of its own
            set(L"position", L"taskbar_middle"); set(L"barApps", where); LoadSettings();
            page.Children().Clear(); page.Children().Append(xs::BuildLayoutPreviewAt(980)); Pump(500); Shot(page, (std::wstring(L"apps_mid_") + where + L".bmp").c_str()); Pump(3000, true);
        }
        for (const wchar_t* where : { L"left", L"middle" }) {   // the apps behind one "..." button
            set(L"barApps", where); set(L"barAppsCollapse", L"1"); LoadSettings(); Check("the copy knows", xs::LpAppsCollapsed(), L"");
            page.Children().Clear(); page.Children().Append(xs::BuildLayoutPreviewAt(980)); Pump(500); int dots = 0;
            std::function<void(DependencyObject const&)> look = [&](DependencyObject const& d) { if (auto x = d.try_as<TextBlock>()) dots += x.Text() == L"\uE712"; for (int i = 0; i < VisualTreeHelper::GetChildrenCount(d); i++) look(VisualTreeHelper::GetChild(d, i)); };
            look(page); Check("one ... for the apps", dots == 1, std::to_wstring(dots));
            Shot(page, (std::wstring(L"apps_dots_") + where + L".bmp").c_str()); Pump(3000, true); set(L"barAppsCollapse", L"0"); LoadSettings();
        }
        {   // What slides where while the apps are dragged
            xs::LpStrip strip; strip.width = 980; strip.pad = 12;
            strip.boxes = { { 0, 10, 100, -1, 0, xs::LpAtStart }, { 1, 480, 40, 0, -1, xs::LpWithApps }, { 1, 500, 80, 1, -1, xs::LpWithApps }, { 2, 900, 60, 2, -1 } };
            xs::LayLpStrip(strip.boxes, 980, 12);
            auto at = [&](int to, int item) { for (auto& b : xs::LpBoxesWithAppsAt(strip, to)) if (b.item == item) return b.x; return -1.0; };
            Check("fully left: the apps, then the player", at(0, 0) == 12 && at(0, 1) == 56 && at(0, -1) == 140 && at(0, 2) == 908, std::to_wstring(at(0, -1)));
            Check("in the middle", at(1, -1) == 12 && at(1, 0) == 428 && at(1, 1) == 472, std::to_wstring(at(1, 0)));
            Check("fully right: up to the tray", at(2, -1) == 12 && at(2, 1) == 824 && at(2, 0) == 780 && at(2, 2) == 908, std::to_wstring(at(2, 1)));
            Check("after the tray", at(3, -1) == 12 && at(3, 1) == 888 && at(3, 0) == 844 && at(3, 2) < 844, std::to_wstring(at(3, 1)));
            // A part of ours next to Start isn't Windows': it stays
            set(L"barApps", L"middle"); LoadSettings(); strip.boxes = { { 1, 470, 60, -1, 0, xs::LpWithApps, 0, 0, 5 }, { 1, 480, 40, 0, -1, xs::LpWithApps }, { 1, 500, 80, 1, -1, xs::LpWithApps }, { 2, 900, 60, 2, -1 } }; xs::LayLpStrip(strip.boxes, 980, 12);
            for (int to : { 0, 2, 3 }) Check("ours stays in the middle", std::abs(at(to, -1) + 30 - 490) < 2 && std::abs(at(to, 0) - at(to, -1)) > 60, std::to_wstring(at(to, -1)));
            const double places[4] = { 12, 428, 780, 844 };
            Check("the nearest place", xs::LpNearestPlace(places, 12, -1) == 0 && xs::LpNearestPlace(places, 300, 0) == 1 && xs::LpNearestPlace(places, 700, 1) == 2 && xs::LpNearestPlace(places, 860, 2) == 3);
            Check("and it's kept a little longer", xs::LpNearestPlace(places, 814, 2) == 2 && xs::LpNearestPlace(places, 814, 3) == 3 && xs::LpNearestPlace(places, 814, -1) == 3);
        }
        {   // A part lands by its place along the copy alone, however far above or below the pointer is
            xs::LpStrip strip; strip.y0 = 6; strip.ih = 30; strip.width = 980; strip.trayX = strip.groupX = 1000;
            for (double x : { 20.0, 400.0, 900.0 }) strip.slots.push_back({ L"taskbar_middle", x, false });
            for (double x : { 10.0, 490.0 }) strip.slots.push_back({ L"taskbar_left_edge", x, true });
            xs::LpStrip::Mover m; m.x = 600; m.w = 40; m.part = 6; strip.movers.push_back(m);
            auto to = [&](double x, bool above, xs::LpTarget was = {}) { const auto t = xs::LpTargetOn(strip, 8, x, above, was); return t.zone * 100 + t.slot; };
            Check("the nearest spot", to(0, false) == 0 && to(300, false) == 1 && to(980, false) == 2);
            Check("the buttons above", to(0, true) == 3 && to(980, true) == 4);
            Check("onto another part", to(620, false) == 306 && to(620, true) == 4);
            Check("no flicker", to(212, false, { 0, 0 }) == 0 && to(212, false) == 1);
        }
        auto now = [](const wchar_t* k) { return GetSettingOverride(WholeSettingKey(k), L""); };
        set(L"barApps", L"left"); LoadSettings();
        xs::LpMoveApps(0); Check("dropped at the left", now(L"barApps") == L"left");
        xs::LpMoveApps(2); Check("at the right", now(L"barApps") == L"right");
        xs::LpMoveApps(3); Check("after the clock", now(L"barApps") == L"end");
        // What was next to Start stays where it was, in the same order
        for (const auto& [from, spot] : { std::pair{ L"left", L"taskbar_after_widgets_right" }, std::pair{ L"middle", L"taskbar_middle" }, std::pair{ L"right", L"tray_left" }, std::pair{ L"end", L"tray_right" } }) for (int to = 0; to < 4; to++) {
            set(L"barApps", from); set(L"weatherEnabled", L"1"); set(L"weatherPosition", L"taskbar_right_start"); set(L"clockWidgetEnabled", L"1"); set(L"clockWidgetPosition", L"taskbar_left_start"); set(L"position", L"taskbar_left_edge"); LoadSettings();
            const bool moves = xs::LpGroupAt() != to;
            xs::LpMoveApps(to, { { 0, 0, 40, -1, 0, xs::LpWithApps, 100, 0, 6 }, { 0, 0, 40, -1, 1, xs::LpWithApps, 200, 0, 5 } }); LoadSettings();
            const std::string name = ToUtf8(from) + " to " + std::to_string(to);
            Check((name + ": the parts stay").c_str(), now(L"weatherPosition") == (moves ? spot : L"taskbar_right_start") && now(L"clockWidgetPosition") == (moves ? spot : L"taskbar_left_start") && now(L"position") == L"taskbar_left_edge", now(L"weatherPosition"));
            if (!moves) continue;
            const std::wstring order = now(L"partOrder"); const bool clockFirst = order.find(L"clock") < order.find(L"weather");
            Check((name + ": the clock is still left of the weather").c_str(), clockFirst == (xs::LpStackDir(ParseSettingChoice(std::wstring(spot), PLAYER_POSITIONS, PlayerPosition::TrayLeft)) > 0), order);
        }
        set(L"hideNativeWidgetsButton", L"0");
    }
    fprintf(g_out, "%d checks, %d failed\n", g_checks, g_bad); fflush(g_out);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
