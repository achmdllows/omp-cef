#pragma once

#include "include/cef_app.h"

class DefaultCefApp : public CefApp {
public:
    DefaultCefApp() = default;

    void OnBeforeCommandLineProcessing(const CefString& process_type, CefRefPtr<CefCommandLine> command_line) override 
    {
        command_line->AppendSwitchWithValue("force-device-scale-factor", "1.0");
        command_line->AppendSwitchWithValue("high-dpi-support", "1");
        command_line->AppendSwitchWithValue("autoplay-policy", "no-user-gesture-required");
        command_line->AppendSwitchWithValue("allow-browser-signin", "false");
        command_line->AppendSwitch("enable-begin-frame-scheduling");

        // Anti-throttle: browser OSR nggak punya window asli, jangan dianggap background/occluded
        command_line->AppendSwitchWithValue("disable-features", "CalculateNativeWinOcclusion");
        command_line->AppendSwitch("disable-renderer-backgrounding");
        command_line->AppendSwitch("disable-background-timer-throttling");
        command_line->AppendSwitch("disable-backgrounding-occluded-windows");

        // Rasterisasi GPU (kalau GPU/driver lu mendukung)
        command_line->AppendSwitch("enable-gpu-rasterization");
        command_line->AppendSwitch("ignore-gpu-blocklist");
    }

private:
    IMPLEMENT_REFCOUNTING(DefaultCefApp);
};