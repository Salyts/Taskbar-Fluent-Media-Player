// Tests karaoke, kept lyrics, the sleep timer, the moon (asks lrclib.net).
#include "common.h"
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("lyrics.txt", "w");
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

    { TextBlock warm; warm.Text(L"warm"); page.Children().Append(warm); Pump(800); }
    int checks = 0, bad = 0;
    auto Is = [&](auto a, auto b, const char* what) { checks++; if (!(a == b)) { bad++; fprintf(g_out, "FAIL %s\n", what); } };
    auto Set = [&](const wchar_t* k, const wchar_t* v) { auto key = WholeSettingKey(k); if (key.empty()) { fprintf(g_out, "NO KEY %ls\n", k); bad++; } SetSettingOverrideRaw(key, v); };
    for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
    for (auto k : { L"lyricsKaraoke", L"lyricsEnabled", L"lyricsOnline" }) Set(k, L"1");
    LoadSettings(); g_media.hasMedia = true; g_media.isPlaying = true; g_media.canSeek = true;
    for (auto q : { L"/api/search?track_name=Blinding%20Lights&artist_name=The%20Weeknd", L"/api/search?track_name=Lemon&artist_name=Kenshi%20Yonezu" }) {
        std::string body; const bool ok = HttpsGet(L"lrclib.net", q, body); auto hits = ParseLrclib(body);
        size_t timed = 0; for (auto& h : hits) timed += h.HasWords(); fprintf(g_out, "%ls: ok %d, %zu bytes, %zu hits, %zu with words\n", q, ok, body.size(), hits.size(), timed);
        for (auto& h : hits) if (h.HasWords() && !h.synced.empty()) {
            LyricsState st = PickLyrics({ h }, h.duration); size_t withWords = 0, nonEmpty = 0; double off = 0; int n = 0; LyricsState plain = st; for (auto& l : plain.lines) { l.words.clear(); l.endMs = -1; } Karaoke::MarkLines(plain.lines);
            for (size_t i = 0; i < st.lines.size(); i++) { auto& l = st.lines[i]; if (l.text.empty()) continue; nonEmpty++; withWords += !l.words.empty();
                const int until = i + 1 < st.lines.size() ? st.lines[i + 1].ms : l.ms + 5000; double last = 0;
                for (int ms = l.ms; ms < until; ms += 50) { const double at = Karaoke::SungLetters(l, ms); if (at + 1e-6 < last || at > (double)l.text.size()) { bad++; fprintf(g_out, "FAIL goes back or out: line %zu\n", i); break; } last = at; }
                for (auto& w : l.words) { off += std::fabs(Karaoke::SungLetters(plain.lines[i], w.ms) - (double)w.at); n++; } }
            fprintf(g_out, "  %zu of %zu lines timed by word, a guess is %.1f letters off on average\n", withWords, nonEmpty, n ? off / n : 0); Is(withWords * 10 >= nonEmpty * 9, true, "most lines have words");
            { wchar_t p[MAX_PATH]; GetFullPathNameW(L"kept", MAX_PATH, p, nullptr); g_testFolder = p; }
            const std::wstring key = std::wstring(L"a\"b\\c\n\u7C73") + q; KeepLyrics(key, { h }); auto again = ReadKeptLyrics(key);
            Is(again.size(), (size_t)1, "kept: one version"); if (again.size() == 1) { Is(again[0].synced, h.synced, "kept: same lines"); Is(again[0].timed, h.timed, "kept: same words"); Is(again[0].track, h.track, "kept: same title"); Is(std::fabs(again[0].duration - h.duration) < 0.01, true, "kept: length"); Is(again[0].plain, h.plain, "kept: plain"); }
            Is(ReadKeptLyrics(key + L"x").size(), (size_t)0, "another song: none"); Is(KeptLyricsFiles(KeptLyricsFolder()).size() > 0, true, "a file"); ForgetKeptLyrics(); Is(KeptLyricsFiles(KeptLyricsFolder()).size(), (size_t)0, "forgotten");
            break;
        }
    }
    { auto Marked = [](std::vector<LyricLine> v) { Karaoke::MarkLines(v); return v; };
      auto v = Marked({ { 1000, L"Hello, my beautiful world" }, { 3000, L"" }, { 3500, L"\u266A" }, { 4000, L"\u6771\u4EAC" }, { 5000, L"\U0001F600 ok" }, { 5000, L"same time" } });
      Is(Karaoke::SungLetters(v[0], 900), 0.0, "before"); Is(Karaoke::SungLetters(v[0], 2999), 25.0, "all by the next line"); Is(Karaoke::SungLetters(v[1], 3100), 0.0, "an empty line"); Is(Karaoke::SungLetters(v[2], 3600), 1.0, "a note alone"); Is(Karaoke::SungLetters(v[5], 60000), 9.0, "the last line ends too"); Is(Karaoke::SungLetters(LyricLine{ 0, L"never marked" }, 10), 12.0, "no marks: all of it");
      auto At = [](const LyricLine& l, size_t letter) { int ms = l.ms; while (ms < l.ms + 9000 && Karaoke::SungLetters(l, ms) < (double)letter) ms++; return ms - l.ms; };
      auto two = Marked({ { 0, L"make a, strengths" }, { 4000, L"x" } }); Is(At(two[0], 8) - At(two[0], 7) < At(two[0], 7) - At(two[0], 6), true, "a comma is a breath");
      // words from another version: other breaks, commas and capitals, 2 s later, and a chorus that comes twice
      auto W = [](int ms, const wchar_t* t, std::vector<LyricLine::Word> w) { LyricLine l{ ms, t }; l.words = std::move(w); return l; };
      const std::vector<LyricLine> other = { W(3000, L"Oh, come on in", { { 3000, 0 }, { 3700, 4 }, { 4000, 9 }, { 4200, 12 } }), W(5000, L"sing it", { { 5000, 0 }, { 5400, 5 } }), W(9000, L"sing it", { { 9000, 0 }, { 9900, 5 } }) };
      std::vector<LyricLine> mine = { { 1000, L"oh come on" }, { 2200, L"In (ooh) sing it" }, { 7000, L"Sing it!" }, { 8000, L"no such line" }, { 8500, L"sing i" } };
      Karaoke::BorrowWords(mine, other);
      Is(mine[0].words.size(), (size_t)3, "borrowed"); if (mine[0].words.size() == 3) { Is(mine[0].words[1].ms, 1700, "come"); Is(mine[0].words[1].at, (size_t)3, "where come is"); }
      Is(mine[1].words.size(), (size_t)3, "without the brackets"); if (mine[1].words.size() == 3) Is(mine[1].words[2].ms, 3400, "over a line break");
      Is(mine[2].words.size(), (size_t)2, "the chorus again"); if (mine[2].words.size() == 2) Is(mine[2].words[1].ms, 7900, "the nearest one");
      Is(mine[3].words.empty() && mine[4].words.empty(), true, "nothing alike, or half a word: a guess"); }
    { const std::vector<LyricLine> lrc = { { 1000, L"a b" } };
      auto v = LinesWithWords(L"lines:\n- text: a b\n  start_ms: 1000\n  end_ms: 1900\n  words:\n  - text: a\n    start_ms: 1000\n  - text: zzz\n    start_ms: 1500\n", lrc); Is(v.size(), (size_t)0, "a word that isn't there");
      v = LinesWithWords(L"lines:\n  - text: 'it''s b'\n    start_ms: 1000\n    end_ms: 2000\n    words:\n      - text: \"it's \"\n        start_ms: 1000\n      - text: b\n        start_ms: 1500\n  - text: next\n    start_ms: 9000\nother: 1\n", lrc); Is(v.size(), (size_t)3, "indented, with a gap"); if (v.size() == 3) { Is(v[0].words.size(), (size_t)2, "two words"); Is(v[0].words[1].at, (size_t)5, "where b is"); Is(v[1].text.empty(), true, "gap"); Is(v[1].ms, 2000, "gap at"); Is(v[2].text, std::wstring(L"next"), "next"); }
      LinesWithWords(L"\x01{[lines:\n- - -\n  words:\n", lrc); LinesWithWords(L"lines:\n- text: '\n  start_ms: 5\n", lrc); }
    {   // The song's clock, with what Spotify reported around a short pause (2026-12-24): never off
        using namespace std::chrono; const auto t0 = steady_clock::time_point(hours(1)); constexpr double S = 1e7; const int64_t DUR = (int64_t)(187.6 * S);
        auto at = [&](double t) { return t0 + duration_cast<steady_clock::duration>(duration<double>(t)); };
        auto fresh = [&] { g_media.positionTicks = g_media.durationTicks = g_media.timelineLastUpdatedTicks = g_media.timelineRawPositionTicks = 0; g_media.isPlaying = false; g_media.rate = 1; g_mediaPositionTimestamp = {}; }; double rate = 1;
        // seen at t: the app said `raw` at `said`
        auto report = [&](double t, double raw, double said, bool playing, int64_t dur) { TimelineReport r{ 0, dur, (int64_t)((raw + (playing ? (t - said) * rate : 0)) * S), (int64_t)std::llround(raw * S), (int64_t)((1000 + said) * S), rate }; TakeTimeline(r, playing, at(t)); };
        auto clock = [&](double t) { return SongPositionAfter(g_media.positionTicks, g_media.durationTicks, g_media.isPlaying, duration<double>(at(t) - g_mediaPositionTimestamp).count() * g_media.rate) / S; };
        auto Near = [&](double is, double want, const char* what) { checks++; if (std::fabs(is - want) > 0.08) { bad++; fprintf(g_out, "FAIL %s: %.3f, not %.3f\n", what, is, want); } };
        std::lock_guard<std::mutex> lk(g_mediaMtx);
        fresh(); report(0.02, 40.780, -2.74, true, DUR); Near(clock(1.0), 44.52, "playing");
        SetPlaying(false, 1, at(1.10)); report(1.10, 40.780, -2.74, false, DUR); Near(clock(1.5), 44.62, "paused, nothing new: it stops where it is");
        report(1.14, 44.160, 1.10, false, DUR); Near(clock(1.9), 44.16, "where it stopped, says the app");
        SetPlaying(true, 1, at(2.05)); report(2.05, 44.160, 1.76, true, DUR); Near(clock(2.1), 44.21, "on again: the pause isn't added");
        report(2.10, 44.429, 2.05, true, DUR); report(6.33, 48.641, 6.27, true, DUR); Near(clock(10), 52.37, "to the word");
        SetPlaying(false, 1, at(10)); SetPlaying(true, 1, at(70)); report(70, 48.641, 6.27, true, DUR); Near(clock(71), 53.37, "a minute's pause, the old report still there");
        for (const double off : { -0.9, 0.9, -1.5, 1.5 }) { fresh(); report(0, 10 + off, 0, true, DUR); report(4.5, 14.5, 4.5, true, DUR); Near(clock(5), 15, "a second off is put right by the next report"); }
        fresh(); report(0, 30, 0, true, DUR); report(5, 100, 5, true, DUR); Near(clock(6), 101, "a jump forward"); report(8, 20, 8, true, DUR); Near(clock(9), 21, "and back");
        fresh(); report(0, 10, 0, true, DUR); for (int i = 1; i < 40; i++) report(i * 1.13, std::floor(10.4 + i * 1.13), i * 1.13, true, DUR); Near(clock(45), 55.4, "an app that counts whole seconds"); { const double a = clock(45); report(45, 55, 45, true, DUR); Near(clock(45), a, "doesn't make it jump"); }
        fresh(); report(0, 0, 0, true, DUR); report(30, 0, 30, true, DUR); Near(clock(31), 31, "YouTube's 0:00 again"); report(187.5, 0, 187.5, true, DUR); Near(clock(189), 1.5, "on repeat");
        fresh(); rate = 1.25; report(0, 10, 0, true, DUR); Near(clock(40), 60, "at 1.25x"); report(40, 10, 0, true, DUR); Near(clock(41), 61.25, "nothing new"); rate = 2; report(48, 70, 48, true, DUR); Near(clock(50), 74, "then 2x"); SetPlaying(true, 1, at(50)); Near(clock(51), 75, "and back to 1x"); rate = 1;
        fresh(); report(0, 180, 0, true, DUR); report(8, 0.2, 8, true, (int64_t)(240 * S)); Near(clock(9), 1.2, "the next song"); report(20, 0, 20, true, 0); Near(g_media.durationTicks / S, 0, "a live stream has no length"); fresh(); g_media.isPlaying = true;
    }
    {   // Which of LRCLIB's copies: with word times those count, else the middle one
        auto Copy = [](double len, const char* lrc, const char* timed = "") { LrclibHit h; h.duration = len; h.synced = lrc; h.timed = timed; return h; };
        const char* words = "lines:\n- text: a b\n  start_ms: 3000\n  end_ms: 3900\n  words:\n  - text: a\n    start_ms: 3000\n  - text: b\n    start_ms: 3500\n";
        auto one = OnePerLength({ Copy(200, "[00:04.80] a b"), Copy(200, "[00:03.00] a b"), Copy(200, "[00:03.10] a b"), Copy(203, "[00:04.00] a b") }); Is(one.size(), (size_t)2, "one a length"); Is(one[0].synced, std::string("[00:03.10] a b"), "the middle one");
        Is(OnePerLength({ Copy(200, "[00:03.00] a b"), Copy(200, "[00:04.80] a b", words) })[0].HasWords(), true, "the one with words");
        for (const bool karaoke : { false, true }) { g_settings.lyricsKaraoke = karaoke; auto st = PickLyrics({ Copy(200, "[00:04.80] a b", words) }, 200); Is(st.lines.size() == 1 && st.lines[0].ms == 3000, true, "matched to the sound"); }
        Is(PickLyrics({ Copy(203, "[00:04.00] far", words), Copy(202, "[00:03.00] near") }, 202).lines[0].text == L"near", true, "the right length comes first");
    }
    { SleepSong s{ L"a", 60000 }; DWORD n = 0; Is(s.Over(L"a", 30000, true, n), false, "playing"); Is(n, (DWORD)1000, "a look a second"); Is(s.Over(L"b", 200000, true, n), false, "skipped"); Is(s.Over(L"b", 900, true, n), false, "near"); Is(n, (DWORD)750, "sooner"); Is(s.Over(L"b", 200, true, n), true, "its end"); SleepSong t{ L"a", 4000 }; Is(t.Over(L"b", 200000, true, n), true, "the next one began"); SleepSong u{ L"a", -1 }; Is(u.Over(L"b", -1, true, n), true, "no length"); SleepSong p{ L"a", 200 }; Is(p.Over(L"a", 200, false, n), false, "paused at the end"); }
    { SetSleepTimer(15); Is(CheckSleepTimer() <= 60000, true, "timer runs"); g_sleepAt = GetTickCount64() - 1; Is(CheckSleepTimer(), (DWORD)INFINITE, "it's time"); Is(g_sleepMinutes.load(), 0, "off after"); }
    for (auto [t, what] : { std::pair{ 1704974220ll, "new" }, { 1706205240ll, "full" }, { 1741935300ll, "full" }, { 1705549980ll, "first quarter" } }) fprintf(g_out, "moon %s: %s\n", what, ToUtf8(MoonText(t)).c_str());
    fprintf(g_out, "microphone '%s' camera '%s'\n", ToUtf8(AppsUsing(L"microphone")).c_str(), ToUtf8(AppsUsing(L"webcam")).c_str());
    { std::thread([] { CoInitializeEx(nullptr, COINIT_MULTITHREADED); g_mediaWake = CreateEventW(nullptr, FALSE, FALSE, nullptr); StartOutputWatch(); fprintf(g_out, "output: known %d, headphones %d, bluetooth %d\n", !g_outputWatch.id.empty(), g_outputWatch.headphones, g_outputIsBluetooth.load()); StopOutputWatch(); CoUninitialize(); }).join(); }
    { std::lock_guard<std::mutex> lk(g_lyricsMtx); g_lyrics = LyricsState{}; g_lyrics.status = LyricsStatus::Synced; g_lyrics.lines = { { 0, L"The first line of the song" }, { 9000, L"I said ooh I'm blinded by the lights" }, { 13000, L"\u0646\u062D\u0646 \u0647\u0646\u0627 \u0627\u0644\u0622\u0646" }, { 60000, L"The last one that is quite a bit longer than the others are, so it wraps" } }; Karaoke::MarkLines(g_lyrics.lines); g_lyricsVersion++; }
    { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.durationTicks = 2000000000ll; g_media.positionTicks = 90000000ll; g_mediaPositionTimestamp = std::chrono::steady_clock::now(); g_media.title = L"Song"; g_media.artist = L"Artist"; }
    auto bar = Taskbar::BuildLyricsContainer(); bar.Height(48); page.Children().Append(bar);
    auto mini = BuildMiniLyricsPanel(300.0); mini.Width(360); page.Children().Append(mini);
    Pump(1500); { auto v = CurrentLyrics(); fprintf(g_out, "line %d sung %.2f of %zu\n", v.index, v.sung, v.now.size()); Is(v.index, 1, "second line"); Is(v.sung > 0, true, "under way"); }
    Shot(page, L"kar1.bmp"); Pump(4000, true);
    { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.positionTicks = 130000000ll; g_mediaPositionTimestamp = std::chrono::steady_clock::now(); }
    Pump(900); Shot(page, L"kar2.bmp"); Pump(4000, true);
    {   // Click the lyrics: all of them in a popup, the line being sung bright; a second click closes it
        auto host = bar; Taskbar::ShowLyricsFlyout(host); Pump(1200);
        auto pops = [&] { return VisualTreeHelper::GetOpenPopupsForXamlRoot(page.XamlRoot()); };
        Is(pops().Size(), 1u, "the lyrics popup opens"); FrameworkElement lines{ nullptr };
        for (auto const& pop : pops()) if (auto c = pop.Child().try_as<FrameworkElement>()) lines = FindChildByName(c, L"FluentMediaMiniPlayerLyrics");
        Is((bool)lines, true, "with the lyrics in it");
        if (lines) {
            Is(lines.ActualWidth() == 340 && lines.ActualHeight() == 340, true, "its size"); std::vector<double> lit;
            std::function<void(DependencyObject const&)> walk = [&](DependencyObject const& o) { if (auto t = o.try_as<TextBlock>()) lit.push_back(t.Opacity()); for (int i = 0; i < VisualTreeHelper::GetChildrenCount(o); i++) walk(VisualTreeHelper::GetChild(o, i)); }; walk(lines);
            Is(lit.size() >= 3 && std::count_if(lit.begin(), lit.end(), [](double v) { return v > 0.9; }) == 1, true, "one line lit");
            auto card = lines; while (auto up = VisualTreeHelper::GetParent(card).try_as<FrameworkElement>()) { card = up; if (up.try_as<Border>() && up.as<Border>().Margin().Left == 13) break; }
            Shot(card, L"lyrics_popup.bmp"); Pump(3000, true);
        }
        Taskbar::ShowLyricsFlyout(host); Pump(700); Is(pops().Size(), 0u, "a second click closes it");
        Taskbar::ShowLyricsFlyout(host); Pump(600); Taskbar::ShowLyricsFlyout(mini); Pump(900); Is(pops().Size(), 1u, "another part's takes its place"); Taskbar::ClosePartFlyoutOnThread(); Pump(300); Is(pops().Size(), 0u, "closed at unload");
    }
    { TextBlock b; b.Text(L"I said ooh I'm blinded by the lights"); b.FontSize(18); page.Children().Append(b); KaraokeLine k; k.Colors(MiniTitleBrush()); LARGE_INTEGER hz, q0, q1; QueryPerformanceFrequency(&hz); QueryPerformanceCounter(&q0); int n = 0; for (double at = 0; at < 36; at += 0.25, n++) { k.Paint(b, at); b.UpdateLayout(); } QueryPerformanceCounter(&q1); fprintf(g_out, "a step costs %.3f ms\n", 1000.0 * (q1.QuadPart - q0.QuadPart) / hz.QuadPart / n); k.Paint(b, 20.5); Is(b.TextHighlighters().Size(), 2u, "two parts"); k.Paint(b, -1); Is(b.TextHighlighters().Size(), 0u, "none after"); }
    fprintf(g_out, "%d checks, %d failed\n", checks, bad); fflush(g_out);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
