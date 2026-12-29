#include "window_animation.h"

namespace WindowAnimation {
    void fadeIn(const HWND hwnd, WindowDisplay& wd)
    {
        wd.is_show = TRUE;
        wd.fading = TRUE;
        SetTimer(hwnd, ANIMATION_TIMER_ID, 10, nullptr); // 启动新定时器
    }

    void fadeOut(const HWND hwnd, WindowDisplay& wd)
    {
        wd.is_show = FALSE;
        wd.fading = TRUE;
        SetTimer(hwnd, ANIMATION_TIMER_ID, 10, nullptr); // 启动新定时器
    }

    void updateFadeAnimation(const HWND hwnd, WindowDisplay& wd)
    {
        // 提醒窗口开始动画
        if (wd.fading && wd.is_show)
        {
            wd.alpha += FADE_DURATION;
            if (wd.alpha >= 255)
            {
                wd.alpha = 255;
                wd.fading = FALSE;
                // 动画结束关闭动画定时器
                KillTimer(hwnd, ANIMATION_TIMER_ID);
            }
        }

        // 提醒窗口结束动画
        if (wd.fading && FALSE == wd.is_show)
        {
            wd.alpha -= FADE_DURATION;
            if (wd.alpha <= 0)
            {
                wd.alpha = 0;
                wd.fading = FALSE;
                KillTimer(hwnd, ANIMATION_TIMER_ID);
            }
        }

        SetLayeredWindowAttributes(hwnd, 0, wd.alpha, LWA_ALPHA);
    }
}
