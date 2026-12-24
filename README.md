# Sensus
Sensus SDK

## Building
Ensure you have Toradex SDK and WinCE7 compilers installed to C:\WINCE700.

Ensure that both `C:\WINCE700\sdk\bin\i386\` and `C:\WINCE700\sdk\bin\i386\arm\` are on your PATH!

You should have CMake and Ninja installed (use winget).

Run:

```
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="cmake\windows.cmake" -GNinja
```

Then run:
```
cmake --build build
```
