#pragma once

#include <Windows.h>

namespace nde::platform
{
class Win32Window
{
public:
    Win32Window() = default;
    ~Win32Window();

    Win32Window(const Win32Window&) = delete;
    Win32Window& operator=(const Win32Window&) = delete;

    [[nodiscard]] bool Create();
    [[nodiscard]] int RunMessageLoop() const;

private:
    HINSTANCE _instance = nullptr;
    ATOM _windowClass = 0;
    HWND _window = nullptr;
};
}
