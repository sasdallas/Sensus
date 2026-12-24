/**
 * @file samples\debug\Sample.c
 * @brief OutputDebugStringW
 */

#include <windows.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
    HANDLE hFile;
    DWORD dwBytesWritten;
    const char data[] = "It works";

    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    OutputDebugStringW(L"Hello World\r\n");

    
    hFile = CreateFileW(
        L"\\UH10\\ItWorks.txt",
        GENERIC_WRITE,
        0,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hFile == INVALID_HANDLE_VALUE) {
        OutputDebugStringW(L"Failed to create file :-(");
        return 1;
    }

    WriteFile(hFile, data, sizeof(data) / sizeof(char), &dwBytesWritten, NULL);

    CloseHandle(hFile);
    return 0;
}
