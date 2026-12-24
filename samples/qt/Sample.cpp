/**
 * @file samples\qt\Sample.cpp
 * @brief Small Qt app that draws text in a Sensus tile
 *
 * This has to be installed as a package and opened from its tile, since the HMI
 * decides when an app is allowed to draw. See README.md.
 */

#include <QtGui/QtGui>
#include <windows.h>

#include "QtVictoriaIF.h"

#define SCREEN_WIDTH    768
#define SCREEN_HEIGHT   1024

// The HMI's tap-to-minimize strip covers the top of the tile
#define HEADER_HEIGHT   144

// The HMI stops waiting for the first frame eventually, so give up before it does
#define DRAW_TIMEOUT    900

static HANDLE g_hLog = INVALID_HANDLE_VALUE;

static void Log(const char *message) {
    DWORD dwBytesWritten;
    if (g_hLog == INVALID_HANDLE_VALUE) return;
    WriteFile(g_hLog, message, strlen(message), &dwBytesWritten, NULL);
    WriteFile(g_hLog, "\r\n", 2, &dwBytesWritten, NULL);
    FlushFileBuffers(g_hLog);
}

/*
 * Whenever the tile changes state (opened, minimized, ...) the HMI sends WILL, then DID.
 * Each one has to be answered exactly once or the HMI gets stuck, for other apps too.
 */
class SystemUICallback : public AbstractQVICIFBuiltInSystemUICallBack {
public:
    volatile LONG will;
    volatile LONG did;

    SystemUICallback() : will(0), did(0) {}

    // These might not be on the GUI thread, so only OnTimer touches Qt
    virtual void notifyWillSetWidgetState() {
        QVICIFBuiltInSystemUI::GetInstance()->ReportWillSetWidgetStateCompleted(QVICIFBuiltInSystemUI::NoCapture);
        InterlockedIncrement(&will);
    }

    virtual void notifyDidSetWidgetState() {
        InterlockedIncrement(&did);
    }
};

// Pointers because minicrt doesn't run constructors for globals
static SystemUICallback *g_callback;
static QWindow *g_window;
static QOpenGLContext *g_context;
static bool g_drawPending;
static bool g_closing;
static DWORD g_drawStart;

static void ReportDid(bool drawn) {
    Log(drawn ? "DID: drawn" : "DID: not drawn");
    QVICIFBuiltInSystemUI::GetInstance()->ReportDidSetWidgetStateCompleted(
        drawn ? QVICIFBuiltInSystemUI::FirstDrawCompleted : QVICIFBuiltInSystemUI::NoDraw);
}

static bool Paint() {
    // The window covers the whole screen, but only this part belongs to our tile.
    // It moved slightly in newer HMI versions, which have this marker file.
    bool newHmi = GetFileAttributesW(L"\\HDD3\\Qt\\IHU_NEW") != INVALID_FILE_ATTRIBUTES;
    int top = newHmi ? 318 : 334;
    int height = newHmi ? 590 : 587;
    bool drawn;

    if (!g_context->makeCurrent(g_window)) return false;

    // Everything outside of the tile must stay transparent
    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    {
        QOpenGLPaintDevice device(SCREEN_WIDTH, SCREEN_HEIGHT);
        QPainter painter(&device);
        drawn = painter.isActive();
        if (drawn) {
            QFont font(QString::fromUtf8("VolvoSansGlobal Medium"));
            font.setPixelSize(48);

            painter.fillRect(0, top, SCREEN_WIDTH, height, QColor(16, 40, 64));
            painter.setFont(font);
            painter.setPen(QColor(Qt::white));
            painter.drawText(
                QRect(0, top + HEADER_HEIGHT, SCREEN_WIDTH, height - HEADER_HEIGHT),
                Qt::AlignCenter,
                QString::fromUtf8("Hello from Qt")
            );
        }
    }

    if (drawn) g_context->swapBuffers(g_window);
    g_context->doneCurrent();
    return drawn;
}

static void FinishDraw(bool drawn) {
    if (g_drawPending) ReportDid(drawn);
    g_drawPending = false;
}

static void CALLBACK OnTimer(HWND hwnd, UINT message, UINT_PTR id, DWORD time) {
    LONG did;

    UNREFERENCED_PARAMETER(hwnd);
    UNREFERENCED_PARAMETER(message);
    UNREFERENCED_PARAMETER(id);
    UNREFERENCED_PARAMETER(time);

    if (g_closing) return;

    // We're about to change state, so a frame we still owe is no longer wanted
    if (InterlockedExchange(&g_callback->will, 0)) FinishDraw(false);

    did = InterlockedExchange(&g_callback->did, 0);
    if (did) {
        FinishDraw(false);
        while (--did > 0) ReportDid(false); // only the latest one matters

        switch (QVICIFUserInterface::GetInstance()->GetWidgetState()) {
            case QtVictoriaIF_Common::Maximized:
                g_drawPending = true;
                g_drawStart = GetTickCount();
                break;

            case QtVictoriaIF_Common::Suspend:
                ReportDid(false);
                g_closing = true;
                g_window->close();
                QCoreApplication::exit(0);
                return;

            default:
                ReportDid(false);
                break;
        }
    }

    if (g_drawPending) {
        if (g_window->isExposed() && Paint()) {
            FinishDraw(true);
        } else if (GetTickCount() - g_drawStart >= DRAW_TIMEOUT) {
            FinishDraw(false);
        }
    }
}

// Qt's plugins aren't next to our executable, so find the ones that came with the firmware
static void AddPluginPath() {
    static const wchar_t *const paths[][2] = {
        { L"\\SD2\\APL\\Qt\\plugins",  L"\\SD2\\APL\\Qt\\plugins\\platforms\\qwindows.dll" },
        { L"\\APL\\Qt\\plugins",       L"\\APL\\Qt\\plugins\\platforms\\qwindows.dll" },
        { L"\\SD\\APL\\Qt\\plugins",   L"\\SD\\APL\\Qt\\plugins\\platforms\\qwindows.dll" },
        { L"\\HDD3\\Qt\\plugins",      L"\\HDD3\\Qt\\plugins\\platforms\\qwindows.dll" },
        { L"\\HDD3\\APL\\Qt\\plugins", L"\\HDD3\\APL\\Qt\\plugins\\platforms\\qwindows.dll" },
    };

    for (int i = 0; i < _countof(paths); i++) {
        if (GetFileAttributesW(paths[i][1]) != INVALID_FILE_ATTRIBUTES) {
            QCoreApplication::addLibraryPath(QString::fromWCharArray(paths[i][0]));
            return;
        }
    }

    Log("No Qt platform plugin found");
}

// Qt needs the launcher's arguments, they contain the ID the HMI knows us by.
// qWinMain splits "<module path>" <command line> into argc and argv.
void qWinMain(HINSTANCE, HINSTANCE, LPSTR, int, int &, QVector<char *> &); // not in any header

static bool ParseCommandLine(HINSTANCE hInstance, LPCWSTR lpCmdLine, int &argc, QVector<char *> &argv) {
    static char commandLine[4096]; // argv points into this
    wchar_t module[MAX_PATH];
    int length;

    if (!GetModuleFileNameW(hInstance, module, MAX_PATH)) return false;

    commandLine[0] = '"';
    length = WideCharToMultiByte(CP_ACP, 0, module, -1, commandLine + 1, sizeof(commandLine) - 3, NULL, NULL);
    if (!length) return false;
    commandLine[length++] = '"'; // length includes the terminator, so this replaces it
    commandLine[length++] = ' ';
    if (!WideCharToMultiByte(CP_ACP, 0, lpCmdLine, -1, commandLine + length, sizeof(commandLine) - length, NULL, NULL)) return false;

    argc = 0;
    qWinMain(hInstance, NULL, commandLine, SW_SHOWNORMAL, argc, argv);
    return argc > 0;
}

static int RunWindow() {
    SystemUICallback callback;
    QVICIFBuiltInSystemUI *systemUI = QVICIFBuiltInSystemUI::GetInstance();
    int status = 1;

    g_callback = &callback;
    systemUI->Initialize();
    if (!systemUI->AddEventCallback(&callback)) {
        Log("AddEventCallback failed");
        return 1;
    }

    {
        QSurfaceFormat format;
        format.setRenderableType(QSurfaceFormat::OpenGLES);
        format.setVersion(2, 0);

        QWindow window;
        window.setSurfaceType(QSurface::OpenGLSurface);
        window.setFormat(format);
        g_window = &window;

        QOpenGLContext context;
        context.setFormat(format);
        g_context = &context;

        if (context.create()) {
            UINT_PTR timer = SetTimer(NULL, 0, 16, OnTimer);
            if (timer) {
                window.resize(SCREEN_WIDTH, SCREEN_HEIGHT);
                window.show();
                Log("Running");
                status = QGuiApplication::exec();
                KillTimer(NULL, timer);
            } else {
                Log("SetTimer failed");
            }
        } else {
            Log("Failed to create the OpenGL context");
        }

        if (!g_closing) window.close();
    }

    // Answer whatever is left before we stop listening
    FinishDraw(false);
    for (LONG did = InterlockedExchange(&callback.did, 0); did > 0; did--) ReportDid(false);
    systemUI->DeleteEventCallback(&callback);
    return status;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
    int argc;
    QVector<char *> argv(8);
    int status;

    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(nCmdShow);

    g_hLog = CreateFileW(
        L"\\UH10\\SampleQt.txt",
        GENERIC_WRITE,
        FILE_SHARE_READ,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (!ParseCommandLine(hInstance, lpCmdLine, argc, argv)) {
        Log("Failed to parse the command line");
        return 1;
    }

    AddPluginPath();

    {
        QGuiApplication app(argc, argv.data());
        QFontDatabase::addApplicationFont(QString::fromWCharArray(L"\\SD2\\APL\\RES\\VolvoSansGlobalMedium.ttf"));

        if (QVICIFQexecIdManager::GetInstance()->GetQexecId()) {
            status = RunWindow();
        } else {
            Log("No execution ID, was this opened from its tile?");
            status = 1;
        }
    }

    Log("Exiting");
    if (g_hLog != INVALID_HANDLE_VALUE) CloseHandle(g_hLog);
    return status;
}
