// Tests the settings window; "settings.exe light" for the light theme.
#define TEST_HAS_SESSION (g_currentSession != nullptr)
static bool g_storeOk = true;   // no Windhawk here to store anything
static BOOL TestStore() { return g_storeOk; }
#define Wh_SetStringValue(...) TestStore()
#define Wh_SetIntValue(...) TestStore()
#include "common.h"
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen(wcsstr(GetCommandLineW(), L"light") ? "settings_light.txt" : "settings_dark.txt", "w");
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    try {
    WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = inst; wc.lpszClassName = L"lookt"; RegisterClassW(&wc);
    HWND wnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP | WS_VISIBLE, 40, 40, 720, 760, nullptr, nullptr, inst, nullptr);
    auto mgr = winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
    winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource src;
    auto native = src.as<IDesktopWindowXamlSourceNative>(); native->AttachToWindow(wnd);
    HWND island = nullptr; native->get_WindowHandle(&island); SetWindowPos(island, nullptr, 0, 0, 720, 760, SWP_SHOWWINDOW);
    g_testLight = wcsstr(GetCommandLineW(), L"light"); xs::s_light = g_testLight;
    const bool L = g_testLight; int bad = 0, checks = 0;
    auto check = [&](bool ok, const char* what, const wchar_t* which = L"") { checks++; if (!ok) { bad++; fprintf(g_out, "FAILED %s %ls\n", what, which); } };
    if (!L) {   // The real window: change something and press Save at once. It's kept, the window closes, and the change is put into effect
        HANDLE th = CreateThread(nullptr, 0, xs::ThreadProc, nullptr, 0, nullptr);
        for (int i = 0; i < 100 && !(xs::s_hostWnd && xs::s_root && xs::s_applyTimer); i++) Pump(100);
        Pump(800); const std::wstring key = WholeSettingKey(L"solidOpacity"); g_applyingSettings = true; g_taskbarWnd = wnd; g_svLiveApplied = false; bool pressed = false;
        check(xs::s_hostWnd != nullptr, "the settings window opens");
        SetWindowPos(xs::s_hostWnd, nullptr, 60, 60, 1000, 760, SWP_NOZORDER | SWP_NOACTIVATE); Pump(300);
        for (int part : { 0, 1, 2, 3, 5, 6, 9, 4 }) {   // "Settings" in a part's menu: that part's page, and its card in sight
            std::wstring at; double y = -1; xs::s_askedPart = part; PostMessageW(xs::s_hostWnd, xs::WM_XS_PART, 0, 0); Pump(600);
            xs::s_root.Dispatcher().RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, [&] { at = xs::s_cats[xs::s_selectedIdx].label;
                for (auto const& c : xs::s_pagePanel.Children()) if (auto t = c.try_as<TextBlock>(); t && t.FontSize() == 14 && t.Text() == SettingsUI::Loc(xs::LP_PARTS[part + 1].label)) y = t.TransformToVisual(xs::s_pageScroll).TransformPoint({ 0, 0 }).Y; }); Pump(200);
            const wchar_t* want = part == 0 ? L"Media" : part == 1 ? L"Info" : part == 2 ? L"Buttons" : part == 3 ? L"Visualizer" : part == 6 ? L"Lyrics" : L"Widgets";
            check(at == want, "a part's settings: its page", at.c_str()); if (want[0] == L'W') check(y >= 0 && y < 400, "its card in sight", std::to_wstring(y).c_str());
        }
        std::function<void(DependencyObject const&)> press = [&](DependencyObject const& o) {
            if (auto b = o.try_as<Button>()) if (winrt::Windows::UI::Xaml::Automation::Peers::ButtonAutomationPeer p(b); p.GetName() == SettingsUI::Loc(L"Save")) { pressed = true; p.Invoke(); return; }
            for (int i = 0; i < VisualTreeHelper::GetChildrenCount(o) && !pressed; i++) press(VisualTreeHelper::GetChild(o, i)); };
        auto save = [&](bool ok) { g_storeOk = ok; pressed = false; if (xs::s_root) xs::s_root.Dispatcher().RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, [&] { SetOverrideLive(key, L"37"); xs::ScheduleApply(); press(xs::s_root); }); };
        save(false); Pump(800); check(pressed && xs::s_hostWnd, "it stays open when nothing could be saved");
        Pump(2000); g_svLiveApplied = false; save(true);   // the button says "Couldn't save" for a moment
        for (int i = 0; i < 50 && WaitForSingleObject(th, 0) != WAIT_OBJECT_0; i++) Pump(100);
        check(pressed, "Save is there"); check(WaitForSingleObject(th, 0) == WAIT_OBJECT_0 && !xs::s_hostWnd, "Save closes the window");
        check(SettingsUI::g_savedOverrides.count(key) && SettingsUI::g_savedOverrides[key] == L"37", "and keeps the change"); check(g_svLiveApplied, "in effect, though saved before it was");
        SettingsUI::g_savedOverrides.clear(); g_settingOverrides.clear(); g_applyingSettings = false; g_taskbarWnd = nullptr; g_svLiveApplied = false; CloseHandle(th);
    }
    for (auto k : { L"showAlbumArt", L"showTrackTitle", L"showTrackArtist", L"showMediaButtons" }) SetSettingOverrideRaw(WholeSettingKey(k), L"1");
    for (auto k : { L"solidOpacity", L"gradientAngle", L"blurOverlayStrength", L"artistColorOpacity", L"vizBehindOpacity", L"vizBarCornerRadius", L"progressBarHeight", L"progressBarVizHeight", L"progressBarVizBarWidth", L"progressBarVizGap" })
        SetSettingOverrideRaw(WholeSettingKey(k), LookValues(SETTINGS_PRESETS[0])[k]);   // numbers: this test has no Windhawk to read them from
    CollectSettingsForDisplay();
    SetSettingOverrideRaw(xs::ACCENT_KEY, L"57 193 253");
    g_media.hasMedia = true; g_media.title = L"Paper Lanterns at Low Tide"; g_media.artist = L"The Harbour Lights";
    g_media.thumbnailBytes = MakeGeneratedCover(L"lanterns2"); g_media.thumbnailHash = 1;
    g_cachedAlbumPalette = ExtractAlbumPalette(g_media.thumbnailBytes); g_cachedPaletteHash = 1;
    Border page; page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, (BYTE)(L ? 243 : 32), (BYTE)(L ? 243 : 32), (BYTE)(L ? 243 : 32) })); page.Padding({ 16, 16, 16, 16 }); page.RequestedTheme(L ? ElementTheme::Light : ElementTheme::Dark);
    page.VerticalAlignment(VerticalAlignment::Top); page.HorizontalAlignment(HorizontalAlignment::Left);
    src.Content(page);
    page.Width(700); 
    auto click = [](Button const& b) { winrt::Windows::UI::Xaml::Automation::Peers::ButtonAutomationPeer(b).Invoke(); Pump(150); };
    auto name = [](Button const& b) { return std::wstring(winrt::Windows::UI::Xaml::Automation::AutomationProperties::GetName(b)); };
    auto show = [&]() { page.Child(nullptr); auto p = xs::BuildPresetTiles(); page.Child(p); Pump(120); std::vector<Button> v;
        for (auto const& c : p.Children()) if (auto g = c.try_as<Grid>()) for (auto const& x : g.Children()) v.push_back(x.as<Button>());
        for (auto const& c : p.Children()) if (auto b = c.try_as<Button>()) v.push_back(b);
        return v; };
    auto values = [&]() { std::map<std::wstring, std::wstring> m; for (auto& [k, v] : LookValues(SETTINGS_PRESETS[0])) { auto key = WholeSettingKey(k); check(!key.empty(), "setting exists", k.c_str()); m[k] = xs::RuleCurrentValue(key.c_str()); } return m; };
    auto used = [&](std::vector<Button> const& v) { int n = 0, at = -1; for (size_t i = 0; i < std::size(SETTINGS_PRESETS); i++) if (name(v[i]).find(L", ") != std::wstring::npos) { n++; at = (int)i; } return n == 1 ? at : -100 - n; };
    const size_t N = std::size(SETTINGS_PRESETS);
    auto v = show();
    check(v.size() == N, "no undo button at first"); check(used(v) == 0, "untouched settings show Default in use");
    for (auto& [k, val] : LookValues(SETTINGS_PRESETS[0])) if (xs::RuleCurrentValue(WholeSettingKey(k).c_str()) != val) fprintf(g_out, "default differs: %ls is '%ls' look '%ls'\n", k.c_str(), xs::RuleCurrentValue(WholeSettingKey(k).c_str()).c_str(), val.c_str());
    // the user's own look, with a setting outside the looks
    SetSettingOverrideRaw(WholeSettingKey(L"vizColor"), L"1 2 3"); SetSettingOverrideRaw(WholeSettingKey(L"titleFont"), L"arial");
    const auto mine = values(); const std::wstring order = xs::RuleCurrentValue(L"PlayerMenuSettings.miniPlayerLayout");
    v = show(); check(used(v) == -100, "own look: none in use");
    for (size_t i : { 9, 3, 6, 0, 7, 1, 8, 4, 2, 5 }) {
        g_settingsDraftDirty = false;
        click(v[i]); v = show();
        check(used(v) == (int)i, "in use after click", SETTINGS_PRESETS[i].name);
        check(values() == LookValues(SETTINGS_PRESETS[i]), "exactly this look, nothing left over", SETTINGS_PRESETS[i].name);
        check(g_settingsDraftDirty, "counts as unsaved", SETTINGS_PRESETS[i].name);
        check(v.size() == N + 1, "undo offered");
    }
    check(order == xs::RuleCurrentValue(L"PlayerMenuSettings.miniPlayerLayout"), "other settings untouched");
    click(v[N]); v = show(); check(values() == mine, "undo gives back the first look"); check(v.size() == N, "undo gone afterwards");
    click(v[7]); v = show(); Pump(500); Shot(page, L ? L"light.bmp" : L"dark.bmp"); Pump(5000, true);
    {   // Rows: every switch ends where the others do, chevron or not, and its whole row takes the click
        for (auto k : { L"albumArtDetached", L"lyricsEnabled" }) SetSettingOverrideRaw(WholeSettingKey(k), L"1");
        StackPanel body; page.Child(body); page.Height(NAN); xs::s_pagePanel = body; int rows = 0, folded = 0;
        for (const auto& cat : CollectSettingsForDisplay()) {
            if (cat.label != L"Settings" && cat.label != L"Media" && cat.label != L"Lyrics") continue;
            for (auto const& card : cat.cards) if (card.folded) xs::s_expanderOpen[L"__fold:" + card.title] = true;
            body.Children().Clear(); xs::BuildPage(cat); Pump(300);
            std::function<void(DependencyObject const&)> walk = [&](DependencyObject const& at) {
                for (int i = 0, n = VisualTreeHelper::GetChildrenCount(at); i < n; i++) { auto c = VisualTreeHelper::GetChild(at, i); auto sw = c.try_as<Grid>();
                    if (!sw || sw.Width() != 40 || sw.Height() != 20) { walk(c); continue; }
                    auto row = VisualTreeHelper::GetParent(sw).try_as<Grid>(); if (!row || row.ActualWidth() < 300) continue;
                    double x = 0, y = 0, rx = 0, ry = 0; LayoutOffsetWithin(sw, body, x, y); LayoutOffsetWithin(row, body, rx, ry); rows++;
                    const double from = x + 40, edge = body.ActualWidth() - from;   // 19: the card's edge and padding; 59: a chevron after it
                    const bool header = std::abs(edge - 55) < 1.5 || std::abs(edge - 59) < 1.5; folded += header;
                    check(header || std::abs(edge - 19) < 1.5 || row.CornerRadius().TopLeft == 6, "switch at the card's end", (cat.label + L" " + std::to_wstring(edge)).c_str());
                    const auto origin = body.TransformToVisual(nullptr).TransformPoint({ 0, 0 });
                    if (origin.Y + ry + row.ActualHeight() > 740 || !row.IsHitTestVisible()) continue;   // off this small window
                    for (const double px : { rx + 2, rx + 40, rx + row.ActualWidth() / 2, x + 20 }) { bool found = false;
                        for (auto const& el : VisualTreeHelper::FindElementsInHostCoordinates(winrt::Windows::Foundation::Point{ (float)(origin.X + px), (float)(origin.Y + ry + row.ActualHeight() / 2) }, page)) found = found || el == row;
                        check(found, "the row takes the click", (cat.label + L" at " + std::to_wstring(px)).c_str()); }
                } };
            walk(body); Shot(page, (cat.label == L"Settings" ? std::wstring(L"rows_other") : cat.label == L"Lyrics" ? L"rows_lyrics" : L"rows_art").append(L ? L"_light.bmp" : L"_dark.bmp").c_str()); Pump(5000, true);
        }
        fprintf(g_out, "%d switches, %d with a chevron\n", rows, folded); check(rows > 15, "rows were looked at"); page.Child(nullptr);
    }
    {   // With its main switch off a page has only that switch, and so does a card
        StackPanel body; page.Child(body); xs::s_pagePanel = body; int pages = 0;
        auto flip = [&](const auto& row, const wchar_t* v) { SetSettingOverrideRaw(row.key, v); for (const auto& k : row.linkedKeys) SetSettingOverrideRaw(k, v); };
        for (const auto& cat : CollectSettingsForDisplay()) {
            if (cat.enabledRow.key.empty()) continue;
            pages++;
            flip(cat.enabledRow, L"0"); body.Children().Clear(); xs::BuildPage(cat); check(body.Children().Size() == 2, "off: the title and the switch", cat.label.c_str());
            flip(cat.enabledRow, L"1"); body.Children().Clear(); xs::BuildPage(cat); check(body.Children().Size() > 3, "on: the rest too", cat.label.c_str());
        }
        check(pages == 7, "every page with a main switch", std::to_wstring(pages).c_str());
        for (const auto& cat : CollectSettingsForDisplay()) for (const auto& card : cat.cards) {
            if (card.title != L"Clock" || !card.expander) continue;
            double tall[2]; for (const bool on : { false, true }) { flip(card.rows[0], on ? L"1" : L"0"); SettingCategory one; one.label = L"x"; one.cards = { card }; body.Children().Clear(); xs::BuildPage(one); Pump(200); tall[on] = body.ActualHeight(); }
            check(tall[0] < 180 && tall[1] > tall[0] + 100, "a card that's off is one row", (std::to_wstring(tall[0]) + L" " + std::to_wstring(tall[1])).c_str()); pages++; flip(card.rows[0], L"0");
        }
        check(pages == 8, "the clock's card was looked at"); page.Child(nullptr);
    }
    { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = false; g_media.thumbnailBytes.clear(); }
    {   // Widgets > All widgets: one row sets all six, shows what they have, and keeps nothing itself
        const auto had = values();
        for (const wchar_t* v2 : { L"22%", L"7%" }) { SetOverrideLive(L"__allWidgets.CornerRadius", v2); check(RowValue(L"__allWidgets.CornerRadius") == v2, "the shared row shows the new value", v2);
            for (auto base : WIDGET_BASES) check(GetSettingOverride(std::wstring(base) + L"BackgroundCornerRadius", L"") == v2, "each widget gets it", base); }
        check(!HasSettingOverridePrefix(L"__allWidgets") && !g_editedOverrideKeys.contains(L"__allWidgets.CornerRadius"), "nothing of its own to save"); check(values() == had, "the player's look is untouched");
        const std::wstring own = std::wstring(WIDGET_BASES[1]) + L"BackgroundCornerRadius", hover = std::wstring(WIDGET_BASES[1]) + L"BackgroundHoverEffect", bar = L"TaskbarStyleSettings.barBackgroundCornerRadius";
        SetSettingOverrideRaw(std::wstring(WIDGET_BASES[1]) + L"Enabled", L"1"); SetSettingOverrideRaw(std::wstring(WIDGET_BASES[1]) + L"BackgroundType", L"inherit");
        check(xs::IsRowShown(own, L"") && xs::IsRowShown(hover, L""), "a widget with the player's background has both");
        const wchar_t* all = L"AppearanceSettings.BackgroundStyleSettings.cornersForAll", *player = L"AppearanceSettings.BackgroundStyleSettings.cornerRadius"; SetSettingOverrideRaw(L"TaskbarStyleSettings.barStyle", L"1"); check(xs::IsRowShown(own, L"") && xs::IsRowShown(bar, L""), "each has its own corner row");
        SetSettingOverrideRaw(all, L"1"); check(!xs::IsRowShown(own, L"") && !xs::IsRowShown(L"__allWidgets.CornerRadius", L"") && !xs::IsRowShown(bar, L"") && xs::IsRowShown(hover, L"") && xs::IsRowShown(player, L""), "with the player's corners everywhere only the player's row is left");
        SetSettingOverrideRaw(all, L"0"); SetSettingOverrideRaw(L"TaskbarStyleSettings.barStyle", L"0");
    }
    {   // Several switches as one dropdown: every option can be picked and is the one shown afterwards
        int picks = 0; for (const auto& cat : CollectSettingsForDisplay()) for (const auto& card : cat.cards) for (const auto& row : card.rows) { if (row.sets.empty()) continue;
            picks++; const int had = xs::PickedOption(row); check(had >= 0, "shows what's set", row.label.c_str());
            check(row.sets.size() == row.options.size() && std::any_of(row.sets[0].begin(), row.sets[0].end(), [&](auto const& p) { return p.first == row.key; }), "its key is one it sets", row.label.c_str());
            for (int i = (int)row.sets.size() - 1; i >= 0; i--) { for (const auto& [k, v] : row.sets[i]) { check(FindSettingSpec(k) != nullptr, "a real setting", k.c_str()); SetSettingOverrideRaw(k, v); } check(xs::PickedOption(row) == i, "the picked option shows", (row.label + L" " + row.options[i].label).c_str()); }
            for (const auto& [k, v] : row.sets[std::max(had, 0)]) SetSettingOverrideRaw(k, v); }
        check(picks == 11, "all the merged dropdowns", std::to_wstring(picks).c_str());
        const wchar_t* viz = L"PlayerMenuSettings.miniPlayerSeekViz"; const wchar_t* knob = L"PlayerMenuSettings.miniPlayerSeekBarKnob"; SetSettingOverrideRaw(viz, L"1"); check(!xs::IsRowShown(knob, L""), "no handle on the bars"); SetSettingOverrideRaw(viz, L"0"); check(xs::IsRowShown(knob, L""), "a handle on the line");
    }
    {   // The sidebar in a short window: fades only at an end with more to scroll to
        Grid area; area.Width(232); area.Height(360); area.HorizontalAlignment(HorizontalAlignment::Left); xs::s_cats = CollectSettingsForDisplay();
        auto nav = xs::BuildNavList(); area.Children().Append(nav); xs::AddScrollFades(area, nav, 2, 4); page.Child(area); xs::NavSelect(3, false); xs::RefreshScrollFades(); Pump(300);
        auto at = [&](double y, double top, double bottom, const wchar_t* what) {
            nav.ChangeView(nullptr, winrt::box_value(y).as<winrt::Windows::Foundation::IReference<double>>(), nullptr, true); Pump(300);
            check(xs::s_scrollFades[2].solid.Opacity() == top && xs::s_scrollFades[3].solid.Opacity() == bottom, "sidebar fades", what); };
        check(nav.ScrollableHeight() > 100, "the sidebar scrolls");
        at(0, 0, 1, L"at the top"); at(nav.ScrollableHeight(), 1, 0, L"at the end"); at(100, 1, 1, L"in between");
        Shot(page, L ? L"nav_light.bmp" : L"nav_dark.bmp"); Pump(5000, true);
        area.Height(3000); Pump(300); check(xs::s_scrollFades[2].solid.Opacity() == 0 && xs::s_scrollFades[3].solid.Opacity() == 0, "no fades when it all fits");
        for (auto& f : xs::s_scrollFades) f = {};
    }
    page.Child(nullptr); page.Width(470); page.Child(xs::BuildPresetTiles()); Pump(500); Shot(page, L ? L"light_idle.bmp" : L"dark_idle.bmp"); Pump(5000, true);
    fprintf(g_out, "%d checks, %d failed\n", checks, bad);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
