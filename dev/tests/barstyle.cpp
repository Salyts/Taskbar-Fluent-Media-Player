// Tests the taskbar style on a stand-in for Windows' taskbar, lying and standing.
static bool g_testSession = true;
#define TEST_HAS_SESSION g_testSession
#include "common.h"

static int g_checks, g_bad;
static void Check(const char* what, bool ok, double got = 0) { g_checks++; if (!ok) { g_bad++; fprintf(g_out, "FAILED %s (%.1f)\n", what, got); fflush(g_out); } }

// Windows 26300's icon list, laid out like its own: Widgets at the start, the icons in the middle (or after
// it), the tray at the end, each as wide as it asked to be.
struct ItemRow : PanelT<ItemRow> {
    uint32_t left = 0; bool centered = true;
    winrt::Windows::Foundation::Size MeasureOverride(winrt::Windows::Foundation::Size const& room) {
        if (g_barCollapseHooked) TaskbarLayout_MeasureOverride_Hook(nullptr, nullptr, room, nullptr);   // as in Windows
        for (auto const& c : Children()) c.Measure({ 10000, room.Height }); return room;
    }
    // Windows' own function, with the mod's hook around it
    static void* WINAPI Windows(void* self, void* result, const void*, ULONGLONG all) { *(winrt::Windows::Foundation::Size*)result = ((ItemRow*)self)->Place(std::bit_cast<winrt::Windows::Foundation::Size>(all)); return result; }
    winrt::Windows::Foundation::Size ArrangeOverride(winrt::Windows::Foundation::Size const& all) {
        winrt::Windows::Foundation::Size out{}; TaskbarLayout_ArrangeOverride_Original = Windows; TaskbarLayout_ArrangeOverride_Hook(this, &out, nullptr, std::bit_cast<ULONGLONG>(all)); return out;
    }
    winrt::Windows::Foundation::Size Place(winrt::Windows::Foundation::Size const& all) {
        const uint32_t n = Children().Size(); float l = 0, m = 0; const float end = Children().GetAt(n - 1).DesiredSize().Width;
        for (uint32_t i = 0; i + 1 < n; i++) (i < left ? l : m) += Children().GetAt(i).DesiredSize().Width;
        float x = 0, mid = centered ? std::max(l, std::min((all.Width - m) / 2, all.Width - end - m)) : l;
        for (uint32_t i = 0; i < n; i++) { auto c = Children().GetAt(i); const float w = c.DesiredSize().Width; float& at = i < left ? x : mid; const float to = i + 1 == n ? all.Width - end : at; c.Arrange({ to, 0, w, all.Height }); at += w; }
        return all;
    }
};

// Windows' own buttons, by the class names the mod knows them by
struct AppBtn : winrt::Windows::UI::Xaml::Controls::ButtonT<AppBtn> { winrt::hstring GetRuntimeClassName() const { return L"Taskbar.TaskListButton"; } };
struct MoreBtn : winrt::Windows::UI::Xaml::Controls::ButtonT<MoreBtn> { winrt::hstring GetRuntimeClassName() const { return L"Taskbar.OverflowToggleButton"; } };
static winrt::Windows::Foundation::Size g_told{};

struct Bar {
    Grid root, control, host, tray, clock;
    winrt::Windows::UI::Xaml::Shapes::Rectangle fill, stroke;
    StackPanel list;
    static SolidColorBrush Paint(BYTE a, BYTE r, BYTE g, BYTE b) { return SolidColorBrush(winrt::Windows::UI::Color{ a, r, g, b }); }
    Button App(BYTE r, BYTE g, BYTE b) {
        Button x; x.Width(44); x.Height(44); x.Padding({ 0, 0, 0, 0 }); x.MinWidth(0); x.Background(Paint(30, 128, 128, 128));
        Border icon; icon.Name(L"Icon"); icon.Width(24); icon.Height(24); icon.CornerRadius({ 5, 5, 5, 5 }); icon.Background(Paint(255, r, g, b)); x.Content(icon);
        return x;
    }
    Bar(bool vertical, double length) {
        const auto name = [](auto const& el, const wchar_t* n) { el.Name(n); return el; };
        name(root, L"RootGrid"); name(control, L"BackgroundControl"); name(list, L"TaskbarFrameRepeater"); name(tray, L"SystemTrayFrameGrid");
        if (vertical) { root.Width(48); root.Height(length); } else { root.Width(length); root.Height(48); }
        fill.Fill(Paint(255, 60, 60, 60)); stroke.Fill(Paint(255, 200, 0, 0)); stroke.Height(1); stroke.VerticalAlignment(VerticalAlignment::Top);
        fill.Opacity(0.7);
        host.Children().Append(fill); host.Children().Append(stroke); control.Children().Append(host); root.Children().Append(control);
        list.Orientation(vertical ? Orientation::Vertical : Orientation::Horizontal);
        (vertical ? list.VerticalAlignment(VerticalAlignment::Center) : list.HorizontalAlignment(HorizontalAlignment::Center));
        (vertical ? list.HorizontalAlignment(HorizontalAlignment::Center) : list.VerticalAlignment(VerticalAlignment::Center));
        for (auto c : { std::array<BYTE, 3>{ 76, 150, 240 }, { 242, 180, 70 }, { 90, 190, 140 }, { 226, 104, 120 } }) list.Children().Append(App(c[0], c[1], c[2]));
        root.Children().Append(list);
        if (vertical) { tray.Height(100); tray.VerticalAlignment(VerticalAlignment::Bottom); } else { tray.Width(120); tray.HorizontalAlignment(HorizontalAlignment::Right); }
        TextBlock time; time.Text(vertical ? L"16:20" : L"16:20\n24/12/2026"); time.FontSize(12); time.TextAlignment(TextAlignment::Center);
        time.HorizontalAlignment(HorizontalAlignment::Center); time.VerticalAlignment(VerticalAlignment::Center); clock.Children().Append(time); tray.Children().Append(clock);
        root.Children().Append(tray);
    }
};

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_testLight = wcsstr(GetCommandLineW(), L"light");
    g_out = fopen(g_testLight ? "barstyle_light.txt" : "barstyle_dark.txt", "w");
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    try {
        WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = inst; wc.lpszClassName = L"lookt"; RegisterClassW(&wc);
        HWND wnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP | WS_VISIBLE, 40, 40, 1040, 900, nullptr, nullptr, inst, nullptr);
        auto mgr = winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
        winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource src;
        auto native = src.as<IDesktopWindowXamlSourceNative>(); native->AttachToWindow(wnd);
        HWND island = nullptr; native->get_WindowHandle(&island); SetWindowPos(island, nullptr, 0, 0, 1040, 900, SWP_SHOWWINDOW);
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
        auto set = [&](const wchar_t* k, const std::wstring& v) { const auto key = WholeSettingKey(k); if (key.empty()) { fprintf(g_out, "NO KEY %ls\n", k); g_bad++; } SetSettingOverrideRaw(key, v); };
        g_media.hasMedia = true; g_media.title = L"Paper Lanterns at Low Tide"; g_media.thumbnailBytes = MakeGeneratedCover(L"lanterns2"); g_media.thumbnailHash = 1;
        g_cachedAlbumPalette = ExtractAlbumPalette(g_media.thumbnailBytes); g_cachedPaletteHash = 1;

        StackPanel page; page.Padding({ 20, 20, 20, 20 }); page.Spacing(14); page.RequestedTheme(g_testLight ? ElementTheme::Light : ElementTheme::Dark);
        LinearGradientBrush wall; wall.StartPoint({ 0, 0 }); wall.EndPoint({ 1, 1 });
        for (auto [at, c] : { std::pair{ 0.0, winrt::Windows::UI::Color{ 255, 40, 90, 140 } }, std::pair{ 0.5, winrt::Windows::UI::Color{ 255, 150, 110, 150 } }, std::pair{ 1.0, winrt::Windows::UI::Color{ 255, 220, 150, 110 } } }) { GradientStop s; s.Offset(at); s.Color(c); wall.GradientStops().Append(s); }
        page.Background(wall); src.Content(page);
        { TextBlock warm; warm.Text(L"warm"); page.Children().Append(warm); Pump(800); page.Children().Clear(); }
        auto rev = [&] { LoadSettings(); g_barStyleRevision++; };
        auto state = [&](HWND h) { auto it = g_barStyles->find(h); return it == g_barStyles->end() ? nullptr : it->second; };
        auto near1 = [](double a, double b) { return std::abs(a - b) < 1; };

        // Off: Windows' own
        Bar b(false, 1000); page.Children().Append(b.root); Pump(200); rev(); ApplyBarStyle(wnd, b.root);
        Check("off changes nothing", !state(wnd) && b.host.Children().Size() == 2 && near1(b.fill.Opacity() * 10, 7));

        // Floating
        set(L"barStyle", L"1"); rev(); ApplyBarStyle(wnd, b.root); Pump(100);
        auto on = state(wnd); Check("on", (bool)on && on->pills.size() == 1);
        auto s = on->pills[0].spot; Check("floating spot", near1(s.X, 8) && near1(s.Y, 4) && near1(s.Width, 984) && near1(s.Height, 40), s.Width);
        Check("Windows' shapes see-through", b.fill.Opacity() == 0 && b.stroke.Opacity() == 0);
        const Thickness em = EdgeMargin(PlayerPosition::TaskbarLeftEdge, b.root, nullptr, false); Check("the player keeps inside the bar", near1(em.Left, 8 + 10 + g_settings.playerMarginLeft), em.Left);
        const Thickness er = EdgeMargin(PlayerPosition::TaskbarRightEdge, b.root, b.tray, false); Check("left of the tray, wherever that went", near1(er.Right, 8 + 10 + 120 + 4 + g_settings.playerMarginRight), er.Right);

        // Windows' icons and tray stay on the background, and the parts at the start too
        auto span = [](FrameworkElement const& el, Grid const& root, bool vertical) { double x = 0, y = 0; LayoutOffsetWithin(el, root, x, y); return vertical ? std::pair{ y, y + el.ActualHeight() } : std::pair{ x, x + el.ActualWidth() }; };
        Check("the tray ends inside the bar", near1(span(b.tray, b.root, false).second, 1000 - 18), span(b.tray, b.root, false).second);
        Check("the icons stay in the middle", near1(span(b.list, b.root, false).first, 412), span(b.list, b.root, false).first);
        Grid part; part.Width(150); part.Height(40); part.HorizontalAlignment(HorizontalAlignment::Left); b.root.Children().Append(part);
        AttachTrackingMember(wnd, PlayerPosition::TaskbarAfterWidgetsLeft, part, b.root, b.root, b.list); Pump(200);
        Check("a part at the start is on the bar", near1(span(part, b.root, false).first, 18 + g_settings.playerMarginLeft), span(part, b.root, false).first);
        set(L"barPadLeft", L"30"); set(L"barPadRight", L"0"); rev(); ApplyBarStyle(wnd, b.root); Pump(200);
        Check("padding, left", near1(span(part, b.root, false).first, 38 + g_settings.playerMarginLeft), span(part, b.root, false).first);
        Check("padding, right", near1(span(b.tray, b.root, false).second, 992), span(b.tray, b.root, false).second);
        b.clock.Margin({ 0, 0, 4, 0 }); Pump(200); Check("no padding: the clock touches the bar's end", near1(span(b.clock, b.root, false).second, 992), span(b.clock, b.root, false).second);
        set(L"barEnds", L"0"); rev(); ApplyBarStyle(wnd, b.root); Pump(200); Check("but isn't pushed off the screen", near1(span(b.tray, b.root, false).second, 1000), span(b.tray, b.root, false).second);
        set(L"barEnds", L"8"); b.clock.Margin({ 0, 0, 0, 0 });
        set(L"barPadLeft", L"10"); set(L"barPadRight", L"10"); set(L"barWidth", L"70"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); s = on->pills[0].spot;
        Check("70% wide, in the middle", near1(s.X, 158) && near1(s.Width, 684), s.Width);
        Check("the tray came in at once", near1(span(b.tray, b.root, false).second, 1000 - 168), span(b.tray, b.root, false).second);
        Check("and the part", near1(span(part, b.root, false).first, 168 + g_settings.playerMarginLeft), span(part, b.root, false).first);
        set(L"barStyle", L"0"); rev(); ApplyBarStyle(wnd, b.root); Pump(100);
        Check("off: the tray is back at the end", near1(span(b.tray, b.root, false).second, 1000) && b.tray.ReadLocalValue(FrameworkElement::MarginProperty()) == DependencyProperty::UnsetValue(), span(b.tray, b.root, false).second);
        Check("off: the part is back at the start", near1(span(part, b.root, false).first, g_settings.playerMarginLeft), span(part, b.root, false).first);
        DetachTrackingMember(part); uint32_t at = 0; b.root.Children().IndexOf(part, at); b.root.Children().RemoveAt(at);
        set(L"barWidth", L"100"); set(L"barStyle", L"1"); set(L"barIconSize", L"32"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); on = state(wnd);
        auto icon0 = b.list.Children().GetAt(0).as<Button>().Content().as<Border>(); Check("bigger icons", icon0.ActualWidth() == 32 && icon0.ActualHeight() == 32, icon0.ActualWidth());
        b.list.Children().Append(b.App(9, 9, 9)); Pump(100); Check("a new app's too", b.list.Children().GetAt(4).as<Button>().Content().as<Border>().ActualWidth() == 32); b.list.Children().RemoveAtEnd();
        set(L"barIconSize", L"24"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); Check("and their own size again", icon0.Width() == 24, icon0.Width());

        {   // An icon only the tree holds, as Windows' are, and one whose app closed
            auto app = [&] { Button x; x.Width(44); x.Height(44); Border icon; icon.Name(L"Icon"); icon.Width(20); icon.Height(20); x.Content(icon); b.list.Children().Append(x); return x; };
            auto stays = app(), closes = app(); auto wide = [](Button const& x) { return BarButtonPart(x, L"Icon").Width(); };
            Pump(100); set(L"barIconSize", L"32"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); Check("a loose icon grows", wide(stays) == 32 && wide(closes) == 32, wide(stays));
            b.list.Children().RemoveAtEnd(); Pump(100); Check("a closed app's is given back", closes.Content().as<Border>().Width() == 20 && wide(stays) == 32, closes.Content().as<Border>().Width());
            set(L"barIconSize", L"24"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); Check("and so is the other", wide(stays) == 20, wide(stays)); b.list.Children().RemoveAtEnd(); Pump(50);
        }

        // The lines under open apps
        {
            auto app = [&] { Button x; x.Width(44); x.Height(44); Grid panel; winrt::Windows::UI::Xaml::Shapes::Rectangle line; line.Name(L"RunningIndicator"); line.Width(6); line.Height(3); line.Fill(Bar::Paint(255, 200, 200, 200)); panel.Children().Append(line); x.Content(panel); return std::pair{ x, line }; };
            auto [first, line] = app(); b.list.Children().Append(first); Pump(100); Check("a line under an app is left alone", line.Opacity() == 1, line.Opacity());
            set(L"barHideIndicators", L"1"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); Check("hidden", line.Opacity() == 0 && line.ActualWidth() == 6, line.Opacity());
            auto [second, late] = app(); b.list.Children().Append(second); Pump(100); Check("an app opened later too", late.Opacity() == 0, late.Opacity());
            set(L"barHideIndicators", L"0"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); Check("shown again", line.Opacity() == 1 && late.Opacity() == 1 && line.ReadLocalValue(UIElement::OpacityProperty()) == DependencyProperty::UnsetValue(), line.Opacity());
            {   // The popup of the "..." button has a list of its own, new each time
                OverflowFlyoutList_OnElementPrepared_Original = [](void*, const winrt::Windows::Foundation::IInspectable*, const void*) {};
                auto lineOf = [](Button const& x) { return BarButtonPart(x, L"RunningIndicator"); };
                auto open = [&](StackPanel const& apps) { Primitives::Popup up; up.Child(apps); b.root.Children().Append(up); up.IsOpen(true); return up; };
                auto prepare = [&](StackPanel const& apps) { auto [x, l] = app(); apps.Children().Append(x); winrt::Windows::Foundation::IInspectable as = apps; OverflowFlyoutList_OnElementPrepared_Hook(nullptr, &as, nullptr); return x; };
                auto state = [&] { return g_barStyles->at(wnd); };
                StackPanel apps; auto one = prepare(apps); auto up = open(apps); Pump(100);
                Check("popup: its lines stay with the setting off", lineOf(one).Opacity() == 1, lineOf(one).Opacity());
                set(L"barHideIndicators", L"1"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); Check("popup: hidden", lineOf(one).Opacity() == 0, lineOf(one).Opacity());
                auto two = prepare(apps); Pump(100); Check("popup: an app that comes later too", lineOf(two).Opacity() == 0, lineOf(two).Opacity());
                set(L"barHideIndicators", L"0"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); Check("popup: shown again", lineOf(one).Opacity() == 1 && lineOf(two).Opacity() == 1, lineOf(one).Opacity());
                set(L"barHideIndicators", L"1"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); up.IsOpen(false); Pump(200);
                Check("popup: closed, let go of", !state()->moreApps && state()->lines.size() == 2, (double)state()->lines.size());
                StackPanel next; auto three = prepare(next); auto again = open(next); Pump(100); Check("popup: the next one too", lineOf(three).Opacity() == 0 && state()->moreApps == next, lineOf(three).Opacity());
                set(L"barStyle", L"0"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); Check("popup: style off while it's open", lineOf(three).Opacity() == 1, lineOf(three).Opacity());
                again.IsOpen(false); set(L"barStyle", L"1"); rev(); ApplyBarStyle(wnd, b.root); Pump(100);
                b.root.Children().RemoveAtEnd(); b.root.Children().RemoveAtEnd(); OverflowFlyoutList_OnElementPrepared_Original = nullptr;
            }
            set(L"barHideIndicators", L"1"); rev(); ApplyBarStyle(wnd, b.root); Pump(50); set(L"barStyle", L"0"); rev(); ApplyBarStyle(wnd, b.root); Pump(50); Check("style off: shown", line.Opacity() == 1, line.Opacity());
            set(L"barHideIndicators", L"0"); set(L"barStyle", L"1"); b.list.Children().RemoveAtEnd(); b.list.Children().RemoveAtEnd(); rev(); ApplyBarStyle(wnd, b.root); Pump(100);
        }

        // Windows loads the apps' icons at that size too, or they'd be a stretched 24 px picture
        {
            static int s_loads, s_marker; static void* s_band[4] = { nullptr, nullptr, &s_marker, nullptr }; static bool s_rebuild;
            WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = GetModuleHandleW(nullptr); wc.lpszClassName = L"TestTaskBand"; wc.cbWndExtra = sizeof(void*); RegisterClassW(&wc);
            HWND band = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
            SetWindowLongPtrW(band, 0, (LONG_PTR)s_band); SetPropW(wnd, L"TaskbandHWND", band);
            CTaskBand_ITaskListWndSite_vftable = &s_marker;
            TaskbarHost_IconSizeInViewPixels_Original = [](const void*, SIZE* size) -> SIZE* { *size = { 24, 24 }; return size; };
            IconContainer_IsStorageRecreationRequired_Original = [](void*, const void*, int) { return false; };
            CTaskBand_UpdateAllIcons = [](void* p) { if (p == s_band) s_loads++; s_rebuild = IconContainer_IsStorageRecreationRequired_Hook(nullptr, nullptr, 0); };
            auto asked = [] { SIZE s{}; return TaskbarHost_IconSizeInViewPixels_Hook(nullptr, &s) == &s && s.cx == s.cy ? (int)s.cx : -1; };
            auto pass = [&](const wchar_t* key, const wchar_t* value) { s_loads = 0; set(key, value); rev(); ApplyBarStyle(wnd, b.root); ApplyBarStyle(wnd, b.root); };
            pass(L"barGap", L"4"); Check("Windows' size: nothing loads again", s_loads == 0 && asked() == 24, s_loads);
            pass(L"barIconSize", L"32"); Check("bigger icons load once, at that size", s_loads == 1 && asked() == 32 && s_rebuild, asked());
            Check("only then does Windows make new room", !IconContainer_IsStorageRecreationRequired_Hook(nullptr, nullptr, 0));
            pass(L"barGap", L"6"); Check("another setting loads nothing", s_loads == 0 && asked() == 32, s_loads);
            pass(L"barIconSize", L"16"); Check("smaller ones too", s_loads == 1 && asked() == 16, asked());
            pass(L"barStyle", L"0"); Check("off: Windows' own again", s_loads == 1 && asked() == 24, asked());
            s_band[2] = nullptr; set(L"barStyle", L"1"); pass(L"barIconSize", L"32"); Check("an object that isn't the task band is left alone", s_loads == 0 && asked() == 24, asked());
            CTaskBand_UpdateAllIcons = nullptr; s_band[2] = &s_marker; pass(L"barIconSize", L"28"); Check("a Windows without that function too", asked() == 24, asked());
            RemovePropW(wnd, L"TaskbandHWND"); DestroyWindow(band); CTaskBand_ITaskListWndSite_vftable = nullptr; TaskbarHost_IconSizeInViewPixels_Original = nullptr;
            set(L"barGap", L"4"); set(L"barIconSize", L"24"); rev(); ApplyBarStyle(wnd, b.root); Pump(100); on = state(wnd);
        }

        // Windows 26300 has the tray in the icon list. It draws the tray as far to the left as the list was moved
        // in, which no layout number shows: the list must stay where the taskbar starts, and the tray untouched.
        for (const bool widgets : { true, false }) {
            Bar n(false, 1000); n.root.Children().Clear(); n.root.Children().Append(n.control); page.Children().Append(n.root); n.list.Children().Clear();
            auto items = winrt::make_self<ItemRow>(); Panel list = items.as<Panel>(); list.Name(L"TaskbarFrameRepeater"); items->centered = TaskbarIconsCentered();
            Button weather; weather.Name(L"AugmentedEntryPointButton"); weather.Width(150); weather.Height(44); if (widgets) { list.Children().Append(weather); items->left = 1; }
            std::vector<Button> apps; for (int i = 0; i < 5; i++) { apps.push_back(n.App(90, 150, 200)); list.Children().Append(apps.back()); }
            Grid holder; holder.Children().Append(n.tray); list.Children().Append(holder); n.root.Children().Append(list); Pump(100);
            HWND h = CreateWindowExW(0, L"lookt", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, inst, nullptr);
            struct { const wchar_t *left, *right, *width; double start, end; } cases[] = { { L"10", L"10", L"100", 18, 982 }, { L"60", L"0", L"100", 68, 992 }, { L"0", L"60", L"100", 8, 932 }, { L"10", L"10", L"80", 118, 882 }, { L"60", L"0", L"80", 168, 892 }, { L"0", L"0", L"100", 8, 992 } };
            auto check = [&](std::string const& name, double start, double end, FrameworkElement const& first, double barStart) {
                const double from = span(first, n.root, false).first, to = span(n.tray, n.root, false).second, icons = (span(apps[0], n.root, false).first + span(apps[4], n.root, false).second) / 2;
                Check((name + ": the start").c_str(), near1(from, start), from);
                Check((name + ": the tray's end").c_str(), near1(to, end) && !state(h)->leaveContent, to);
                Check((name + ": the list stays at the taskbar's start").c_str(), near1(span(list, n.root, false).first, 0), span(list, n.root, false).first);
                Check((name + ": the tray is as Windows has it").c_str(), n.tray.Margin().Right == 0 && holder.Margin().Right == 0 && n.tray.Margin().Left == 0);
                const double beside = span(weather, n.root, false).second + 110;   // the middle, or right after Widgets
                if (items->centered) Check((name + ": the icons' middle").c_str(), near1(icons, std::max(beside, (barStart + end) / 2)), icons);
            };
            n.clock.Margin({ 0, 0, 4, 0 }); set(L"barPadLeft", L"0"); set(L"barPadRight", L"0"); set(L"barWidth", L"100"); rev(); ApplyBarStyle(h, n.root); Pump(200);
            Check("26300, no padding: the clock touches the bar's end", near1(span(n.clock, n.root, false).second, 992) && !state(h)->leaveContent, span(n.clock, n.root, false).second); n.clock.Margin({ 0, 0, 0, 0 }); Pump(100);
            auto label = [&](auto const& c, const char* more) { return "26300" + std::string(widgets ? "" : ", no Widgets") + ": left " + ToUtf8(c.left) + ", right " + ToUtf8(c.right) + ", " + ToUtf8(c.width) + "%" + more; };
            for (auto& c : cases) {
                set(L"barPadLeft", c.left); set(L"barPadRight", c.right); set(L"barWidth", c.width); rev(); ApplyBarStyle(h, n.root); Pump(200);
                if (widgets || !items->centered) check(label(c, ""), c.start, c.end, widgets ? weather : apps[0], c.start);
                else Check(label(c, ": the tray's end").c_str(), near1(span(n.tray, n.root, false).second, c.end) && near1((span(apps[0], n.root, false).first + span(apps[4], n.root, false).second) / 2, (c.start + c.end) / 2), span(n.tray, n.root, false).second);
            }
            if (widgets) {   // the player left of Widgets: that button's margin makes room for both
                Grid part; part.Width(120); part.Height(40); part.HorizontalAlignment(HorizontalAlignment::Left); n.root.Children().Append(part);
                auto grp = [&] { for (auto& [key, g] : *g_trackingGroups) if (g.hWnd == h) return &g; return (TrackingGroup*)nullptr; };
                AttachTrackingMember(h, PlayerPosition::TaskbarLeftStart, part, n.root, n.root, list); DetachTrackingMember(part); Pump(300);
                check("a part came and went", 8, 992, weather, 8);
                TrackingGroup g; g.hWnd = h; g.anchorElement = weather; DropBarRoom(h, weather); g.anchorOriginalMargin = weather.Margin(); g.hasOriginalMargin = true; g.targetGrid = n.root; g.members.push_back({ part, L"left" });
                Check("the group starts from the button's own margin", g.anchorOriginalMargin.Left == 0, g.anchorOriginalMargin.Left);
                g_trackingGroups->emplace(L"test", std::move(g)); g_trackingGroups->at(L"test").layoutUpdateToken = n.root.LayoutUpdated([](auto&&, auto&&) { RecomputeTrackingGroup(L"test"); });
                for (auto& c : cases) {
                    set(L"barPadLeft", c.left); set(L"barPadRight", c.right); set(L"barWidth", c.width); rev(); ApplyBarStyle(h, n.root); Pump(400);
                    check(label(c, ", player"), c.start + g_settings.playerMarginLeft, c.end, part, c.start);
                    const double after = span(weather, n.root, false).first; Check((label(c, ", player") + ": Widgets right after it").c_str(), near1(after, c.start + 120 + g_settings.playerMarginLeft + g_settings.playerMarginRight), after);
                }
                set(L"barPadLeft", L"60"); set(L"barStyle", L"0"); rev(); ApplyBarStyle(h, n.root); Pump(400);
                Check("off: the player is at the taskbar's start again", near1(span(part, n.root, false).first, g_settings.playerMarginLeft) && grp()->barRoom == 0, span(part, n.root, false).first);
                set(L"barStyle", L"1"); rev(); ApplyBarStyle(h, n.root); Pump(400);
                DetachTrackingMember(part); Pump(300); check("the player left", 68, 992, weather, 68);
                // A nearly full bar: no room is taken from the apps for being in the middle
                std::vector<Button> more; for (int i = 0; i < 8; i++) { more.push_back(n.App(200, 150, 90)); list.Children().InsertAt(6, more.back()); }
                Pump(300); Check("a full bar: the icons have all of it", apps[0].Margin().Left == 0 && near1(span(weather, n.root, false).first, 68), apps[0].Margin().Left);
                for (int i = 0; i < 8; i++) list.Children().RemoveAt(6);
                Pump(300); check("and there's space again", 68, 992, weather, 68);
            }
            {   // The icons on the left, in the middle or on the right, whatever Windows does with them
                g_barAppsHooked = true;
                for (const bool windowsMiddle : { true, false }) for (auto& c : cases) for (const wchar_t* where : { L"left", L"middle", L"right", L"end" }) {
                    items->centered = windowsMiddle; set(L"barApps", where); set(L"barPadLeft", c.left); set(L"barPadRight", c.right); set(L"barWidth", c.width); rev(); list.InvalidateArrange(); ApplyBarStyle(h, n.root); Pump(150);
                    const double a = span(apps[0], n.root, false).first, b = span(apps[4], n.root, false).second, trayAt = span(n.tray, n.root, false).first, free = widgets ? span(weather, n.root, false).second : c.start;
                    const double want = where[0] == L'l' ? free : where[0] == L'r' ? trayAt - (b - a) : where[0] == L'e' ? trayAt + 120 : std::max(free, (c.start + c.end - (b - a)) / 2);
                    const std::string name = label(c, (", apps " + ToUtf8(where) + (windowsMiddle ? "" : ", Windows' on the left")).c_str());
                    Check(name.c_str(), near1(a, want), a);
                    Check((name + ": side by side, tray and Widgets in place").c_str(), near1(b - a, 220) && near1(where[0] == L'e' ? b : trayAt + 120, c.end) && (!widgets || near1(span(weather, n.root, false).first, c.start)) && !state(h)->leaveContent && state(h)->appMoves <= 12, b - a);
                }
                set(L"barPadLeft", L"10"); set(L"barPadRight", L"10"); set(L"barWidth", L"100"); set(L"barApps", L"right"); rev(); ApplyBarStyle(h, n.root); Pump(150);
                Button more = n.App(200, 90, 90); list.Children().InsertAt(widgets ? 1 : 0, more); Pump(200);   // an app opens: the rest makes room
                Check("apps right: another one opens", near1(span(apps[4], n.root, false).second, span(n.tray, n.root, false).first) && near1(span(more, n.root, false).second, span(apps[0], n.root, false).first), span(more, n.root, false).first);
                list.Children().RemoveAt(widgets ? 1 : 0); Pump(200);
                {   // a tray of its own, over the list's end
                    uint32_t i = 0; holder.Children().Clear(); n.root.Children().Append(n.tray); ApplyBarStyle(h, n.root); Pump(300);
                    Check("apps right: up to a tray outside the list", near1(span(apps[4], n.root, false).second, span(n.tray, n.root, false).first), span(apps[4], n.root, false).second);
                    set(L"barApps", L"end"); rev(); ApplyBarStyle(h, n.root); Pump(300);
                    Check("apps last: a tray outside the list makes room", near1(span(apps[4], n.root, false).second, 982) && near1(span(n.tray, n.root, false).second, span(apps[0], n.root, false).first), span(n.tray, n.root, false).second);
                    set(L"barApps", L"right"); rev(); ApplyBarStyle(h, n.root); Pump(300);
                    Check("and is back at the end", near1(span(apps[4], n.root, false).second, span(n.tray, n.root, false).first) && near1(span(n.tray, n.root, false).second, 982), span(n.tray, n.root, false).second);
                    n.root.Children().IndexOf(n.tray, i); n.root.Children().RemoveAt(i); holder.Children().Append(n.tray); ApplyBarStyle(h, n.root); Pump(200);
                }
                if (widgets) {   // Windows' icons on the left: its hidden Widgets button is by the tray. A part next to it is at the taskbar's start all the same, after the apps if those are there.
                    list.Children().RemoveAt(0); items->left = 0; items->centered = false; weather.Width(0); list.Children().InsertAt(5, weather);
                    set(L"hideNativeWidgetsButton", L"1");
                    Grid part; part.Width(120); part.Height(40); part.HorizontalAlignment(HorizontalAlignment::Left); n.root.Children().Append(part);
                    for (const wchar_t* where : { L"left", L"middle", L"right", L"end" }) for (const double wide : { 120.0, 500.0 }) {
                        set(L"barApps", where); rev(); part.Width(wide); AttachTrackingMember(h, PlayerPosition::TaskbarAfterWidgetsLeft, part, n.root, n.root, list); ApplyBarStyle(h, n.root); Pump(300);
                        const std::string name = "apps " + ToUtf8(where) + (wide > 200 ? ", a long part" : ", a part") + " at the start";
                        const double from = span(apps[0], n.root, false).first, to = span(apps[4], n.root, false).second, trayAt = span(n.tray, n.root, false).first, partEnd = span(part, n.root, false).second + g_settings.playerMarginRight;
                        Check((name + ": it's there").c_str(), near1(span(part, n.root, false).first, (where[0] == L'l' ? 238 : 18) + g_settings.playerMarginLeft), span(part, n.root, false).first);
                        Check((name + ": the apps are in place, past it").c_str(), near1(from, where[0] == L'l' ? 18 : where[0] == L'r' ? trayAt - 220 : where[0] == L'e' ? trayAt + 120 : std::max(partEnd, 390.0)) && near1(to - from, 220) && state(h)->appMoves <= 12, from);
                        if (wide > 200) for (double w = wide; w > 380; w -= 5) { part.Width(w); Pump(16); }   // a song change glides
                        Check((name + ": nor is it given up while the part glides").c_str(), state(h)->appMoves <= 12, state(h)->appMoves);
                        DetachTrackingMember(part); Pump(100);
                    }
                    // An odd width: the middle is on a half pixel. The apps stay put there instead of being given back to Windows.
                    for (const double wide : { 120.0, 121.0, 122.5 }) {
                        set(L"barApps", L"middle"); rev(); part.Width(wide); Automation::AutomationProperties::SetAutomationId(apps[0], L"StartButton"); AttachTrackingMember(h, PlayerPosition::TaskbarRightStart, part, n.root, n.root, list); ApplyBarStyle(h, n.root); Pump(300);
                        const double from = span(apps[0], n.root, false).first, to = span(apps[4], n.root, false).second;
                        Check(("right of Start, " + std::to_string(wide) + " wide: they're in the middle together").c_str(), std::abs((from + to) / 2 - 500) <= 1 && state(h)->appMoves <= 3, from);
                        DetachTrackingMember(part); Automation::AutomationProperties::SetAutomationId(apps[0], L""); apps[0].ClearValue(FrameworkElement::MarginProperty()); Pump(50);
                    }
                    // In the middle, with room of its own: beside the apps when it doesn't fit there
                    const double ml = g_settings.playerMarginLeft, mr = g_settings.playerMarginRight;
                    for (const wchar_t* where : { L"windows", L"left", L"middle", L"right", L"end" }) for (const double wide : { 120.0, 500.0 }) for (const bool start : { false, true }) {
                        if (start && where[0] != L'm') continue;   // Start only matters in the middle
                        set(L"barApps", where); rev(); part.Width(wide); if (start) Automation::AutomationProperties::SetAutomationId(apps[0], L"StartButton"); AttachTrackingMember(h, PlayerPosition::TaskbarMiddle, part, n.root, n.root, list); ApplyBarStyle(h, n.root); Pump(300);
                        const std::string name = "in the middle, apps " + ToUtf8(where) + (wide > 200 ? ", long" : "") + (start ? ", with Start" : "");
                        const auto p = span(part, n.root, false); const double from = span(apps[0], n.root, false).first, to = span(apps[4], n.root, false).second, trayAt = span(n.tray, n.root, false).first;
                        const bool together = where[0] == L'm' && start;
                        if (together) Check((name + ": centered together").c_str(), near1(p.second + mr, from) && near1((p.first - ml + to) / 2, 500), p.first);
                        else if (where[0] != L'm') Check((name + ": it's there, or as near as it can").c_str(), near1(p.first - ml, where[0] == L'r' ? std::min(500 - (wide + ml + mr) / 2, from - 18 - wide - ml - mr) : where[0] == L'e' ? std::min(500 - (wide + ml + mr) / 2, trayAt - wide - ml - mr) : std::max(500 - (wide + ml + mr) / 2, to)), p.first);
                        if (wide < 200 || where[0] != L'm' || start) Check((name + ": on nothing else").c_str(), p.first >= 17 && (p.second <= trayAt + 1 || where[0] == L'e' && p.first >= trayAt + 119) && (p.second <= from + 1 || p.first >= to - 1), p.second);
                        Check((name + ": the apps are where they were").c_str(), near1(to - from, 220) && (together || near1(from, where[0] == L'm' ? 390 : where[0] == L'r' ? trayAt - 220 : where[0] == L'e' ? trayAt + 120 : 18)) && state(h)->appMoves <= 12, from);
                        DetachTrackingMember(part); Automation::AutomationProperties::SetAutomationId(apps[0], L""); Pump(50);
                        Check((name + ": the room is given back").c_str(), apps[0].Margin().Left == 0 || apps[0].Margin().Left == 18, apps[0].Margin().Left); if (start) apps[0].ClearValue(FrameworkElement::MarginProperty());
                    }
                    n.root.Children().RemoveAtEnd(); set(L"hideNativeWidgetsButton", L"0");
                    list.Children().RemoveAt(5); weather.Width(150); list.Children().InsertAt(0, weather); items->left = 1;
                }
                set(L"barApps", L"windows"); set(L"barPadRight", L"0"); rev(); items->centered = TaskbarIconsCentered(); ApplyBarStyle(h, n.root); Pump(200);
                const double a = span(apps[0], n.root, false).first; list.InvalidateArrange(); Pump(100);
                Check("apps as in Windows: nothing of ours is left", near1(a, span(apps[0], n.root, false).first) && state(h)->apps == BarApps::Windows && near1(items->centered ? 0 : a, items->centered ? 0 : widgets ? span(weather, n.root, false).second : 18), a);
                g_barAppsHooked = false;
            }
            {   // A button lights up inside its own edges, with 2 px of Windows' in front: the paddings go by what's seen
                g_barAppsHooked = true;
                auto lit = [](FrameworkElement const& button) { return BarButtonPart(button, L"BackgroundElement"); };
                auto fill = [](Button const& x, double wide) { Grid in; in.Width(wide); in.Height(44); Border seen; seen.Name(L"BackgroundElement"); seen.Margin({ 5, 2, 5, 2 }); in.Children().Append(seen); x.Content(in); x.Padding({ 0, 0, 0, 0 }); x.BorderThickness({ 0, 0, 0, 0 }); x.MinWidth(0); x.Width(wide); x.Height(44); };
                Button dots = winrt::make<MoreBtn>().as<Button>(); fill(dots, 50); dots.Margin({ 2, 0, 0, 0 }); if (widgets) fill(weather, 150);
                const uint32_t first = widgets ? 1 : 0; const bool was = items->centered;
                for (const bool last : { false, true }) for (auto& c : cases) for (const wchar_t* ends : { L"8", L"0" }) {
                    items->centered = false; if (uint32_t i = 0; list.Children().IndexOf(dots, i)) list.Children().RemoveAt(i);
                    list.Children().InsertAt(last ? list.Children().Size() - 1 : first, dots);
                    set(L"barApps", last ? L"end" : L"left"); set(L"barEnds", ends); set(L"barPadLeft", c.left); set(L"barPadRight", c.right); set(L"barWidth", c.width); rev(); ApplyBarStyle(h, n.root); Pump(200);
                    const double less = ends[0] == L'0' ? 8 : 0, start = c.start - less, end = c.end + less; const std::string name = label(c, last ? ", seen, last" : ", seen, first") + (less ? ", no ends" : "");
                    if (widgets || !last) { const double at = span(lit(widgets ? weather : dots), n.root, false).first; Check((name + ": starts at the padding").c_str(), near1(at, start), at); }
                    if (last) { const double at = span(lit(dots), n.root, false).second; Check((name + ": ends at the padding").c_str(), near1(at, end), at); }
                    else Check((name + ": the tray's end").c_str(), near1(span(n.tray, n.root, false).second, end), span(n.tray, n.root, false).second);
                    Check((name + ": settled").c_str(), !state(h)->leaveContent && state(h)->appMoves <= 12 && state(h)->moves <= 12, state(h)->moves);
                    if (last) Check((name + ": the tray's right before the apps").c_str(), near1(span(n.tray, n.root, false).second, span(apps[0], n.root, false).first), span(n.tray, n.root, false).second);
                }
                uint32_t i = 0; list.Children().IndexOf(dots, i); list.Children().RemoveAt(i); list.Children().InsertAt(first, dots);
                set(L"barWidth", L"100"); set(L"barApps", L"left"); set(L"barEnds", L"8"); set(L"barPadLeft", L"0"); set(L"barPadRight", L"0"); set(L"barShape", L"islands"); rev(); ApplyBarStyle(h, n.root); Pump(200);
                Check("islands, seen: the first starts where the bar does", near1(state(h)->pills[0].spot.X, 8) && near1(span(lit(widgets ? weather : dots), n.root, false).first, 8), state(h)->pills[0].spot.X);
                set(L"barShape", L"floating"); rev(); ApplyBarStyle(h, n.root); Pump(100);
                if (!widgets) {   // the player before it is what's at the start, then
                    Grid part; part.Width(120); part.Height(40); part.HorizontalAlignment(HorizontalAlignment::Left); n.root.Children().Append(part); Automation::AutomationProperties::SetAutomationId(dots, L"StartButton");
                    AttachTrackingMember(h, PlayerPosition::TaskbarLeftStart, part, n.root, n.root, list); ApplyBarStyle(h, n.root); Pump(300);
                    Check("seen: the player at the start keeps its place", span(part, n.root, false).first >= 7, span(part, n.root, false).first); Check("and nothing lies on it", span(lit(dots), n.root, false).first >= span(part, n.root, false).second - 1, span(lit(dots), n.root, false).first);
                    DetachTrackingMember(part); Pump(300); n.root.Children().RemoveAtEnd(); Automation::AutomationProperties::SetAutomationId(dots, L"");
                    dots.Margin({ 2, 0, 0, 0 }); ApplyBarStyle(h, n.root); Pump(200); Check("seen: at the start again", near1(span(lit(dots), n.root, false).first, 8), span(lit(dots), n.root, false).first);
                }
                {   // a tray of its own: the list goes along
                    holder.Children().Clear(); n.root.Children().Append(n.tray); set(L"barEnds", L"0"); rev(); ApplyBarStyle(h, n.root); Pump(300);
                    Check("seen, a tray outside the list: at the start", near1(span(lit(widgets ? weather : dots), n.root, false).first, 0) && !state(h)->leaveContent, span(lit(widgets ? weather : dots), n.root, false).first);
                    list.Children().IndexOf(dots, i); list.Children().RemoveAt(i); list.Children().InsertAt(list.Children().Size() - 1, dots); set(L"barApps", L"end"); rev(); ApplyBarStyle(h, n.root); Pump(300);
                    Check("seen, last: at the end, the tray right before", near1(span(lit(dots), n.root, false).second, 1000) && near1(span(n.tray, n.root, false).second, span(apps[0], n.root, false).first), span(lit(dots), n.root, false).second);
                    n.root.Children().IndexOf(n.tray, i); n.root.Children().RemoveAt(i); holder.Children().Append(n.tray); set(L"barEnds", L"8"); set(L"barApps", L"left"); rev(); ApplyBarStyle(h, n.root); Pump(200);
                }
                set(L"barStyle", L"0"); rev(); ApplyBarStyle(h, n.root); Pump(100); Check("seen: off, Windows' margins", dots.Margin().Left == 2 && weather.Margin().Left == 0, dots.Margin().Left);
                set(L"barStyle", L"1"); set(L"barApps", L"windows"); list.Children().IndexOf(dots, i); list.Children().RemoveAt(i); items->centered = was; g_barAppsHooked = false;
                if (widgets) { weather.Content(nullptr); weather.Width(150); }
                rev(); ApplyBarStyle(h, n.root); Pump(200);
            }
            {   // All apps behind Windows' "..." button: it's told there's only room for that, and for what can't go there
                TaskbarLayout_MeasureOverride_Original = [](void*, void*, winrt::Windows::Foundation::Size room, winrt::Windows::Foundation::Size*) { g_told = room; return 0; };
                auto told = [&] { TaskbarLayout_MeasureOverride_Hook(nullptr, nullptr, { 1000, 48 }, nullptr); return (double)g_told.Width; };
                const HWND others[] = { wnd }; std::vector<std::shared_ptr<BarStyleOn>> away; for (HWND o : others) { away.push_back(g_barStyles->at(o)); g_barStyles->erase(o); }
                std::vector<Button> open; for (int i = 0; i < 3; i++) { Button x = winrt::make<AppBtn>().as<Button>(); x.Width(44); x.Height(44); x.MinWidth(0); x.Padding({ 0, 0, 0, 0 }); open.push_back(x); list.Children().InsertAt(list.Children().Size() - 1, x); }
                set(L"barPadLeft", L"0"); set(L"barAppsCollapse", L"1"); rev(); ApplyBarStyle(h, n.root); Pump(200);
                Check("collapse: not before Windows' function is hooked", told() == 1000, told());
                g_barCollapseHooked = true; Pump(100); ApplyBarStyle(h, n.root); Pump(200);
                const double fixed = (widgets ? 158 : 0) + 5 * 44 + 120 + 8;   // Widgets with its margin, what isn't an app, the tray, the first button's room
                Check("collapse: room for the rest and one button", std::abs(told() - (fixed + 45)) <= 1 && g_told.Height == 48, told());
                Check("the bar noticed", state(h)->collapsed);
                Button dots = winrt::make<MoreBtn>().as<Button>(); dots.Width(38); dots.Height(44); dots.MinWidth(0);
                { Grid in; for (const wchar_t* name : { L"LeftOverflowButtonDivider", L"RightOverflowButtonDivider", L"Dots" }) { Border side; side.Name(name); side.Width(1); side.Height(24); in.Children().Append(side); } dots.Content(in); }   // held by the tree only, as Windows' are
                auto sees = [&](const wchar_t* name) { auto side = BarButtonPart(dots, name); return side ? side.Opacity() : -1.0; };
                list.Children().InsertAt(list.Children().Size() - 1, dots); Pump(200);
                Check("the lines beside it are gone, its dots aren't", sees(L"LeftOverflowButtonDivider") == 0 && sees(L"RightOverflowButtonDivider") == 0 && sees(L"Dots") == 1, sees(L"LeftOverflowButtonDivider"));
                Check("and for that button's own size", std::abs(told() - (fixed + 39)) <= 1, told());
                Check("the player doesn't take it for a full taskbar", BarAppsCollapsed());
                n.tray.Width(60); Pump(300);
                Check("the tray got shorter: Windows is asked again, and it settles", std::abs(state(h)->room - (fixed - 60 + 39)) <= 1, state(h)->room);
                Check("without going on about it", state(h)->appMoves <= 13, state(h)->appMoves);
                n.tray.Width(120); set(L"barAppsCollapse", L"0"); rev(); ApplyBarStyle(h, n.root); Pump(200);
                Check("off: all the room again", told() == 1000 && !state(h)->collapsed, told());
                Check("and its lines", sees(L"LeftOverflowButtonDivider") == 1 && sees(L"RightOverflowButtonDivider") == 1, sees(L"LeftOverflowButtonDivider"));
                list.Children().RemoveAt(list.Children().Size() - 2); for (int i = 0; i < 3; i++) list.Children().RemoveAt(list.Children().Size() - 2);
                g_barCollapseHooked = false; TaskbarLayout_MeasureOverride_Original = nullptr; g_barStyles->emplace(wnd, away[0]); rev(); ApplyBarStyle(h, n.root); Pump(200);
            }
            {   // Windows takes the tray out of the list, and puts it back
                uint32_t i = 0; set(L"barPadLeft", L"60"); rev(); holder.Children().Clear(); n.root.Children().Append(n.tray); ApplyBarStyle(h, n.root); Pump(200);
                Check("a tray outside the list", near1(span(n.tray, n.root, false).second, 992) && near1(span(list, n.root, false).first, 68) && apps[0].Margin().Left == 0 && weather.Margin().Left == 0, span(list, n.root, false).first);
                n.root.Children().IndexOf(n.tray, i); n.root.Children().RemoveAt(i); holder.Children().Append(n.tray); ApplyBarStyle(h, n.root); Pump(200);
                Check("and into it again", near1(span(n.tray, n.root, false).second, 992) && near1(span(list, n.root, false).first, 0), span(n.tray, n.root, false).second);
            }
            g_unloading = true; ApplyBarStyle(h, nullptr); g_unloading = false; Pump(100);
            bool own = list.ReadLocalValue(FrameworkElement::MarginProperty()) == DependencyProperty::UnsetValue() && near1(span(n.tray, n.root, false).second, 1000) && weather.Margin().Left == 0;
            for (auto& a : apps) own = own && a.Margin().Left == 0 && (a == apps[0] || a.ReadLocalValue(FrameworkElement::MarginProperty()) == DependencyProperty::UnsetValue());   // a part next to Start had it write its 0 back
            Check("26300: given back", own);
            page.Children().RemoveAtEnd(); DestroyWindow(h);
        }
        set(L"barWidth", L"100");
        set(L"barPadLeft", L"10"); set(L"barPadRight", L"10"); rev();

        // Islands
        set(L"barShape", L"islands"); set(L"barButtons", L"rounded"); rev(); ApplyBarStyle(wnd, b.root); Pump(100);
        Check("apps and tray: two islands", on->shown == 2, (double)on->shown);
        s = on->pills[0].spot; Check("apps island", near1(s.X, 412 - 10) && near1(s.Width, 176 + 20), s.X);
        s = on->pills[1].spot; Check("tray island ends before the wall, padding and all", near1(s.X, 862 - 10) && near1(s.X + s.Width, 992), s.X + s.Width);
        b.clock.Margin({ 0, 0, 4, 0 }); Pump(500); s = on->pills[1].spot; Check("and as far from the clock as asked", near1(s.X + s.Width, 992) && near1(span(b.clock, b.root, false).second, 982), span(b.clock, b.root, false).second); b.clock.Margin({ 0, 0, 0, 0 }); Pump(500);
        auto app0 = b.list.Children().GetAt(0).as<Button>(); Check("button corners", app0.CornerRadius().TopLeft == 8, app0.CornerRadius().TopLeft);
        {   // an own radius, a share of the button, the player's, and everything the player's
            auto tl = [&] { rev(); ApplyBarStyle(wnd, b.root); Pump(60); return app0.CornerRadius(); };
            set(L"barButtons", L"custom"); set(L"barButtonCornerRadius", L"3 5 7 9"); LoadSettings(); auto r = tl(); Check("own corners on the apps", r.TopLeft == 3 && r.TopRight == 5 && r.BottomRight == 7 && r.BottomLeft == 9, r.TopLeft);
            set(L"barButtonCornerRadius", L"50%"); LoadSettings(); r = tl(); const double side = std::min(app0.ActualWidth(), app0.ActualHeight()) - 4; Check("a share of the button", side > 0 && std::abs(r.TopLeft - side / 2) < 0.01, r.TopLeft);
            set(L"cornerRadius", L"6"); set(L"barButtons", L"player"); LoadSettings(); r = tl(); Check("the player's corners on the apps", r.TopLeft == 6 && r.BottomLeft == 6, r.TopLeft);
            set(L"barButtons", L"windows"); set(L"cornersForAll", L"1"); LoadSettings(); r = tl(); Check("everywhere means the apps too", r.TopLeft == 6, r.TopLeft);
            Check("and the cover and the buttons", g_settings.albumArtCornerRadiusTL == 6 && g_settings.buttonCornerRadiusBR == 6, g_settings.albumArtCornerRadiusTL);
            set(L"cornersForAll", L"0"); set(L"barButtons", L"rounded"); LoadSettings(); r = tl(); Check("and back", r.TopLeft == 8, r.TopLeft);
        }
        auto parked = b.App(1, 2, 3); parked.Margin({ -10000, 0, 9956, 0 }); b.list.Children().InsertAt(0, parked); Pump(400);
        Check("a parked button is left out", on->shown == 2, (double)on->shown); b.list.Children().RemoveAt(0); Pump(400);
        int passes = 0; auto token = b.root.LayoutUpdated([&](auto&&, auto&&) { passes++; }); Pump(600); Check("layout settles", passes < 5, passes);
        b.list.Children().Append(b.App(150, 124, 226)); Pump(60);
        const double mid = on->pills[0].box.ActualWidth(); Check("an opened app glides", mid > 196.5 && mid < 239.5, mid);
        Pump(500); Check("and gets there", near1(on->pills[0].box.ActualWidth(), 220 + 20), on->pills[0].box.ActualWidth());
        Check("the new button has the corners too", b.list.Children().GetAt(4).as<Button>().CornerRadius().TopLeft == 8);
        passes = 0; Pump(600); Check("layout settles again", passes < 5, passes); b.root.LayoutUpdated(token);
        // A player without a background gets an island of its own, one with a background brings it
        Grid player; player.Width(200); player.Height(40); player.HorizontalAlignment(HorizontalAlignment::Left); player.Margin({ 20, 0, 0, 0 }); b.root.Children().Append(player);
        g_playerGrid = player; g_playerInjectedOnWnd = wnd; g_injectionParent = b.root; Pump(300);
        Check("a bare player has an island", on->shown == 3 && near1(on->pills[0].spot.X, 10), (double)on->shown);
        g_settings.backgroundType = BackgroundType::Acrylic; b.root.InvalidateArrange(); player.Width(201); Pump(300); Check("a player with a background doesn't", on->shown == 2, (double)on->shown);
        g_playerGrid = nullptr; g_injectionParent = nullptr; b.root.Children().RemoveAtEnd(); Pump(200);

        // Windows rebuilt its background
        b.control.Children().Clear(); Grid host2; winrt::Windows::UI::Xaml::Shapes::Rectangle fill2; host2.Children().Append(fill2); b.control.Children().Append(host2); Pump(100);
        ApplyBarStyle(wnd, b.root); Pump(100); auto on2 = state(wnd); Check("moved into the new background", on2 && on2 != on && on2->host == host2 && fill2.Opacity() == 0);
        Check("the old one got its own back", near1(b.fill.Opacity() * 10, 7) && b.host.Children().Size() == 2, b.fill.Opacity());
        on = nullptr;
        // The Styler, then off
        g_taskbarStylerOn = true; ApplyBarStyle(wnd, b.root); Check("waits for the Styler", !state(wnd) && host2.Children().Size() == 1 && fill2.Opacity() == 1); g_taskbarStylerOn = false;
        ApplyBarStyle(wnd, b.root); Check("and comes back", (bool)state(wnd));
        g_unloading = true; ApplyBarStyle(wnd, nullptr); g_unloading = false;
        Check("unload gives everything back", !state(wnd) && host2.Children().Size() == 1 && fill2.Opacity() == 1 && app0.ReadLocalValue(Control::CornerRadiusProperty()) == DependencyProperty::UnsetValue());

        // Standing taskbar
        page.Children().Clear(); Bar v(true, 700); page.Children().Append(v.root); Pump(200); rev(); ApplyBarStyle(wnd, v.root); Pump(100); on = state(wnd);
        Check("standing: two islands", on && on->shown == 2, on ? (double)on->shown : -1);
        s = on->pills[0].spot; Check("standing apps island", near1(s.X, 4) && near1(s.Width, 40) && near1(s.Y, 262 - 10) && near1(s.Height, 196), s.Y);
        s = on->pills[1].spot; Check("standing tray island ends before the wall", near1(s.Y + s.Height, 692), s.Y + s.Height);
        const Thickness ev = EdgeMargin(PlayerPosition::TaskbarLeftEdge, v.root, nullptr, true); Check("standing: padding is at the top", near1(ev.Top, 18 + g_settings.playerMarginLeft) && ev.Left == 0, ev.Top);
        g_unloading = true; ApplyBarStyle(wnd, nullptr); g_unloading = false; on = nullptr;

        // The whole taskbar, narrower: still at the edge, its content on it, a line at its ends too
        {
            page.Children().Clear(); Bar w(false, 1000); page.Children().Append(w.root); Pump(200);
            set(L"barShape", L"full"); set(L"barWidth", L"60"); set(L"barLine", L"1"); rev(); ApplyBarStyle(wnd, w.root); Pump(200); on = state(wnd);
            s = on->pills[0].spot; Check("whole taskbar at 60%", near1(s.X, 200) && near1(s.Width, 600) && s.Y == 0 && near1(s.Height, w.root.ActualHeight()), s.Width);
            Check("the tray came in with it", near1(span(w.tray, w.root, false).second, 800 - g_settings.barPadRight), span(w.tray, w.root, false).second);
            const auto lines = on->pills[0].box.BorderThickness(); Check("a line at its ends", lines.Left == 1 && lines.Right == 1 && lines.Top + lines.Bottom == 1);
            set(L"barWidth", L"100"); rev(); ApplyBarStyle(wnd, w.root); Pump(200); s = on->pills[0].spot;
            Check("and at 100% all of it", s.X == 0 && near1(s.Width, 1000) && on->pills[0].box.BorderThickness().Left == 0, s.Width);
            set(L"barLine", L"1"); set(L"barShape", L"islands"); g_unloading = true; ApplyBarStyle(wnd, nullptr); g_unloading = false; on = nullptr;
        }

        // A new song: the background's colors flow into the next ones, and turn around halfway too
        {
            page.Children().Clear(); Bar t(false, 1000); page.Children().Append(t.root); Pump(100);
            using C = winrt::Windows::UI::Color; auto alike = [](C a, C b, int by) { return std::abs(a.R - b.R) <= by && std::abs(a.G - b.G) <= by && std::abs(a.B - b.B) <= by; };
            HWND h = CreateWindowExW(WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP, 0, 0, 1000, 48, nullptr, nullptr, inst, nullptr);
            auto song = [&](const wchar_t* gradient) { set(L"barBackgroundColor2", gradient); rev(); ApplyBarStyle(h, t.root); };
            auto first = [&] { return state(h)->pills[0].box.Background().as<LinearGradientBrush>().GradientStops().GetAt(0).Color(); };
            set(L"barStyle", L"1"); set(L"barBackgroundType", L"gradient"); set(L"barBackgroundOpacity", L"100"); set(L"barLine", L"1"); set(L"barLineColor", L"200 0 0>0 0 200"); set(L"barLineOpacity", L"100");
            song(L"200 0 0>0 0 200"); Pump(100); Check("the first colors are there at once", alike(first(), { 255, 200, 0, 0 }, 3), first().R);
            song(L"0 200 0>200 200 0"); Pump(30); Check("a new song starts from the old colors", first().R > 150 && first().G < 60, first().R);
            Pump(420); const C mid = first(); Check("and is on its way halfway", mid.R > 20 && mid.R < 180 && mid.G > 20 && mid.G < 180, mid.R);
            song(L"0 0 200>0 0 0"); Pump(20); Check("the next one starts from there", alike(first(), mid, 45), first().R);
            Pump(1100); Check("and gets there", alike(first(), { 255, 0, 0, 200 }, 1), first().B);
            auto edge = state(h)->pills[0].box.BorderBrush().try_as<LinearGradientBrush>(); Check("the edge line too", edge && alike(edge.GradientStops().GetAt(0).Color(), { 255, 200, 0, 0 }, 1));
            g_unloading = true; ApplyBarStyle(h, nullptr); g_unloading = false; set(L"barBackgroundType", L"acrylic"); set(L"barLine", L"0"); rev(); DestroyWindow(h);
        }

        // "Use the player's corners everywhere": every part and the taskbar, at the player's radius
        {
            set(L"barStyle", L"1"); set(L"barShape", L"floating"); set(L"barBackgroundCornerRadius", L"30%"); set(L"weatherBackgroundCornerRadius", L"4"); set(L"cornerRadius", L"6"); LoadSettings();
            const auto& c = g_settings; Check("own corners", c.cornerRadiusTL == 6 && c.weatherBg.cornerRadiusTL == 4 && c.barBg.cornerRadiusTL == -30, c.cornerRadiusTL);
            set(L"cornersForAll", L"1"); LoadSettings(); Check("the player's corners", c.cornerRadiusTL == 6 && c.barBg.cornerRadiusTL == 6 && c.weatherBg.cornerRadiusBR == 6 && c.albumArtDetachedBg.cornerRadiusTR == 6, c.barBg.cornerRadiusTL);
            set(L"cornerRadius", L"50%"); LoadSettings(); Check("and they follow it", c.barBg.cornerRadiusBL == -50 && c.clockWidgetBg.cornerRadiusTL == -50, c.barBg.cornerRadiusBL);
            set(L"cornersForAll", L"0"); LoadSettings(); Check("off, their own", c.weatherBg.cornerRadiusTL == 4 && c.barBg.cornerRadiusTL == -30, c.weatherBg.cornerRadiusTL);
            set(L"cornerRadius", L"6"); set(L"barShape", L"islands"); set(L"barBackgroundCornerRadius", L"12"); LoadSettings(); rev();
        }

        // "Reset all settings" gives Windows' taskbar back too, and everything else as it came
        {
            page.Children().Clear(); Bar t(false, 1000); Grid frame; frame.Name(L"TaskbarFrame"); frame.Children().Append(t.root); t.root.Height(std::nan("")); frame.Height(48); page.Children().Append(frame); Pump(200);
            HWND h = CreateWindowExW(WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP, 0, 0, 1000, 48, nullptr, nullptr, inst, nullptr);
            const auto before = std::pair(t.list.Margin(), t.tray.Margin());
            for (auto [k, v] : { std::pair(L"barStyle", L"1"), { L"barWidth", L"65" }, { L"barIconSize", L"32" }, { L"barPadLeft", L"0" }, { L"barHideIndicators", L"1" }, { L"barBackgroundType", L"solid" },
                                 { L"hideClock", L"1" }, { L"hideStartButton", L"1" }, { L"playerMakeRoom", L"1" }, { L"vizEnabled", L"1" }, { L"playerWidth", L"300 500" } }) set(k, v);
            SetSettingOverrideRaw(L"MainSettings.MediaButtonsSettings.mediaButtons.__item.play", L"0");
            rev(); ApplyBarStyle(h, frame); Pump(100); ApplyBarStyle(h, frame);
            Check("before the reset: styled", state(h) && g_settings.hideClock && !(t.list.Margin() == before.first), frame.Height());
            ResetAllSettings(); rev(); ApplyBarStyle(h, frame); Pump(100);
            Check("reset: Windows' own taskbar is back", !state(h) && frame.Height() == 48 && t.list.Margin() == before.first && t.tray.Margin() == before.second, frame.Height());
            const ModSettings fresh; const auto& c = g_settings;
            Check("reset: the taskbar's settings", !c.barStyle && c.barWidth == 100 && c.barIconSize == 24 && c.barPadLeft == 10 && !c.barHideIndicators && !c.hideClock && !c.hideStartButton);
            Check("reset: the rest", !c.playerMakeRoom && c.vizEnabled == fresh.vizEnabled && c.playerMinWidth == 0 && c.playerMaxWidth == 0 && GetSettingOverride(L"MainSettings.MediaButtonsSettings.mediaButtons.__item.play", L"") == L"1");
            Check("reset: the clicks", c.playerLeftClick == L"open_mini_player" && c.playerRightClick == L"open_context_menu" && c.albumArtLeftDoubleClick == L"open_app" && g_svNumClickActionCards == 3 && g_svNumWheelActionCards == 2, g_svNumClickActionCards);
            Check("reset: nothing left unsaved", !HasUnsavedSettings());
            DestroyWindow(h); set(L"barStyle", L"1"); rev();
        }

        // Every look, lying and standing, for the pictures
        page.Children().Clear(); Pump(50);
        StackPanel lying, standing; lying.Spacing(10); standing.Orientation(Orientation::Horizontal); standing.Spacing(14); page.Children().Append(lying); page.Children().Append(standing);
        std::vector<Bar> bars; std::vector<HWND> wnds;
        for (const auto& look : BAR_LOOKS) {
            for (const auto& [k, val] : LookValues(look, BAR_LOOK_BASE)) set(k.c_str(), val);
            LoadSettings();
            for (bool vertical : { false, true }) {
                bars.emplace_back(vertical, vertical ? 330 : 900); (vertical ? standing : lying).Children().Append(bars.back().root); Pump(60);
                HWND h = CreateWindowExW(0, L"lookt", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, inst, nullptr); wnds.push_back(h); g_barStyleRevision++; ApplyBarStyle(h, bars.back().root); Pump(80);
                if (auto o = state(h)) { try { o->rootGrid.LayoutUpdated(o->layoutToken); } catch (...) {} Check("every look has a background", o->shown >= 1); }   // the next look's settings aren't for this one
                else Check("only Windows' own has none", !g_settings.barStyle);
            }
        }
        Pump(400); Shot(page, g_testLight ? L"bar_light.bmp" : L"bar_dark.bmp"); Pump(5000, true);

        // A monitor unplugged: its taskbar's window is gone, the next pass on another one lets go of it
        const size_t before = g_barStyles->size(); auto lost = state(wnds.back()); auto lostHost = lost ? lost->host : nullptr;
        DestroyWindow(wnds.back()); ApplyBarStyle(wnds.front(), bars.front().root);
        Check("a gone taskbar is let go of", lost && !state(wnds.back()) && g_barStyles->size() <= before && lostHost.Children().Size() == 2 && lost->pills.empty(), (double)g_barStyles->size());
        lost = nullptr;

        {   // Nothing playing: a note on the empty cover's square instead of a second play icon, and dim buttons
            set(L"barStyle", L"1"); set(L"barShape", L"floating"); rev(); page.Children().Clear();
            auto song = [](bool on, bool cover) { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = on; g_media.isPlaying = false; g_media.title = on ? L"Song" : L""; if (cover) g_media.thumbnailBytes = MakeGeneratedCover(L"lanterns2"); else g_media.thumbnailBytes.clear(); g_media.thumbnailHash = cover; };
            Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left); ForgetPlayerHandles(); Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row); Pump(200);
            auto look = [&](const char* what, bool on, bool cover, bool icon, const wchar_t* shot) { song(on, cover); g_testSession = on; RefreshPlayerContents(); Pump(500);
                auto note = FindMediaChild(L"EmptyIconBorder"); const bool shown = note && note.Visibility() == Visibility::Visible;
                Check(what, shown == icon && (FindMediaChild(L"PauseIconOverlay").Opacity() > 0.5) == on, shown);
                for (auto name : { PREV_BTN_NAME, PLAY_BTN_NAME, NEXT_BTN_NAME }) { auto b = FindMediaChild(name).as<Button>(); const double dim = b.Content().as<TextBlock>().Opacity(); Check("its buttons", b.IsEnabled() == on && b.Visibility() == Visibility::Visible && near1(dim * 100, on ? 100 : 35), dim); }
                double x = 0, y = 0; if (icon && shown) { LayoutOffsetWithin(note, row, x, y); Check("the square starts where a cover does", near1(x, 4), x); }
                Shot(page, shot); Pump(3000, true); };
            look("a paused song: the play icon on its cover", true, true, false, L"idlesong.bmp"); look("nothing playing: the note", false, false, true, L"idle.bmp");
            look("a song without a cover: no note", true, false, false, L"idlenocover.bmp"); look("nothing again", false, false, true, L"idle2.bmp"); look("and a song with a cover", true, true, false, L"idlesong2.bmp");
            g_testSession = true; g_playerGrid = nullptr; ForgetPlayerHandles();
        }
        // The gallery and the page
        page.Children().Clear(); page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, (BYTE)(g_testLight ? 243 : 32), (BYTE)(g_testLight ? 243 : 32), (BYTE)(g_testLight ? 243 : 32) }));
        xs::s_light = g_testLight; SetSettingOverrideRaw(xs::ACCENT_KEY, L"57 193 253"); page.Width(700); page.HorizontalAlignment(HorizontalAlignment::Left);
        for (const auto& [k, val] : LookValues(BAR_LOOKS[1], BAR_LOOK_BASE)) set(k.c_str(), val);
        page.Children().Append(xs::BuildPresetTiles(TASKBAR_GALLERY)); Pump(500); Shot(page, g_testLight ? L"barlooks_light.bmp" : L"barlooks_dark.bmp"); Pump(5000, true);
        page.Children().Clear(); xs::s_pagePanel = page; set(L"barShape", L"floating");
        const auto cats = CollectSettingsForDisplay();
        const auto cat = std::find_if(cats.begin(), cats.end(), [](auto const& c) { return c.label == L"Taskbar"; });
        Check("the page is there, under Windows taskbar", cat != cats.end() && cat->group == L"Windows taskbar" && cats.back().group == L"This mod");
        if (cat != cats.end()) { xs::BuildPage(*cat); Pump(600); Shot(page, g_testLight ? L"barpage_light.bmp" : L"barpage_dark.bmp"); Pump(5000, true);
            page.Children().Clear(); set(L"barStyle", L"0"); xs::BuildPage(*cat); Pump(600); Shot(page, L"barpage_off.bmp"); Pump(5000, true); }
        fprintf(g_out, "%d checks, %d failed\n", g_checks, g_bad);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
