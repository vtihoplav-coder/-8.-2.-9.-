#include <windows.h>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

HWND hEdit, hLabel, hButton;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        hEdit = CreateWindowExA(
            0, "EDIT", "",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
            20, 20, 250, 25,
            hwnd, (HMENU)1, GetModuleHandle(NULL), NULL);

        hButton = CreateWindowExA(
            0, "BUTTON", "Показати",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            280, 20, 100, 25,
            hwnd, (HMENU)2, GetModuleHandle(NULL), NULL);

        hLabel = CreateWindowExA(
            0, "STATIC", "Тут буде текст",
            WS_CHILD | WS_VISIBLE,
            20, 60, 360, 25,
            hwnd, (HMENU)3, GetModuleHandle(NULL), NULL);
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == 2) // кнопка з ID = 2
        {
            char buffer[256];
            GetWindowTextA(hEdit, buffer, sizeof(buffer));
            SetWindowTextA(hLabel, buffer);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int main()
{
    FreeConsole(); // сховати консольне вікно

    HINSTANCE hInstance = GetModuleHandle(NULL);
    const char CLASS_NAME[] = "MyWinClass";

    WNDCLASSEXA wc{};
    wc.cbSize = sizeof(WNDCLASSEXA);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = CLASS_NAME;

    if (!RegisterClassExA(&wc))
    {
        MessageBoxA(NULL, "Не вдалося зареєструвати клас вікна", "Помилка", MB_OK | MB_ICONERROR);
        return 0;
    }

    HWND hwnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "ЛР8 – Віконний інтерфейс",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME,
        CW_USEDEFAULT, CW_USEDEFAULT,
        420, 150,
        NULL, NULL, hInstance, NULL);

    if (!hwnd)
    {
        MessageBoxA(NULL, "Не вдалося створити вікно", "Помилка", MB_OK | MB_ICONERROR);
        return 0;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}
