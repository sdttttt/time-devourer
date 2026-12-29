#pragma once
#include <windows.h>

namespace SettingWindow {
    // 设置窗口类
    constexpr auto SETTING_CLASS_NAME = L"SettingWindowClass";

    // 标题栏名
    constexpr auto SETTING_WINDOW_TITLE = L"Setting";

    // 窗口尺寸
    constexpr auto SETTING_WINDOW_WIDTH = 500;
    constexpr auto SETTING_WINDOW_HEIGHT = 500;
}

int CreateSettingClassAndWindow(_In_ HINSTANCE hInstance, _In_ int nCmdShow);
