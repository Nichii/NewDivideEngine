# NewDivideEngine

## Build

The Windows x64 build requires MSVC, a Windows SDK, CMake 3.24 or newer, and Ninja. From the repository root, use a Visual Studio Developer PowerShell initialized for the x64 toolchain.

### Debug

```powershell
cmake --preset x64-debug
cmake --build --preset x64-debug
.\out\build\x64-debug\NewDivideEngine\NewDivideEngine.exe
```

### Release

```powershell
cmake --preset x64-release
cmake --build --preset x64-release
.\out\build\x64-release\NewDivideEngine\NewDivideEngine.exe
```

If a build directory was configured with the old Visual Studio Segment Heap include, run `cmake --fresh --preset x64-debug` or `cmake --fresh --preset x64-release` for that configuration before rebuilding.

## Verification

The executable opens a fixed-size **New Divide Engine** window. Minimize it, restore it, then close it and check that `$LASTEXITCODE` is `0`. The project currently registers zero CTest tests.
