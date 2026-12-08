#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define ID_BTN_LEFT 101
#define ID_BTN_RIGHT 102
#define ID_EDIT_INTERVAL 103
#define HOTKEY_F6_ID 1

volatile bool isRunning = false;
bool isLeftClick = true;
int clickInterval = 100;

HWND hEditInterval;
HWND hStatusLabel;

DWORD WINAPI ClickerThread(LPVOID lpParam) {
    INPUT input[2] = {0};
    input[0].type = INPUT_MOUSE;
    input[1].type = INPUT_MOUSE;

    while (1) {
        if (isRunning) {
            if (isLeftClick) {
                input[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
                input[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
            } else {
                input[0].mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;
                input[1].mi.dwFlags = MOUSEEVENTF_RIGHTUP;
            }

            SendInput(2, input, sizeof(INPUT));
            Sleep(clickInterval);
        } else {
            Sleep(10);
        }
    }
    return 0;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            CreateWindow("BUTTON", "Left Click", WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP,
                         20, 20, 100, 20, hwnd, (HMENU)ID_BTN_LEFT, NULL, NULL);
            CreateWindow("BUTTON", "Right Click", WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON,
                         130, 20, 100, 20, hwnd, (HMENU)ID_BTN_RIGHT, NULL, NULL);
            CheckRadioButton(hwnd, ID_BTN_LEFT, ID_BTN_RIGHT, ID_BTN_LEFT);

            CreateWindow("STATIC", "Interval (ms):", WS_CHILD | WS_VISIBLE,
                         20, 60, 100, 20, hwnd, NULL, NULL, NULL);
            hEditInterval = CreateWindow("EDIT", "100", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
                                         130, 60, 100, 20, hwnd, (HMENU)ID_EDIT_INTERVAL, NULL, NULL);

            hStatusLabel = CreateWindow("STATIC", "Status: OFF", WS_CHILD | WS_VISIBLE,
                                        20, 100, 250, 20, hwnd, NULL, NULL, NULL);

            RegisterHotKey(hwnd, HOTKEY_F6_ID, 0, VK_F6);
            break;

        case WM_COMMAND:
            if (LOWORD(wParam) == ID_BTN_LEFT) isLeftClick = true;
            if (LOWORD(wParam) == ID_BTN_RIGHT) isLeftClick = false;
            break;

        case WM_HOTKEY:
            if (wParam == HOTKEY_F6_ID) {
                isRunning = !isRunning;

                if (isRunning) {
                    char buf[16];
                    GetWindowText(hEditInterval, buf, 16);
                    clickInterval = atoi(buf);

                    if (clickInterval < 0) clickInterval = 0;
                }

                if (isRunning) {
                    SetWindowText(hStatusLabel, "Status: ON");
                } else {
                    SetWindowText(hStatusLabel, "Status: OFF");
                }
            }
            break;

        case WM_DESTROY:
            UnregisterHotKey(hwnd, HOTKEY_F6_ID);
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "Autoclicker";

    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hIcon = LoadIcon(hInstance, "IDI_ICON1");
    wc.hIconSm = (HICON)LoadImage(hInstance, "IDI_ICON1", IMAGE_ICON,
                                  GetSystemMetrics(SM_CXSMICON),
                                  GetSystemMetrics(SM_CYSMICON), 0);

    RegisterClassEx(&wc);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, "Autoclicker",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 290, 180,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);

    CreateThread(NULL, 0, ClickerThread, NULL, 0, NULL);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}