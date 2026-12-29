
#include "time_window.h"

#include <memory>

#include "date.h"
#include "setting_window.h"
#include "test_window.h"
#include "gdi_obj.h"
#include "digital_font.h"
#include "tray.h"
#include "window_animation.h"
#include "step_countdown.h"
#include "resource.h"
#include "common.h"

namespace {
    struct WindowPos
    {
        BOOL is_dragging = FALSE; // 窗口移动状态
        POINT drag_start = {0, 0}; // 鼠标拖动位置起点
    };

    struct TimeWindowData
    {
        WindowPos pos;
        WindowAnimation::WindowDisplay display;
        StepCountDown step_down;
    };

    static TimeWindowData* getWindowData(const HWND hWnd)
    {
        return reinterpret_cast<TimeWindowData*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
    }

    static void Exit(const HWND hwnd)
    {
        KillTimer(hwnd, TimeWindow::DATE_TIMER_ID);
        KillTimer(hwnd, WindowAnimation::ANIMATION_TIMER_ID);
        Tray::RemoveIcon();
        PostQuitMessage(0);
    }

    static void onCreate(const HWND hWnd)
    {
        // 窗口位置状态
        WindowPos g_window_pos;
        // 窗口显示状态
        WindowAnimation::WindowDisplay g_window_display;
        // 计步器
        StepCountDown g_step_down(Date::NextHourDistance());
        TimeWindowData g_time_window = {
            g_window_pos,
            g_window_display,
            g_step_down
        };

        auto data = std::make_unique<TimeWindowData>(g_time_window);
        SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(data.release()));

        Tray::AddIcon(hWnd);
    }

    static void onTrayIcon(const HWND hWnd, const LPARAM lParam)
    {
        auto data = getWindowData(hWnd);
        if (data == nullptr)
        {
            return;
        }
        auto& display = data->display;

        if (lParam == WM_RBUTTONUP)
        {
            Tray::ShowMenu(hWnd);
        }

        if (lParam == WM_LBUTTONUP)
        {
            display.alpha = 255;
            WindowAnimation::fadeOut(hWnd, display);
        }
    }

    static void onTimer(const HWND hWnd, const WPARAM wParam)
    {
        auto data = getWindowData(hWnd);
        if (data == nullptr)
        {
            return;
        }
        auto& display = data->display;
        auto& step_down = data->step_down;

        if (wParam == TimeWindow::DATE_TIMER_ID)
        {
            step_down.step();

            // 如果距离已经在提醒半径内且提醒未激活：则可以开始提醒
            if (step_down.distance() <= TimeWindow::WINDOWS_SHOW_TIME_RADIUS_SEC && FALSE == display.is_show)
            {
                WindowAnimation::fadeIn(hWnd, display);
            }

            // 如果提醒激活，且距离已经超出提醒半径：则停止提醒，重置距离计算
            if (step_down.distance() > TimeWindow::WINDOWS_SHOW_TIME_RADIUS_SEC && display.is_show)
            {
                WindowAnimation::fadeOut(hWnd, display);
                // 重新计算下一次时间
                step_down.reset(Date::NextHourDistance());
            }

            InvalidateRect(hWnd, nullptr, TRUE);
        }

        if (wParam == WindowAnimation::ANIMATION_TIMER_ID)
        {
            WindowAnimation::updateFadeAnimation(hWnd, display);
        }
    }

    // 鼠标按下
    static void onLButtonDown(const HWND hWnd, const LPARAM lParam)
    {
        auto data = getWindowData(hWnd);
        if (data == nullptr)
        {
            return;
        }
        auto& pos = data->pos;

        // 鼠标位置
        POINT pt = {LOWORD(lParam), HIWORD(lParam)};

        RECT rect;
        // 获得窗口矩形
        GetClientRect(hWnd, &rect);
        RECT area_rect = rect;

        // 检查鼠标位置是否在窗口矩形内
        if (PtInRect(&area_rect, pt))
        {
            pos.drag_start = pt;
            pos.is_dragging = TRUE;

            // 设置鼠标捕获以及修改鼠标样式
            SetCapture(hWnd);
            SetCursor(LoadCursor(NULL, IDC_SIZEALL));
        }
    }

    static void onLButtonUp(const HWND hWnd)
    {
        auto data = getWindowData(hWnd);
        if (data == nullptr)
        {
            return;
        }
        auto& pos = data->pos;

        if (pos.is_dragging)
        {
            pos.is_dragging = FALSE;
            ReleaseCapture();
        }
    }

    static void onMouseMove(const HWND hWnd)
    {
        auto data = getWindowData(hWnd);
        if (data == nullptr)
        {
            return;
        }
        auto& pos = data->pos;

        if (pos.is_dragging)
        {
            POINT pt;
            GetCursorPos(&pt);

            RECT rect;
            GetWindowRect(hWnd, &rect);

            int new_x = rect.left + (pt.x - (rect.left + pos.drag_start.x));
            int new_y = rect.top + (pt.y - (rect.top + pos.drag_start.y));

            // 移动窗口
            SetWindowPos(hWnd, NULL, new_x, new_y, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }

    static void onCommand(const HWND hWnd, const WPARAM wParam)
    {
        switch (LOWORD(wParam))
        {
        case Tray::TRAY_MENU_SETTING:
            {
                auto h_instance = reinterpret_cast<HINSTANCE>(GetWindowLongPtr(hWnd, GWLP_HINSTANCE));
                CreateSettingClassAndWindow(h_instance, SW_SHOWNORMAL);
                break;
            }

        case Tray::TRAY_MENU_TEST:
            {
                auto h_instance = reinterpret_cast<HINSTANCE>(GetWindowLongPtr(hWnd, GWLP_HINSTANCE));
                CreateTestClassAndWindow(h_instance, SW_SHOWNORMAL);
                break;
            }

        case Tray::TRAY_MENU_STARTUP:
            {
                break;
            }

        case Tray::TRAY_MENU_EXIT:
            {
                Exit(hWnd);
                break;
            }
        }
    }

    static void onPaint(const HWND hWnd)
    {
        PAINTSTRUCT ps;
        const HDC hdc = BeginPaint(hWnd, &ps);
        auto time_str = Date::CurrTimeWStr();

        RECT client_rect;
        GetClientRect(hWnd, &client_rect);

        // 绘制背景不填充
        const int old_bk_mode = SetBkMode(hdc, TRANSPARENT);

        RECT time_rect;
        time_rect.left = client_rect.left + TimeWindow::TIMER_WINDOW_MARGIN;
        time_rect.top = client_rect.top + TimeWindow::TIMER_WINDOW_MARGIN;
        time_rect.right = time_rect.left + (client_rect.right - client_rect.left) - TimeWindow::TIMER_WINDOW_MARGIN * 2;
        time_rect.bottom = time_rect.top + (client_rect.bottom - client_rect.top) - TimeWindow::TIMER_WINDOW_MARGIN * 2;

        IGDI::AutoGDI<HBRUSH> brush(CreateSolidBrush(RGB(220, 220, 220)));
        IGDI::AutoGDI<HPEN> pen(CreatePen(PS_SOLID, 0, RGB(220, 220, 220)));

        const HBRUSH old_brush = (HBRUSH)SelectObject(hdc, brush);
        const HPEN old_pen = (HPEN)SelectObject(hdc, pen);

        RoundRect(
            hdc, time_rect.left, time_rect.top, time_rect.right, time_rect.bottom,
            TimeWindow::TIMER_DISPLAY_ROUND_W, TimeWindow::TIMER_DISPLAY_ROUND_H);

        //// 设置回旧
        SelectObject(hdc, old_brush);
        SelectObject(hdc, old_pen);
        SetBkMode(hdc, old_bk_mode);

        // 渲染时间
        DigitalFont::DrawClock(hdc, time_str);


        EndPaint(hWnd, &ps);
    }

    static void onClose(const HWND hWnd)
    {
        DestroyWindow(hWnd);
    }

    static void onDestroy(const HWND hWnd)
    {
        Exit(hWnd);
    }

    static void onNcDestroy(const HWND hWnd)
    {
        auto data = getWindowData(hWnd);
        delete data;
        SetWindowLongPtr(hWnd, GWLP_USERDATA, 0);
    }

    static LRESULT CALLBACK timeWndProc(
        _In_ HWND hWnd,
        _In_ UINT message,
        _In_ WPARAM wParam,
        _In_ LPARAM lParam
    )
    {
        switch (message)
        {
        case WM_CREATE:
            onCreate(hWnd);
            break;
        case Tray::WM_ICON:
            onTrayIcon(hWnd, lParam);
            break;
        case WM_TIMER:
            onTimer(hWnd, wParam);
            break;
        case WM_LBUTTONDOWN:
            onLButtonDown(hWnd, lParam);
            break;
        case WM_LBUTTONUP:
            onLButtonUp(hWnd);
            break;
        case WM_MOUSEMOVE:
            onMouseMove(hWnd);
            break;
        case WM_COMMAND:
            onCommand(hWnd, wParam);
            break;
        case WM_PAINT:
            onPaint(hWnd);
            break;
        case WM_CLOSE:
            onClose(hWnd);
            break;
        case WM_DESTROY:
            onDestroy(hWnd);
            break;
        case WM_NCDESTROY:
            onNcDestroy(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }

        return 0;
    }

    static void registerTimeClass(_In_ HINSTANCE hInstance)
    {
        WNDCLASSEX time_wcex;

        time_wcex.cbSize = sizeof(WNDCLASSEX);
        time_wcex.style = CS_HREDRAW | CS_VREDRAW;
        time_wcex.lpfnWndProc = timeWndProc;
        time_wcex.cbClsExtra = 0;
        time_wcex.cbWndExtra = 0;
        time_wcex.hInstance = hInstance;
        time_wcex.hIcon = LoadIcon(time_wcex.hInstance, MAKEINTRESOURCE(IDI_ICON));
        time_wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
        time_wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        time_wcex.lpszMenuName = NULL;
        time_wcex.lpszClassName = TimeWindow::TIMER_CLASS_NAME;
        time_wcex.hIconSm = LoadIcon(time_wcex.hInstance, MAKEINTRESOURCE(IDI_ICON));

        RegisterClassEx(&time_wcex);
        Debug::TryLastErrorMessageBox();
    }
}

/// <summary>
/// 创建一个定时器窗口类并显示窗口，设置窗口样式、圆角和定时器。
/// </summary>
/// <param name="hInstance">应用程序实例句柄。</param>
/// <param name="nCmdShow">窗口显示方式。</param>
/// <returns>如果成功则返回0，如果失败则返回1。</returns>
int CreateTimeClassAndWindow(_In_ HINSTANCE hInstance, _In_ int nCmdShow)
{
    WNDCLASSEX time_wcex = {};
    time_wcex.cbSize = sizeof(WNDCLASSEX);
    if (FALSE == GetClassInfoEx(hInstance, TimeWindow::TIMER_CLASS_NAME, &time_wcex))
    {
        registerTimeClass(hInstance);
    }

    HWND time_hwnd = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        TimeWindow::TIMER_CLASS_NAME,
        TimeWindow::TIMER_WINDOW_TITLE,
        WS_POPUP | WSF_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        TimeWindow::TIMER_WINDOW_WIDTH, TimeWindow::TIMER_WINDOW_HEIGHT,
        NULL,
        NULL,
        hInstance,
        NULL
    );
    Debug::TryLastErrorMessageBox();

    // 设置启动时的不透明度
    SetLayeredWindowAttributes(time_hwnd, 0, 0, LWA_ALPHA);

    // 圆角
    HRGN h_rgn = CreateRoundRectRgn(
        TimeWindow::TIMER_WINDOW_ROUND_X, TimeWindow::TIMER_WINDOW_ROUND_Y,
        TimeWindow::TIMER_WINDOW_WIDTH, TimeWindow::TIMER_WINDOW_HEIGHT,
        TimeWindow::TIMER_WINDOW_ROUND_W, TimeWindow::TIMER_WINDOW_ROUND_H);

    SetWindowRgn(time_hwnd, h_rgn, TRUE);

    SetWindowPos(
        time_hwnd, NULL,
        TimeWindow::TIMER_WINDOW_X, TimeWindow::TIMER_WINDOW_Y,
        TimeWindow::TIMER_WINDOW_WIDTH, TimeWindow::TIMER_WINDOW_HEIGHT,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);

    SetTimer(time_hwnd, TimeWindow::DATE_TIMER_ID, 1000, NULL);

    ShowWindow(time_hwnd, nCmdShow);
    UpdateWindow(time_hwnd);

    return 0;
}
