// Tests what reads or places things on Windows' taskbar, on a stand-in for it.
#include "common.h"

static bool g_destroyed;
static HRESULT STDMETHODCALLTYPE Destroy(void*, REFIID, void**) { g_destroyed = true; return E_FAIL; }
static void* const NOT_COM_TABLE[3] = { (void*)&Destroy, (void*)&Destroy, (void*)&Destroy };   // like shared_ptr's own block

static void Check(const char* what, bool ok, double got = 0) { fprintf(g_out, "%s %s (%.1f)\n", ok ? "ok" : "FAILED", what, got); fflush(g_out); }

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    g_out = fopen("taskbar.txt", "w");
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    try {
        WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = inst; wc.lpszClassName = L"lookt"; RegisterClassW(&wc);
        HWND wnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"lookt", L"", WS_POPUP | WS_VISIBLE, 40, 40, 1040, 200, nullptr, nullptr, inst, nullptr);
        auto mgr = winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
        winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource src;
        auto native = src.as<IDesktopWindowXamlSourceNative>(); native->AttachToWindow(wnd);
        HWND island = nullptr; native->get_WindowHandle(&island); SetWindowPos(island, nullptr, 0, 0, 1040, 200, SWP_SHOWWINDOW);
        for (auto& d : DEFS) SetSettingOverrideRaw(d.k, d.v);
        LoadSettings();

        // The taskbar's element without TaskbarHost::FrameHeight (GitHub #148)
        Button element;
        void* const* notCom = NOT_COM_TABLE;
        void* host[24] = { (void*)0x1234, (void*)&notCom, nullptr, (void*)7 };
        TaskbarHost_FrameHeight_Original = nullptr;
        Check("nothing there yet: not found", TaskbarElementOffset(host) == 0);
        host[6] = winrt::get_abi(element);
        const size_t at = TaskbarElementOffset(host);
        Check("the element is found", at == 6 * sizeof(void*), (double)at);
        Check("what isn't a COM object was left alone", !g_destroyed);

        // Edges follow the visible background (GitHub #134)
        Grid root; root.Width(1000); root.Height(48);
        Grid backdrop; backdrop.Name(L"BackgroundControl");
        Border shape; shape.Background(SolidColorBrush(winrt::Windows::UI::Color{ 255, 40, 40, 60 }));
        backdrop.Children().Append(shape); root.Children().Append(backdrop);
        src.Content(root); Pump(300);
        auto place = [&](PlayerPosition p, HorizontalAlignment how) {
            Border part; part.Width(100); part.HorizontalAlignment(how); part.Margin(EdgeMargin(p, root, nullptr, false));
            root.Children().Append(part); root.UpdateLayout();
            const double x = part.TransformToVisual(root).TransformPoint({ 0, 0 }).X;
            root.Children().RemoveAtEnd();
            return x;
        };
        const double l = g_settings.playerMarginLeft, r = g_settings.playerMarginRight;
        double x = place(PlayerPosition::TaskbarLeftEdge, HorizontalAlignment::Left); Check("full taskbar, left edge", std::abs(x - l) < 1, x);
        x = place(PlayerPosition::TaskbarRightEdge, HorizontalAlignment::Right); Check("full taskbar, right edge", std::abs(x - (900 - r)) < 1, x);
        shape.Margin({ 250, 0, 150, 0 }); root.UpdateLayout();
        x = place(PlayerPosition::TaskbarLeftEdge, HorizontalAlignment::Left); Check("dock, left edge", std::abs(x - 250 - l) < 1, x);
        x = place(PlayerPosition::TaskbarRightEdge, HorizontalAlignment::Right); Check("dock, right edge", std::abs(x - (750 - r)) < 1, x);
        x = place(PlayerPosition::TaskbarCenterEdge, HorizontalAlignment::Center); Check("dock, middle of the dock", std::abs(x - (500 + (l - r) / 2)) < 1, x);
        // A theme switched on after the player went in
        shape.Margin({}); root.UpdateLayout();
        Grid player; player.Width(100); player.HorizontalAlignment(HorizontalAlignment::Left); player.Margin(EdgeMargin(PlayerPosition::TaskbarLeftEdge, root, nullptr, false));
        root.Children().Append(player); g_playerGrid = player; g_injectionParent = root; g_playerInjectedOnWnd = wnd; g_playerInjectedPosition = (int)PlayerPosition::TaskbarLeftEdge;
        shape.Margin({ 200, 0, 200, 0 }); root.UpdateLayout(); KeepEdgeMargins(wnd);
        Check("the theme came later", std::abs(player.Margin().Left - 200 - l) < 1, player.Margin().Left);
        shape.Visibility(Visibility::Collapsed); root.UpdateLayout(); KeepEdgeMargins(wnd);
        Check("no background to follow: the whole taskbar", std::abs(player.Margin().Left - l) < 1, player.Margin().Left);
        g_playerGrid = nullptr; g_injectionParent = nullptr;

        // The visualizer at a low volume (GitHub #135)
        const float hop = 512.f / 48000.f;
        auto after = [&](QuietBoost& b, float peak, float seconds) { float g = 1; for (float t = 0; t < seconds; t += hop) g = b.Gain(peak, hop); return g; };
        QuietBoost b;
        Check("loud music stays as it is", after(b, 0.9f, 2) == 1.f);
        float g = after(b, 0.09f, 20); Check("a tenth of the volume is brought up", std::abs(0.09f * g - 0.35f) < 0.01f, g);
        g = b.Gain(0.9f, hop); Check("loud again: back at once", g == 1.f, g);
        g = after(b, 0.f, 60); Check("silence has a limit", g <= QuietBoost::MAX_GAIN, g);
    } catch (winrt::hresult_error const& e) { fprintf(g_out, "threw %ls\n", e.message().c_str()); }
    fclose(g_out); TerminateProcess(GetCurrentProcess(), 0);
}
