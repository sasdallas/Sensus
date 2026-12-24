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

### Qt headers
The Qt sample needs the Qt 5.1.0 headers

Download [qtbase-opensource-src-5.1.0.zip](https://download.qt.io/archive/qt/5.1/5.1.0/submodules/qtbase-opensource-src-5.1.0.zip) and extract it to `C:\Qt\5.1.0`.

To use Qt in your own target, link `Sensus::QtHeaders` and the libraries you need, like `Sensus::Qt5Core`. See `samples/qt/CMakeLists.txt` for the other flags. `Q_OBJECT` isn't supported yet, it needs the 5.1.0 version of `moc`.

## AI usage

AI was used partially during development of SDK. I marked files it touched.
