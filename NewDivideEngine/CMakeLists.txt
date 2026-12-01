# CMakeList.txt : CMake project for NewDivideEngine, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (NewDivideEngine
"src/main.cpp"
"src/Application.h"
"src/Application.cpp"
)

target_compile_features(NewDivideEngine PRIVATE cxx_std_20)
set_property(TARGET NewDivideEngine PROPERTY CXX_EXTENSIONS OFF)

if (MSVC)
  target_compile_options(NewDivideEngine PRIVATE /W4 /permissive-)
endif()

# TODO: Add tests and install targets if needed.
