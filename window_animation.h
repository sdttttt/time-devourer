#pragma once
#include <windows.h>

namespace WindowAnimation {
    // 动画的更新定时器
    constexpr auto ANIMATION_TIMER_ID = 0x0002;

    // 动画的淡入淡速度
    constexpr auto FADE_DURATION = 5;

    struct WindowDisplay
    {
        BOOL is_show = FALSE; // 窗口是否显示
        UINT alpha = 0; // 透明度
        BOOL fading = FALSE; // 窗口动画标识, 为TRUE时窗口正在进行(消失|进入)动画
    };

    void fadeIn(const HWND hwnd, WindowDisplay& wd);

    void fadeOut(const HWND hwnd, WindowDisplay& wd);

    void updateFadeAnimation(const HWND hwnd, WindowDisplay& wd);
}
