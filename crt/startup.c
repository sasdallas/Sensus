/**
 * @file crt\startup.c
 * @brief WinMain shim thingy
 */

#include <windows.h>

extern int WINAPI WinMain(HINSTANCE, HINSTANCE, LPWSTR, int);

void WinMainCRTStartup() {
    // TODO Call constructors and stuff
    ExitProcess(
        WinMain(
            GetModuleHandleW(NULL),
            NULL,
            GetCommandLineW(),
            SW_SHOWNORMAL
        )
    );
}
