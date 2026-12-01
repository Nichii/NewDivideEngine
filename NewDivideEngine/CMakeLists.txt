# CMakeList.txt : CMake project for NewDivideEngine, include source and define
# project specific logic here.
#

add_library(NdePlatformWin32 STATIC
  src/Platform/Windows/Win32Window.h
  src/Platform/Windows/Win32Window.cpp
)

target_compile_features(NdePlatformWin32 PRIVATE cxx_std_20)
set_property(TARGET NdePlatformWin32 PROPERTY CXX_EXTENSIONS OFF)
target_compile_definitions(NdePlatformWin32 PRIVATE UNICODE)
target_link_libraries(NdePlatformWin32 PRIVATE user32)

# Add source to this project's executable.
add_executable (NewDivideEngine
"src/main.cpp"
"src/Application.h"
"src/Application.cpp"
)

target_compile_features(NewDivideEngine PRIVATE cxx_std_20)
set_property(TARGET NewDivideEngine PROPERTY CXX_EXTENSIONS OFF)
target_link_libraries(NewDivideEngine PRIVATE NdePlatformWin32)

if (MSVC)
  target_compile_options(NdePlatformWin32 PRIVATE /W4 /permissive-)
  target_compile_options(NewDivideEngine PRIVATE /W4 /permissive-)
endif()

# TODO: Add tests and install targets if needed.
