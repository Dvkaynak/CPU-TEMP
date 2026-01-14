#include <windows.h>
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

NOTIFYICONDATA nid;
HWND hWnd;

// ?? Örnek sýcaklýk fonksiyonu (buraya kendi gerçek okuma kodunu koyabilirsin)
float GetCPUTemp() {
    static float temp = 45.0f;
    temp += (rand() % 5 - 2);
    if (temp < 30) temp = 30;
    if (temp > 80) temp = 80;
    return temp;
}

// ?? Tray üzerindeki tooltip'i günceller
void UpdateTrayTooltip(float temp) {
    char tip[64];
    sprintf(tip, "CPU Sicakligi: %.1f°C", temp);
    strcpy(nid.szTip, tip);
    Shell_NotifyIcon(NIM_MODIFY, &nid);
}

// ?? Basit pencere mesaj iþleyicisi (tray týklamalarý için)
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_USER + 1:
            if (lParam == WM_LBUTTONDOWN) {
                MessageBox(NULL, "Programdan cikiliyor...", "Bilgi", MB_OK);
                Shell_NotifyIcon(NIM_DELETE, &nid);
                PostQuitMessage(0);
            }
            break;
        case WM_DESTROY:
            Shell_NotifyIcon(NIM_DELETE, &nid);
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// ?? Program baþlangýcý
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nCmdShow) {
    srand(time(NULL));

    // Pencere sýnýfý oluþtur (tray mesajlarý için)
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "TrayClass";
    RegisterClass(&wc);

    // Gizli pencere oluþtur (tray için gerekli)
    hWnd = CreateWindow("TrayClass", "CPU Tray", 0, 0, 0, 0, 0, NULL, NULL, hInst, NULL);

    // Tray simgesi ekle
    nid.cbSize = sizeof(NOTIFYICONDATA);
    nid.hWnd = hWnd;
    nid.uID = 1;
    nid.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE;
    nid.uCallbackMessage = WM_USER + 1;
    nid.hIcon = LoadIcon(NULL, IDI_INFORMATION);
    strcpy(nid.szTip, "CPU Sicakligi: --°C");
    Shell_NotifyIcon(NIM_ADD, &nid);

    // ?? Güncelleme döngüsü (her 2 saniyede bir sýcaklýðý yeniler)
    SetTimer(hWnd, 1, 2000, NULL);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        if (msg.message == WM_TIMER) {
            float temp = GetCPUTemp();
            UpdateTrayTooltip(temp);
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}

