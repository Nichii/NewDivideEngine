#include "Win32Window.h"

#include <cstdio>
#include <cstdlib>

namespace nde::platform
{
namespace
{
constexpr wchar_t WindowClassName[] = L"NewDivideEngineWindow";
constexpr wchar_t WindowTitle[] = L"New Divide Engine";
constexpr LONG ClientWidth = 960;
constexpr LONG ClientHeight = 540;
constexpr DWORD WindowStyle = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
constexpr DWORD ExtendedStyle = 0;

void ReportWin32Error(const char* operation) noexcept
{
    const DWORD error = GetLastError();
    std::fprintf(stderr, "%s failed (Win32 error %lu).\n", operation, error);
}

LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam) noexcept
{
    if (message == WM_CLOSE)
    {
        // Keep the HWND alive until application shutdown unwinds its resource owners.
        PostQuitMessage(EXIT_SUCCESS);
        return 0;
    }

    return DefWindowProcW(window, message, wParam, lParam);
}
}

Win32Window::~Win32Window()
{
    if (_window != nullptr && !DestroyWindow(_window))
    {
        ReportWin32Error("DestroyWindow");
    }

    if (_windowClass != 0 && !UnregisterClassW(WindowClassName, _instance))
    {
        ReportWin32Error("UnregisterClassW");
    }
}

bool Win32Window::Create()
{
    const HINSTANCE instance = GetModuleHandleW(nullptr);
    if (instance == nullptr)
    {
        ReportWin32Error("GetModuleHandleW");
        return false;
    }

    RECT windowRect{0, 0, ClientWidth, ClientHeight};
    if (!AdjustWindowRectEx(&windowRect, WindowStyle, FALSE, ExtendedStyle))
    {
        ReportWin32Error("AdjustWindowRectEx");
        return false;
    }

    const HCURSOR cursor = LoadCursorW(nullptr, IDC_ARROW);
    if (cursor == nullptr)
    {
        ReportWin32Error("LoadCursorW");
        return false;
    }

    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WindowProcedure;
    windowClass.hInstance = instance;
    windowClass.hCursor = cursor;
    // Win32 encodes class background colors as the system color index plus one.
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(static_cast<INT_PTR>(COLOR_WINDOW + 1));
    windowClass.lpszClassName = WindowClassName;

    const ATOM windowClassAtom = RegisterClassExW(&windowClass);
    if (windowClassAtom == 0)
    {
        ReportWin32Error("RegisterClassExW");
        return false;
    }

    _instance = instance;
    _windowClass = windowClassAtom;

    _window = CreateWindowExW(
        ExtendedStyle,
        WindowClassName,
        WindowTitle,
        WindowStyle,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        windowRect.right - windowRect.left,
        windowRect.bottom - windowRect.top,
        nullptr,
        nullptr,
        _instance,
        nullptr);
    if (_window == nullptr)
    {
        ReportWin32Error("CreateWindowExW");
        return false;
    }

    ShowWindow(_window, SW_SHOWNORMAL);
    return true;
}

int Win32Window::RunMessageLoop() const
{
    MSG message{};
    for (;;)
    {
        const BOOL result = GetMessageW(&message, nullptr, 0, 0);
        if (result == -1)
        {
            ReportWin32Error("GetMessageW");
            return EXIT_FAILURE;
        }

        if (result == 0)
        {
            return static_cast<int>(message.wParam);
        }

        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}
}
