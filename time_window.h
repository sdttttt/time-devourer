#pragma once

#include <windows.h>

namespace TimeWindow {
    // 时间显示窗口类
    constexpr auto TIMER_CLASS_NAME = L"TimeWindowClass";
    // 标题栏名
    constexpr auto TIMER_WINDOW_TITLE = L"Timer";

    // 窗口尺寸
    constexpr auto TIMER_WINDOW_WIDTH = 320;
    constexpr auto TIMER_WINDOW_HEIGHT = 100;
    // 窗口坐标
    constexpr auto TIMER_WINDOW_X = 10;
    constexpr auto TIMER_WINDOW_Y = 10;

    // 窗口椭圆坐标
    constexpr auto TIMER_WINDOW_ROUND_X = 0;
    constexpr auto TIMER_WINDOW_ROUND_Y = 0;
    // 窗口椭圆的宽度和高度
    constexpr auto TIMER_WINDOW_ROUND_W = 10;
    constexpr auto TIMER_WINDOW_ROUND_H = 10;

    // 窗口的元素间距
    constexpr auto TIMER_WINDOW_MARGIN = 10;

    // 时间显示容器的圆角宽度和高度
    constexpr auto TIMER_DISPLAY_ROUND_W = 10;
    constexpr auto TIMER_DISPLAY_ROUND_H = 10;

    // 时间的更新定时器
    constexpr auto DATE_TIMER_ID = 0x0001;

    // 窗口显示时间半径: 秒
    constexpr auto WINDOWS_SHOW_TIME_RADIUS_SEC = 30;
}

int CreateTimeClassAndWindow(_In_ HINSTANCE hInstance, _In_ int nCmdShow);
