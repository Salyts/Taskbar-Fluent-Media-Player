// Tests the custom text widgets, their words and formats.
#include "common.h"

static int bad = 0, checks = 0;
static void Is(const std::wstring& got, const std::wstring& want, const char* what) { checks++; if (got != want) { bad++; fprintf(g_out, "FAILED %s: got '%ls' want '%ls'\n", what, got.c_str(), want.c_str()); } }
static void Is(long long got, long long want, const char* what) { Is(std::to_wstring(got), std::to_wstring(want), what); }
static void Set(const wchar_t* k, const wchar_t* v) { auto key = WholeSettingKey(k); SetSettingOverrideRaw(key.empty() ? k : key, v); }
static void Pure() {
    { SYSTEMTIME u{}, z{}; GetSystemTime(&u); auto h = [&](const wchar_t* c) { return TimeInZone(c, z) ? ((z.wHour * 60 + z.wMinute) - (u.wHour * 60 + u.wMinute) + 2880) % 1440 : -1; };   // zone test, in winter
      Is(h(L"New York"), 1140, "New York"); Is(h(L"tokyo"), 540, "Tokyo"); Is(h(L"London"), 0, "London"); Is(h(L"Riga"), 120, "Riga"); Is(h(L"UTC"), 0, "UTC"); Is(h(L"Kolkata"), 330, "Kolkata"); Is(h(L"Pacific"), 960, "Pacific"); Is(h(L"Nowhere"), -1, "nowhere"); }
    auto val = [](const std::wstring& n, const std::wstring& a) -> std::optional<std::wstring> {
        if (n == L"a") return L"1"; if (n == L"none") return L""; if (n == L"arg") return a; return std::nullopt; };
    Is(ExpandWords(L"x %a% y", val), L"x 1 y", "word"); Is(ExpandWords(L"%A%%a%", val), L"11", "two words, any case");
    Is(ExpandWords(L"%none%|%a%", val), L"1", "empty line goes"); Is(ExpandWords(L"%a%|%a%", val), L"1\n1", "two lines");
    Is(ExpandWords(L"100%", val), L"100%", "lone percent"); Is(ExpandWords(L"100%% %a%", val), L"100% 1", "double percent");
    Is(ExpandWords(L"5% of %a%", val), L"5% of 1", "percent before a word"); Is(ExpandWords(L"%what% %a%", val), L"%what% 1", "unknown word stays");
    Is(ExpandWords(L"%arg:HH:mm%", val), L"HH:mm", "argument with colons"); Is(ExpandWords(L"", val), L"", "empty"); Is(ExpandWords(L"|||", val), L"", "only lines");
    Is(IsoWeek(2026, 1, 1), 1, "week"); Is(IsoWeek(2027, 1, 1), 53, "week 53 of 2026"); Is(IsoWeek(2024, 12, 30), 1, "week 1 of 2025"); Is(IsoWeek(2026, 12, 23), 52, "today's week"); Is(IsoWeek(2023, 1, 1), 52, "sunday jan 1"); Is(IsoWeek(2021, 1, 4), 1, "monday w1");
    { SYSTEMTIME m{ 2026, 12, 3, 23, 15, 4, 5, 0 }; auto f = [&](const wchar_t* p) { return FormatMoment(p, m).value_or(L"(none)"); };
      Is(f(L"HH:mm:ss"), L"15:04:05", "moment time"); Is(f(L"dd'.'MM HH:mm"), L"23.12 15:04", "date then time"); Is(f(L"HH:mm - yyyy"), L"15:04 - 2026", "time then date");
      Is(f(L"'dM' HH"), L"dM 15", "quoted letters"); Is(f(L"HH 'to' dd 'Mm' mm"), L"15 to 23 Mm 04", "quotes in the middle"); Is(f(L"--"), L"--", "no letters"); Is(f(L"HH dd HH dd"), L"15 23 15 23", "back and forth");
      Is(ClockLine(true, true, L"'x' yyyy").starts_with(L"x 20"), 1, "own clock line"); Is(ClockLine(true, true, L" "), ClockWidgetText(true, true), "blank is Windows' own"); }
    { Readouts r; auto w = [&](const wchar_t* n, const wchar_t* a = L"") { return ReadoutWord(n, a, r, 25).value_or(L"(none)"); };
      Is(w(L"vram"), L"\u2013", "no vram"); Is(w(L"vramused"), L"\u2013", "no vram used"); Is(w(L"vramtotal"), L"\u2013", "no vram total"); Is(w(L"gputemp"), L"\u2013", "no temp"); Is(w(L"net"), L"\u2013", "no net"); Is(w(L"disk"), L"\u2013", "no disk"); Is(w(L"watts"), L"", "no watts"); Is(w(L"batterytime"), L"", "no battery time");
      r.vramUsedGb = 2; r.vramGb = 8; r.gpuTemp = 40; r.down = 1e6; r.up = 5e5; r.diskRead = 1024 * 1024; r.diskWrite = 2048 * 1024; r.watts = 12.34; r.batterySeconds = 2 * 3600 + 5 * 60 + 59; r.ramUsedGb = 15.96; r.ramGb = 31.8;
      Is(w(L"vram"), L"25%", "vram"); Is(w(L"vramused"), L"2.0 GB", "vram used"); Is(w(L"vramtotal"), L"8.0 GB", "vram total"); Is(w(L"gputemp"), L"40\u00B0C", "temp c"); Is(w(L"gputemp", L"F"), L"104\u00B0F", "temp f");
      Is(w(L"down", L"mbit"), L"8.0 Mbit/s", "mbit"); Is(w(L"net", L"Mbit"), L"12.0 Mbit/s", "net mbit"); Is(w(L"net"), L"1.4 MB/s", "net"); Is(w(L"disk"), L"3.0 MB/s", "disk"); Is(w(L"watts"), L"12.3 W", "watts"); Is(w(L"batterytime"), L"2:05", "battery time"); Is(w(L"ramused"), L"16.0 GB", "ram used"); Is(w(L"ramtotal"), L"31.8 GB", "ram total");
      SYSTEMTIME st{}; GetLocalTime(&st); tm t0{}; t0.tm_year = st.wYear - 1900; t0.tm_mon = st.wMonth - 1; t0.tm_mday = st.wDay; t0.tm_hour = 12; mktime(&t0); Is(w(L"dayofyear"), std::to_wstring(t0.tm_yday + 1), "day of year");
      Is(w(L"zone", L"Tokyo:'t' HH:mm").starts_with(L"t "), 1, "zone with a format"); Is(w(L"zone", L"Nowhere:HH"), L"(none)", "zone nowhere"); Is(w(L"zone", L"Tokyo").empty(), 0, "zone plain");
      { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.title = L"Song"; g_media.artist = L"Band"; g_media.album = L"Disc"; } Is(w(L"title") + w(L"artist") + w(L"album"), L"SongBandDisc", "song words"); Is(w(L"cputemp"), L"(none)", "not a word");
      for (const auto& raw : SplitCommaList(TEXT_PART_WORDS)) { const std::wstring word = TrimCopy(raw); const size_t c = word.find(L':'); Is(ReadoutWord(word.substr(0, c), c == std::wstring::npos ? L"" : word.substr(c + 1), r, 25).has_value(), 1, ("listed word " + ToUtf8(word)).c_str()); } }
    Is(CountdownText(0), L"0:00", "0"); Is(CountdownText(1), L"0:01", "rounds up"); Is(CountdownText(25 * 60000), L"25:00", "25"); Is(CountdownText(3600000), L"1:00:00", "hour");
    Is(SpeedText(-1), L"\u2013", "speed none"); Is(SpeedText(0), L"0 KB/s", "0"); Is(SpeedText(1024 * 1500), L"1.5 MB/s", "mb"); Is(SpeedText(1024.0 * 1024 * 250), L"250 MB/s", "big");
    Is(GpuPercent({}), -1, "gpu none"); Is(GpuPercent({ {L"pid_1_luid_0x0_0x1_phys_0_eng_0_engtype_3D", 20}, {L"pid_2_luid_0x0_0x1_phys_0_eng_0_engtype_3D", 15.4}, {L"pid_1_luid_0x0_0x1_phys_0_eng_1_engtype_Copy", 30} }), 35, "gpu sum per engine"); Is(GpuPercent({ {L"pid_1_luid_1", 80}, {L"pid_2_luid_1", 80} }), 100, "gpu cap");
    Is(BluetoothAddressIn(L"BTHENUM\\DEV_A1B2C3D4E5F6\\7&1&0&BLUETOOTHDEVICE_A1B2C3D4E5F6"), L"a1b2c3d4e5f6", "bt dev");
    Is(BluetoothAddressIn(L"BTHENUM\\{0000111E-0000-1000-8000-00805F9B34FB}_VID&00010000_PID&0000\\7&1&0&A1B2C3D4E5F6_C00000000"), L"a1b2c3d4e5f6", "bt service");
    Is(IsOpenableTarget(L"https://a.b"), 1, "web"); Is(IsOpenableTarget(L"C:\\x.exe"), 1, "path"); Is(IsOpenableTarget(L"\\\\srv\\x"), 0, "unc"); Is(IsOpenableTarget(L"file://x"), 0, "file:"); Is(IsOpenableTarget(L"calc.exe"), 0, "bare"); Is(IsOpenableTarget(L""), 0, "none");
    auto write = [](const wchar_t* n, const char* d, size_t l) { FILE* f = _wfopen(n, L"wb"); fwrite(d, 1, l, f); fclose(f); wchar_t p[MAX_PATH]; GetFullPathNameW(n, MAX_PATH, p, nullptr); return std::wstring(p); };
    Is(ReadLocalText(write(L"r1.txt", "\xEF\xBB\xBFh\xC3\xA9", 6), 100), L"h\u00E9", "utf-8 with a mark"); Is(ReadLocalText(write(L"r2.txt", "\xFF\xFEh\0i\0", 6), 100), L"hi", "utf-16"); Is(ReadLocalText(write(L"r3.txt", "", 0), 100), L"", "empty file"); Is(ReadLocalText(write(L"r4.txt", "123456", 6), 3), L"123", "limit"); Is(ReadLocalText(L"\\\\nohost\\x.txt", 10), L"", "network"); Is(ReadLocalText(L"C:\\nope\\x", 10), L"", "missing");
}
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("widgets.txt", "w");
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    try {
    WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = inst; wc.lpszClassName = L"lookt"; RegisterClassW(&wc);
    HWND wnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP | WS_VISIBLE, 40, 40, 900, 1500, nullptr, nullptr, inst, nullptr);
    auto mgr = winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
    winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource src;
    auto native = src.as<IDesktopWindowXamlSourceNative>(); native->AttachToWindow(wnd);
    HWND island = nullptr; native->get_WindowHandle(&island); SetWindowPos(island, nullptr, 0, 0, 900, 1500, SWP_SHOWWINDOW);
    StackPanel page; page.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 32, 32, 32 })); page.Padding({ 16, 16, 16, 16 }); page.Spacing(10); page.RequestedTheme(ElementTheme::Dark);
    page.VerticalAlignment(VerticalAlignment::Top); page.HorizontalAlignment(HorizontalAlignment::Left); page.Width(840);
    src.Content(page);
    Pure();
    for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
    SetSettingOverrideRaw(xs::ACCENT_KEY, L"57 193 253"); xs::s_light = false;
    for (auto k : { L"statsWidgetEnabled", L"batteryWidgetEnabled", L"volumeWidgetEnabled", L"utilityWidgetEnabled" }) Set(k, L"1");
    Set(L"statsWidgetFormat", L"CPU %cpu% GPU %gpu% %gputemp%|RAM %ram% %ramused%/%ramtotal% VRAM %vram% %vramused%/%vramtotal% \u2193%down% \u2191%up% net %net:mbit% disk %disk% r %diskread% w %diskwrite%"); Set(L"batteryWidgetFormat", L"%battery% [%bluetooth%]"); Set(L"volumeWidgetFormat", L"%volume%|%device%");
    Set(L"utilityWidgetFormat", L"W%week% %date:ddd d MMM% %time:HH:mm%|Tokyo %zone:Tokyo% NY %zone:New York% UTC %zone:UTC% %zone:Nowhere% %timer% %file%"); Set(L"statsWidgetInterval", L"1");
    wchar_t fp[MAX_PATH]; GetFullPathNameW(L"r1.txt", MAX_PATH, fp, nullptr); Set(L"utilityWidgetFile", fp);
    Set(L"hideFullscreen", L"0");   // a fullscreen app on this PC would stop the widgets
    LoadSettings();
    g_readoutsWake = CreateEventW(nullptr, FALSE, FALSE, nullptr); g_readoutsRunning = true;
    ULONGLONG t0 = GetTickCount64(); std::thread reader(ReadoutsLoop); Pump(3500);
    StackPanel parts; parts.Orientation(Orientation::Horizontal); parts.Spacing(18);
    for (int i = 0; i < TEXT_PART_COUNT; i++) { fprintf(g_out, "part %d: '%s' tip '%s'\n", i, ToUtf8(g_textPartViews[i].text).c_str(), ToUtf8(g_textPartViews[i].tip).c_str()); auto e = BuildTextPart(i); e.Height(48); parts.Children().Append(e); }
    { ULONGLONG a = GetTickCount64(); auto bt = ReadBluetoothBatteries(); fprintf(g_out, "bluetooth %zu in %llu ms\n", bt.size(), GetTickCount64() - a); PcCounters g; a = GetTickCount64(); g.gpu.Read(); fprintf(g_out, "gpu first %llu ms\n", GetTickCount64() - a); a = GetTickCount64(); g.gpu.Read(); fprintf(g_out, "gpu next %llu ms\n", GetTickCount64() - a); auto od = OutputDevices(); fprintf(g_out, "%zu output devices, %d current\n", od.size(), (int)std::count_if(od.begin(), od.end(), [](auto& d) { return d.current; })); }
    { LARGE_INTEGER q0, q1, hz; QueryPerformanceFrequency(&hz); QueryPerformanceCounter(&q0); GraphicsCard c; for (int i = 0; i < 20; i++) c = ReadGraphicsCard(); QueryPerformanceCounter(&q1);
      fprintf(g_out, "card '%s' %.0f MB %d C, %.2f ms each\n", ToUtf8(c.counters).c_str(), c.memory / 1048576, c.temperature, 1000.0 * (q1.QuadPart - q0.QuadPart) / hz.QuadPart / 20);
      DWORD h0 = 0, h1 = 0; GetProcessHandleCount(GetCurrentProcess(), &h0); for (int i = 0; i < 200; i++) ReadGraphicsCard(); GetProcessHandleCount(GetCurrentProcess(), &h1); Is(h1 <= h0 + 2, 1, "no handles left open"); }
    // a timer: runs, rings, and a click puts it back
    g_countdownEnd = GetTickCount64() + 300; WakeReadouts(); { const ULONGLONG a = GetTickCount64(); while (!g_textPartViews[TEXT_PART_UTILITY].alert && GetTickCount64() - a < 6000) Pump(20); fprintf(g_out, "alert %llu ms after the timer\n", GetTickCount64() - a - 300); } Is(g_countdownRang, 1, "timer rang"); Is(g_textPartViews[TEXT_PART_UTILITY].alert, 1, "alert"); ClickTextPart(TEXT_PART_UTILITY); Is(g_countdownRang, 0, "click stops it"); Is(g_countdownEnd, 0, "not restarted"); ClickTextPart(TEXT_PART_UTILITY); Is(g_countdownEnd != 0, 1, "next click starts it"); ClickTextPart(TEXT_PART_UTILITY); Is(g_countdownEnd, 0, "next click stops it");
    Set(L"batteryWidgetEnabled", L"0"); LoadSettings(); Pump(700); Is(g_textPartViews[TEXT_PART_BATTERY].text, L"", "off: no text");
    for (auto k : { L"statsWidgetEnabled", L"volumeWidgetEnabled", L"utilityWidgetEnabled" }) Set(k, L"0"); LoadSettings();
    { ULONGLONG a = GetTickCount64(); while (g_readoutsRunning && GetTickCount64() - a < 5000) Pump(20); Is(g_readoutsRunning, 0, "reader ends when all are off"); fprintf(g_out, "ended after %llu ms\n", GetTickCount64() - a); reader.join(); }
    for (auto k : { L"statsWidgetEnabled", L"utilityWidgetEnabled" }) Set(k, L"1"); Set(L"utilityWidgetClick", L"open"); LoadSettings();
    Set(L"clockWidgetEnabled", L"1"); LoadSettings();
    auto clockText = [&]() { auto h = BuildClockContainer(); auto of = [&](const wchar_t* n) { return std::wstring(FindChildByName(h, n).as<TextBlock>().Text()); }; return of(L"FluentMedia_ClockTime") + L"/" + of(L"FluentMedia_ClockDate"); };
    Is(clockText(), ClockWidgetText(true, false) + L"/" + ClockWidgetText(false, false), "clock: Windows' own");
    Set(L"clockWidgetTimeFormat", L"'T' HH"); Set(L"clockWidgetDateFormat", L"yyyy'!'"); LoadSettings();
    { SYSTEMTIME st{}; GetLocalTime(&st); wchar_t want[32]; swprintf_s(want, L"T %02d/%d!", st.wHour, st.wYear); Is(clockText(), want, "clock: own formats"); }
    Set(L"clockWidgetTimeFormat", L"HH:mm:ss"); Set(L"clockWidgetDateFormat", L"ddd d MMM"); LoadSettings(); { auto e = BuildClockContainer(); e.Height(48); parts.Children().Append(e); }
    Is(xs::IsRowShown(L"MainSettings.ClockWidgetSetting.clockWidgetTimeFormat", L"", L""), 1, "time format row"); Set(L"clockWidgetShow", L"date");
    Is(xs::IsRowShown(L"MainSettings.ClockWidgetSetting.clockWidgetTimeFormat", L"", L""), 0, "no time format row"); Is(xs::IsRowShown(L"MainSettings.ClockWidgetSetting.clockWidgetDateFormat", L"", L""), 1, "date format row"); Set(L"clockWidgetShow", L"both");
    Set(L"statsWidgetFormat", L"CPU %cpu% %gputemp%|VRAM %vram%"); LoadSettings();
    page.Children().Append(parts);
    // the settings pages with their badges
    CollectSettingsForDisplay(); xs::s_cats = CollectSettingsForDisplay();
    for (const wchar_t* label : { L"Custom widgets", L"Overview" }) {
        xs::s_pagePanel = StackPanel(); xs::s_pagePanel.Width(780);
        page.Children().Append(xs::s_pagePanel);
        for (auto& cat : xs::s_cats) if (cat.label == label) { Is(xs::HasNewSetting(cat, xs::s_seenNewNow), std::wstring(label) != L"Overview", "page has new"); xs::BuildPage(cat); Is(xs::HasNewSetting(cat, xs::s_seenNewNow), 0, "seen after its page"); }
    }
    { StackPanel nav; nav.Width(230); nav.HorizontalAlignment(HorizontalAlignment::Left); for (int i = 0; i < (int)xs::s_cats.size(); i++) if (xs::s_cats[i].label == L"Buttons" || xs::s_cats[i].label == L"Custom widgets") nav.Children().Append(xs::MakeNavItem(i)); page.Children().Append(nav); }
    auto shown = [](const wchar_t* k) { return xs::IsRowShown(k, L"", L""); };
    Is(shown(L"MainSettings.UtilityWidgetSetting.utilityWidgetOpen"), 1, "program row with open"); Set(L"utilityWidgetClick", L"auto"); Is(shown(L"MainSettings.UtilityWidgetSetting.utilityWidgetOpen"), 0, "no program row"); 
    Is(shown(L"MainSettings.VolumeWidgetSetting.volumeWidgetClick"), 0, "off: no rows"); Is(shown(L"MainSettings.StatsWidgetSetting.statsWidgetInterval"), 1, "on: rows");
    Is(shown(L"AppearanceSettings.BackgroundStyleSettings.acrylicStrength"), 0, "no acrylic"); Set(L"lyricsBackgroundType", L"acrylic"); Is(shown(L"AppearanceSettings.BackgroundStyleSettings.acrylicStrength"), 1, "lyrics acrylic"); Is(shown(L"AppearanceSettings.BackgroundStyleSettings.materialOpacity"), 1, "lyrics material");
    Pump(800); Shot(page, L"w.bmp"); Pump(5000, true);
    fprintf(g_out, "%d checks, %d failed\n", checks, bad);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
