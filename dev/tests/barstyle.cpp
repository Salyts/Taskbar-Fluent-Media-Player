// Tests the taskbar style on a stand-in for Windows' taskbar, lying and standing.
#include "common.h"

static int g_checks, g_bad;
static void Check(const char* what, bool ok, double got = 0) { g_checks++; if (!ok) { g_bad++; fprintf(g_out, "FAILED %s (%.1f)\n", what, got); fflush(g_out); } }

struct Bar {
    Grid root, control, host, tray;
    winrt::Windows::UI::Xaml::Shapes::Rectangle fill, stroke;
    StackPanel list;
    static SolidColorBrush Paint(BYTE a, BYTE r, BYTE g, BYTE b) { return SolidColorBrush(winrt::Windows::UI::Color{ a, r, g, b }); }
    Button App(BYTE r, BYTE g, BYTE b) {
        Button x; x.Width(44); x.Height(44); x.Padding({ 0, 0, 0, 0 }); x.MinWidth(0); x.Background(Paint(30, 128, 128, 128));
        Border icon; icon.Width(24); icon.Height(24); icon.CornerRadius({ 5, 5, 5, 5 }); icon.Background(Paint(255, r, g, b)); x.Content(icon);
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
        time.HorizontalAlignment(HorizontalAlignment::Center); time.VerticalAlignment(VerticalAlignment::Center); tray.Children().Append(time);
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
        const Thickness em = EdgeMargin(PlayerPosition::TaskbarLeftEdge, b.root, nullptr, false); Check("the player keeps inside the bar", near1(em.Left, 8 + g_settings.playerMarginLeft), em.Left);

        // Islands
        set(L"barShape", L"islands"); set(L"barButtons", L"rounded"); rev(); ApplyBarStyle(wnd, b.root); Pump(100);
        Check("apps and tray: two islands", on->shown == 2, (double)on->shown);
        s = on->pills[0].spot; Check("apps island", near1(s.X, 412 - 6) && near1(s.Width, 176 + 12), s.X);
        s = on->pills[1].spot; Check("tray island stays on the taskbar", near1(s.X, 880 - 6) && near1(s.X + s.Width, 1000), s.X + s.Width);
        auto app0 = b.list.Children().GetAt(0).as<Button>(); Check("button corners", app0.CornerRadius().TopLeft == 8, app0.CornerRadius().TopLeft);
        auto parked = b.App(1, 2, 3); parked.Margin({ -10000, 0, 9956, 0 }); b.list.Children().InsertAt(0, parked); Pump(400);
        Check("a parked button is left out", on->shown == 2, (double)on->shown); b.list.Children().RemoveAt(0); Pump(400);
        int passes = 0; auto token = b.root.LayoutUpdated([&](auto&&, auto&&) { passes++; }); Pump(600); Check("layout settles", passes < 5, passes);
        b.list.Children().Append(b.App(150, 124, 226)); Pump(60);
        const double mid = on->pills[0].box.ActualWidth(); Check("an opened app glides", mid > 188.5 && mid < 231.5, mid);
        Pump(500); Check("and gets there", near1(on->pills[0].box.ActualWidth(), 220 + 12), on->pills[0].box.ActualWidth());
        Check("the new button has the corners too", b.list.Children().GetAt(4).as<Button>().CornerRadius().TopLeft == 8);
        passes = 0; Pump(600); Check("layout settles again", passes < 5, passes); b.root.LayoutUpdated(token);
        // A player without a background gets an island of its own, one with a background brings it
        Grid player; player.Width(200); player.Height(40); player.HorizontalAlignment(HorizontalAlignment::Left); player.Margin({ 20, 0, 0, 0 }); b.root.Children().Append(player);
        g_playerGrid = player; g_playerInjectedOnWnd = wnd; g_injectionParent = b.root; Pump(300);
        Check("a bare player has an island", on->shown == 3 && near1(on->pills[0].spot.X, 14), (double)on->shown);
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
        s = on->pills[0].spot; Check("standing apps island", near1(s.X, 4) && near1(s.Width, 40) && near1(s.Y, 262 - 6) && near1(s.Height, 188), s.Y);
        g_unloading = true; ApplyBarStyle(wnd, nullptr); g_unloading = false; on = nullptr;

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

        // The gallery and the page
        page.Children().Clear(); page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, (BYTE)(g_testLight ? 243 : 32), (BYTE)(g_testLight ? 243 : 32), (BYTE)(g_testLight ? 243 : 32) }));
        xs::s_light = g_testLight; SetSettingOverrideRaw(xs::ACCENT_KEY, L"57 193 253"); page.Width(700); page.HorizontalAlignment(HorizontalAlignment::Left);
        for (const auto& [k, val] : LookValues(BAR_LOOKS[1], BAR_LOOK_BASE)) set(k.c_str(), val);
        page.Children().Append(xs::BuildPresetTiles(TASKBAR_GALLERY)); Pump(500); Shot(page, g_testLight ? L"barlooks_light.bmp" : L"barlooks_dark.bmp"); Pump(5000, true);
        page.Children().Clear(); xs::s_pagePanel = page;
        const auto cats = CollectSettingsForDisplay();
        const auto cat = std::find_if(cats.begin(), cats.end(), [](auto const& c) { return c.label == L"Taskbar style"; });
        Check("the page is there, under Windows taskbar", cat != cats.end() && cat->group == L"Windows taskbar" && cats.back().group == L"App");
        if (cat != cats.end()) { xs::BuildPage(*cat); Pump(600); Shot(page, g_testLight ? L"barpage_light.bmp" : L"barpage_dark.bmp"); Pump(5000, true); }
        fprintf(g_out, "%d checks, %d failed\n", g_checks, g_bad);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
