// Tests the cover flip, the wavy seek bar, the right-click menu, the forecast.
#define Wh_SetStringValue(...) TRUE   // no Windhawk here to store anything
#define Wh_SetIntValue(...) TRUE
#include "common.h"
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("looks.txt", "w");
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
    for (auto k : { L"miniPlayerSeekBarWave", L"coverFlip" }) Set(k, L"1");
    Set(L"animationSpeed", L"25");   // slow, to catch the turn halfway
    LoadSettings(); g_mediaButtons = { {MediaButtonType::Previous, MediaCommand::Previous}, {MediaButtonType::PlayPause, MediaCommand::PlayPause}, {MediaButtonType::Next, MediaCommand::Next} };
    auto cover = [](BYTE r, BYTE gr, BYTE b) { const int n = 64; std::vector<BYTE> v(54 + n * n * 4); BITMAPFILEHEADER fh{ 0x4D42, (DWORD)v.size(), 0, 0, 54 }; BITMAPINFOHEADER bi{ sizeof(bi), n, -n, 1, 32, BI_RGB }; memcpy(v.data(), &fh, 14); memcpy(v.data() + 14, &bi, 40); for (int i = 0; i < n * n; i++) { v[54 + i * 4] = b; v[55 + i * 4] = gr; v[56 + i * 4] = r; v[57 + i * 4] = 255; if (i % n < 12) v[54 + i * 4] = v[55 + i * 4] = v[56 + i * 4] = 255; } return v; };
    auto song = [&](const wchar_t* title, std::vector<BYTE> art, uint64_t hash) { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.hasMedia = true; g_media.isPlaying = true; g_media.canSeek = true; g_media.title = title; g_media.artist = L"Artist"; g_media.thumbnailBytes = art; g_media.thumbnailHash = hash; g_media.durationTicks = 2000000000ll; g_media.positionTicks = 1100000000ll; g_mediaPositionTimestamp = std::chrono::steady_clock::now(); };
    song(L"Red song", cover(220, 40, 40), 1);
    Grid row; row.Height(48); row.HorizontalAlignment(HorizontalAlignment::Left); Grid player = BuildPlayerGrid(); g_playerGrid = player; row.Children().Append(player); page.Children().Append(row);
    Pump(150); RefreshPlayerContents(); Pump(1500);
    auto box = ArtBoxOf(FindMediaChild(ART_IMAGE_NAME).as<Controls::Image>()); Is((bool)box, true, "art box"); Is((bool)box.Projection(), false, "first cover: no turn");
    fprintf(g_out, "first cover %.2f, size %.0f\n", FindMediaChild(ART_IMAGE_NAME).Opacity(), FindMediaChild(ART_IMAGE_NAME).ActualWidth());
    song(L"Blue song", cover(40, 80, 230), 2); RefreshPlayerContents(); { auto im = FindMediaChild(ART_IMAGE_NAME).as<Controls::Image>(); auto bm = im.Source().as<BitmapImage>(); bm.ImageOpened([](auto&&, auto&&) { fprintf(g_out, "opened\n"); }); bm.ImageFailed([](auto&&, auto const& e) { fprintf(g_out, "failed %ls\n", e.ErrorMessage().c_str()); }); fprintf(g_out, "state %d\n", (int)g_mainArtFade.GetCurrentState()); }
    for (int i = 1; i <= 3; i++) { Pump(i == 1 ? 450 : 500); auto pr = box.Projection().try_as<PlaneProjection>(); fprintf(g_out, "turn %d: %.0f degrees, new cover %.2f\n", i, pr ? pr.RotationY() : 999, FindMediaChild(ART_IMAGE_NAME).Opacity()); wchar_t f[32]; swprintf_s(f, L"vis_flip%d.bmp", i); Shot(row, f); Pump(3000, true); }
    Pump(1500); Is((bool)box.Projection(), false, "flat at the end"); Is(FindMediaChild(ART_IMAGE_NAME).Opacity(), 1.0, "new cover shown"); Shot(row, L"vis_flip4.bmp"); Pump(3000, true);
    // the mini player with the wave
    g_miniPlayerFlyoutOpen = true; page.Children().Clear(); Grid mini = BuildMiniPlayerFlyoutContent(); mini.Opacity(1); mini.Width(360); mini.HorizontalAlignment(HorizontalAlignment::Left); page.Children().Append(mini); Pump(120);
    {   // right after opening, before the played part grows
        auto early = FindChildByName(mini, L"FluentMediaMiniPlayerSeekWave").as<Canvas>(); auto fill = FindChildByName(mini, L"HorizontalDecreaseRect");
        const float x = fill.TransformToVisual(early).TransformPoint({ 0, 0 }).X; const float drawn = early.Clip() ? early.Clip().Rect().X : -1;
        fprintf(g_out, "opening: fill at %.1f, wave at %.1f\n", x, drawn); Is(std::fabs(drawn - x) < 1, true, "in place as it opens");
    }
    Pump(1380); RefreshMiniPlayerSeekPosition(); Pump(700);
    auto wave = FindChildByName(mini, L"FluentMediaMiniPlayerSeekWave"); Is((bool)wave, true, "wave there");
    {   // The round handle: hidden until the pointer comes, where the played part ends
        auto knob = FindChildByName(mini, L"FluentMedia_SeekKnob"); auto fill = FindChildByName(mini, L"HorizontalDecreaseRect"); Is((bool)knob, true, "handle there");
        if (knob) { const auto at = knob.TransformToVisual(fill).TransformPoint({ 0, 0 }); fprintf(g_out, "handle at %.1f, %.1f of %.1f x %.1f\n", at.X, at.Y, fill.ActualWidth(), fill.ActualHeight());
            Is(knob.Opacity(), 0.0, "handle hidden"); Is(fill.ActualWidth() > 20 && std::fabs(at.X + knob.ActualWidth() / 2 - fill.ActualWidth()) < 1.5, true, "handle at the end of the played part"); Is(std::fabs(at.Y + knob.ActualHeight() / 2 - fill.ActualHeight() / 2) < 1.1, true, "handle on the line");
            knob.Opacity(1); Shot(page, L"vis_handle.bmp"); Pump(3000, true); knob.Opacity(0); }
    }
    if (wave) { auto line = wave.as<Canvas>().Children().GetAt(0).as<winrt::Windows::UI::Xaml::Shapes::Path>(); auto fill = FindChildByName(mini, L"HorizontalDecreaseRect"); Is(fill.Opacity(), 0.0, "own fill hidden"); auto clip = wave.Clip().Rect(); fprintf(g_out, "fill %.1f x %.1f, wave clip x %.1f w %.1f, stroke %.1f\n", fill.ActualWidth(), fill.ActualHeight(), clip.X, clip.Width, line.StrokeThickness()); Is(std::fabs(clip.Width - fill.ActualWidth()) < 1, true, "as long as the fill");
      const double x0 = line.RenderTransform().as<TranslateTransform>().X(); Pump(300); Is(line.RenderTransform().as<TranslateTransform>().X() != x0, true, "it runs"); auto swell = line.Data().as<PathGeometry>().Transform().as<ScaleTransform>(); Is(swell.ScaleY(), 1.0, "swollen");
      Shot(page, L"vis_wave.bmp"); Pump(3000, true); { std::lock_guard<std::mutex> lk(g_mediaMtx); g_media.isPlaying = false; } Pump(1800); Is(swell.ScaleY(), 0.0, "flat while paused"); { auto at = line.RenderTransform().as<TranslateTransform>(); const double x = at.X(); Pump(300); Is(at.X(), x, "stands still while paused"); } Shot(page, L"vis_pause.bmp"); Pump(3000, true); }
    { SetSleepTimer(30); page.Children().Clear(); Border at; at.Width(200); at.Height(40); at.Margin({ 0, 480, 0, 0 }); page.Children().Append(at); page.Height(600); Pump(200); g_miniPlayerFlyoutOpen = false; ShowMediaContextMenu(at); Pump(900);
      auto pops = VisualTreeHelper::GetOpenPopupsForXamlRoot(page.XamlRoot()); fprintf(g_out, "%u popups\n", pops.Size()); for (auto const& pop : pops) { auto pres = pop.Child().try_as<FrameworkElement>(); if (!pres) continue; std::function<void(DependencyObject const&)> walk = [&](DependencyObject const& o) { if (auto tb = o.try_as<TextBlock>()) if (tb.Text().size() > 1) fprintf(g_out, "  item: %s\n", ToUtf8(std::wstring(tb.Text())).c_str()); for (int i = 0; i < VisualTreeHelper::GetChildrenCount(o); i++) walk(VisualTreeHelper::GetChild(o, i)); }; walk(pres); Shot(pres, L"vis_menu.bmp"); Pump(3000, true); } SetSleepTimer(0); }
    { WeatherForecast f; f.place = L"Oslo"; GetLocalTime(&f.fetchedLocal); f.temp = 3; f.feels = 0; f.humidity = 71; f.wind = 12; f.uv = 1; f.code = 3; f.sunrise = L"2026-12-24T09:18"; f.sunset = L"2026-12-24T15:14"; f.aqi = 32; f.pm25 = 5; f.pm10 = 9; f.ozone = 40; f.no2 = 11;
      for (int i = 0; i < 8; i++) f.hours.push_back({ "2026-12-24T1" + std::to_string(i) + ":00", 3.0 - i / 2.0, 3, 10 * i, true }); for (int i = 0; i < 7; i++) f.days.push_back({ "2026-12-" + std::to_string(24 + i), 4.0 + i, -2.0, 61, 40 });
      page.Children().Clear(); page.Height(NAN); auto pan = BuildWeatherForecastPanel(f, L"", false); pan.Width(330); pan.HorizontalAlignment(HorizontalAlignment::Left); page.Children().Append(pan); Pump(600);
      std::vector<std::wstring> seen; std::function<void(DependencyObject const&)> walk = [&](DependencyObject const& o) { if (auto tb = o.try_as<TextBlock>()) seen.push_back(std::wstring(tb.Text())); for (int i = 0; i < VisualTreeHelper::GetChildrenCount(o); i++) walk(VisualTreeHelper::GetChild(o, i)); }; walk(pan);
      auto after = [&](const wchar_t* k) { auto it = std::find(seen.begin(), seen.end(), k); return it == seen.end() || it + 1 == seen.end() ? std::wstring() : *(it + 1); };
      Is(after(L"Daylight"), std::wstring(L"5:56"), "daylight"); Is(after(L"Rain today"), std::wstring(L"40%"), "rain today"); Is(after(L"Moon").empty(), false, "moon"); Shot(page, L"vis_weather.bmp"); Pump(3000, true); }
    {   // Lyrics that stay open in the mini player: the setting, and its button as the same switch
        const std::wstring key = WholeSettingKey(L"miniPlayerLyrics"); Set(L"lyricsEnabled", L"0"); Set(L"lyricsOnline", L"1");
        { std::lock_guard<std::mutex> lk(g_lyricsMtx); g_lyrics = LyricsState{}; g_lyrics.status = LyricsStatus::Synced; g_lyrics.lines = { { 0, L"The first line" }, { 9000, L"The second line" }, { 60000, L"The last line" } }; }
        auto built = [&](const wchar_t* layout, const wchar_t* on) { Set(L"miniPlayerLayout", layout); Set(L"miniPlayerLyrics", on); LoadSettings(); page.Children().Clear(); Grid m = BuildMiniPlayerFlyoutContent(); m.Opacity(1); m.HorizontalAlignment(HorizontalAlignment::Left); page.Children().Append(m); Pump(400); return m; };
        auto has = [](Grid const& m, const wchar_t* name) { return (bool)FindChildByName(m, name); };
        auto off = built(L"full", L"0"); const double narrow = off.ActualWidth(); Is(has(off, L"FluentMediaMiniPlayerLyrics"), false, "off: no lyrics"); Is(LyricsWanted(), false, "off: nothing looked up");
        auto full = built(L"full", L"1"); Is(has(full, L"FluentMediaMiniPlayerLyrics") && has(full, L"FluentMediaMiniPlayerLyricsSideRow"), true, "on: beside the player"); Is(full.ActualWidth(), narrow + 380, "with their own room"); Is(LyricsWanted(), true, "on: looked up"); page.Width(850); Pump(900); Shot(page, L"mini_lyrics.bmp"); Pump(3000, true); page.Width(700);
        auto wide = built(L"compact", L"1"); Is(has(wide, L"FluentMediaMiniPlayerLyrics") && !has(wide, L"FluentMediaMiniPlayerLyricsSideRow"), true, "on: under a wide one");
        auto press = [&] { page.Children().Clear(); auto tray = BuildMiniPlayerIconTray(false, true); page.Children().Append(tray); Pump(100); winrt::Windows::UI::Xaml::Automation::Peers::ButtonAutomationPeer(FindChildByName(tray, L"FluentMediaMiniPlayerLyricsButton").as<Button>()).Invoke(); Pump(150); };
        press(); Is(g_settings.miniPlayerLyrics, false, "the button turns it off"); LoadSettings(); Is(g_settings.miniPlayerLyrics || GetSettingOverride(key, L"?") != L"0", false, "for good");
        press(); LoadSettings(); Is(g_settings.miniPlayerLyrics && GetSettingOverride(key, L"?") == L"1", true, "and on again"); Is(g_savedOverrides[key] == L"1", true, "saved like any setting");
    }
    fprintf(g_out, "%d checks, %d failed\n", checks, bad);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
