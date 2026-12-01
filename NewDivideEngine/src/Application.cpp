#include "Application.h"

#include "Platform/Windows/Win32Window.h"

#include <cstdlib>

int Application::Run()
{
    nde::platform::Win32Window window;
    if (!window.Create())
    {
        return EXIT_FAILURE;
    }

    return window.RunMessageLoop();
}
