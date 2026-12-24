// Tests the settings window; "settings.exe light" for the light theme.
#define TEST_HAS_SESSION (g_currentSession != nullptr)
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
    { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = false; g_media.thumbnailBytes.clear(); }
    page.Child(nullptr); page.Width(470); page.Child(xs::BuildPresetTiles()); Pump(500); Shot(page, L ? L"light_idle.bmp" : L"dark_idle.bmp"); Pump(5000, true);
    fprintf(g_out, "%d checks, %d failed\n", checks, bad);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
