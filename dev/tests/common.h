// What the tests share: the whole mod as one file (run.py writes out/mod.cpp),
// a picture of an element, and a message loop.
#pragma once
#ifndef TEST_HAS_SESSION
#define TEST_HAS_SESSION true   // as if an app were playing
#endif
#include "mod.cpp"
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Automation.Provider.h>
static FILE* g_out;
static std::wstring g_file; static bool g_done;
static void Shot(FrameworkElement const& el, const wchar_t* name) {
    g_file = name; g_done = false;
    winrt::Windows::UI::Xaml::Media::Imaging::RenderTargetBitmap rtb;
    rtb.RenderAsync(el).Completed([rtb](auto&&, auto&&) {
        rtb.GetPixelsAsync().Completed([rtb](auto const& op, auto&&) {
            auto buf = op.GetResults(); const int w = rtb.PixelWidth(), h = rtb.PixelHeight();
            BITMAPINFOHEADER bi{ sizeof(bi), w, -h, 1, 32, BI_RGB };
            BITMAPFILEHEADER fh{ 0x4D42, (DWORD)(sizeof(fh) + sizeof(bi) + w * h * 4), 0, 0, sizeof(fh) + sizeof(bi) };
            FILE* f = _wfopen(g_file.c_str(), L"wb"); fwrite(&fh, sizeof(fh), 1, f); fwrite(&bi, sizeof(bi), 1, f); fwrite(buf.data(), (size_t)w * h * 4, 1, f); fclose(f);
            fprintf(g_out, "%ls %dx%d\n", g_file.c_str(), w, h); fflush(g_out); g_done = true;
        });
    });
}
static void Pump(int ms, bool untilDone = false) {
    const ULONGLONG end = GetTickCount64() + ms; MSG m;
    while (GetTickCount64() < end && !(untilDone && g_done)) { while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); } Sleep(5); }
}
struct SettingValue { const wchar_t* k; const wchar_t* v; };
[[maybe_unused]] static const SettingValue DEFS[] = {
#include "defaults.inc"
};
