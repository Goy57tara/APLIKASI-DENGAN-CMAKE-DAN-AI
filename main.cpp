#include <windows.h>
#include <string>
#include <sstream>
#include "src/calculator.h"

// Global variables
HWND hDisplay;
Calculator calc;
HFONT hFont;
HFONT hDisplayFont;

// Window messages
#define ID_DISPLAY 1001
#define ID_BTN_0 1100
#define ID_BTN_1 1101
#define ID_BTN_2 1102
#define ID_BTN_3 1103
#define ID_BTN_4 1104
#define ID_BTN_5 1105
#define ID_BTN_6 1106
#define ID_BTN_7 1107
#define ID_BTN_8 1108
#define ID_BTN_9 1109
#define ID_BTN_DOT 1110
#define ID_BTN_PLUS 1200
#define ID_BTN_MINUS 1201
#define ID_BTN_MULTIPLY 1202
#define ID_BTN_DIVIDE 1203
#define ID_BTN_EQUALS 1204
#define ID_BTN_CLEAR 1205
#define ID_BTN_BACKSPACE 1206
#define ID_BTN_SQRT 1207
#define ID_BTN_SQUARE 1208
#define ID_BTN_RECIPROCAL 1209
#define ID_BTN_NEGATE 1210
#define ID_BTN_PERCENT 1211

// Function prototypes
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void CreateButtons(HWND hwnd);
void UpdateDisplay();

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "CalculatorClass";
    
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    RegisterClassA(&wc);
    
    // Create main window - centered on screen
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    int windowWidth = 400;
    int windowHeight = 550;
    int x = (screenWidth - windowWidth) / 2;
    int y = (screenHeight - windowHeight) / 2;
    
    HWND hwnd = CreateWindowExA(
        WS_EX_OVERLAPPEDWINDOW,
        CLASS_NAME,
        "Kalkulator - Scientific Calculator",
        WS_OVERLAPPEDWINDOW,
        x, y, windowWidth, windowHeight,
        NULL, NULL, hInstance, NULL
    );
    
    if (hwnd == NULL) {
        return 0;
    }
    
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    // Message loop
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    DeleteObject(hFont);
    DeleteObject(hDisplayFont);
    
    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            HINSTANCE hInstance = GetModuleHandle(NULL);
            
            // Create display
            hDisplay = CreateWindowExA(
                WS_EX_CLIENTEDGE,
                "STATIC",
                "0",
                WS_CHILD | WS_VISIBLE | SS_RIGHT,
                10, 10, 370, 50,
                hwnd, (HMENU)ID_DISPLAY, hInstance, NULL
            );
            
            hDisplayFont = CreateFontA(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Arial");
            SendMessage(hDisplay, WM_SETFONT, (WPARAM)hDisplayFont, TRUE);
            
            hFont = CreateFontA(14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Arial");
            
            CreateButtons(hwnd);
            break;
        }
        
        case WM_COMMAND: {
            int buttonId = LOWORD(wParam);
            
            // Number buttons
            if (buttonId >= ID_BTN_0 && buttonId <= ID_BTN_9) {
                int digit = buttonId - ID_BTN_0;
                calc.inputNumber(std::to_string(digit).c_str());
                UpdateDisplay();
            }
            // Decimal point
            else if (buttonId == ID_BTN_DOT) {
                calc.inputDecimal();
                UpdateDisplay();
            }
            // Operators
            else if (buttonId == ID_BTN_PLUS) {
                calc.inputOperator("+");
                UpdateDisplay();
            }
            else if (buttonId == ID_BTN_MINUS) {
                calc.inputOperator("-");
                UpdateDisplay();
            }
            else if (buttonId == ID_BTN_MULTIPLY) {
                calc.inputOperator("*");
                UpdateDisplay();
            }
            else if (buttonId == ID_BTN_DIVIDE) {
                calc.inputOperator("/");
                UpdateDisplay();
            }
            // Equals
            else if (buttonId == ID_BTN_EQUALS) {
                calc.calculateResult();
                UpdateDisplay();
            }
            // Clear
            else if (buttonId == ID_BTN_CLEAR) {
                calc.clear();
                UpdateDisplay();
            }
            // Backspace
            else if (buttonId == ID_BTN_BACKSPACE) {
                calc.backspace();
                UpdateDisplay();
            }
            // Square root
            else if (buttonId == ID_BTN_SQRT) {
                calc.squareRoot();
                UpdateDisplay();
            }
            // Square
            else if (buttonId == ID_BTN_SQUARE) {
                calc.square();
                UpdateDisplay();
            }
            // Reciprocal
            else if (buttonId == ID_BTN_RECIPROCAL) {
                calc.reciprocal();
                UpdateDisplay();
            }
            // Negate
            else if (buttonId == ID_BTN_NEGATE) {
                calc.negate();
                UpdateDisplay();
            }
            // Percent
            else if (buttonId == ID_BTN_PERCENT) {
                calc.inputPercent();
                UpdateDisplay();
            }
            break;
        }
        
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        
        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

void CreateButtons(HWND hwnd) {
    HINSTANCE hInstance = GetModuleHandle(NULL);
    int btnX = 10;
    int btnY = 70;
    int btnWidth = 85;
    int btnHeight = 50;
    int spacing = 5;
    
    // Row 1: Clear, Backspace, %, /
    CreateWindowExA(0, "BUTTON", "C", WS_CHILD | WS_VISIBLE,
        btnX, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_CLEAR, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "Back", WS_CHILD | WS_VISIBLE,
        btnX + btnWidth + spacing, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_BACKSPACE, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "%", WS_CHILD | WS_VISIBLE,
        btnX + 2 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_PERCENT, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "/", WS_CHILD | WS_VISIBLE,
        btnX + 3 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_DIVIDE, hInstance, NULL);
    
    // Row 2: 7, 8, 9, *
    btnY += btnHeight + spacing;
    CreateWindowExA(0, "BUTTON", "7", WS_CHILD | WS_VISIBLE,
        btnX, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_7, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "8", WS_CHILD | WS_VISIBLE,
        btnX + btnWidth + spacing, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_8, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "9", WS_CHILD | WS_VISIBLE,
        btnX + 2 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_9, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "*", WS_CHILD | WS_VISIBLE,
        btnX + 3 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_MULTIPLY, hInstance, NULL);
    
    // Row 3: 4, 5, 6, -
    btnY += btnHeight + spacing;
    CreateWindowExA(0, "BUTTON", "4", WS_CHILD | WS_VISIBLE,
        btnX, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_4, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "5", WS_CHILD | WS_VISIBLE,
        btnX + btnWidth + spacing, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_5, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "6", WS_CHILD | WS_VISIBLE,
        btnX + 2 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_6, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "-", WS_CHILD | WS_VISIBLE,
        btnX + 3 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_MINUS, hInstance, NULL);
    
    // Row 4: 1, 2, 3, +
    btnY += btnHeight + spacing;
    CreateWindowExA(0, "BUTTON", "1", WS_CHILD | WS_VISIBLE,
        btnX, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_1, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "2", WS_CHILD | WS_VISIBLE,
        btnX + btnWidth + spacing, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_2, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "3", WS_CHILD | WS_VISIBLE,
        btnX + 2 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_3, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "+", WS_CHILD | WS_VISIBLE,
        btnX + 3 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_PLUS, hInstance, NULL);
    
    // Row 5: 0, ., sqrt, =
    btnY += btnHeight + spacing;
    CreateWindowExA(0, "BUTTON", "0", WS_CHILD | WS_VISIBLE,
        btnX, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_0, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", ".", WS_CHILD | WS_VISIBLE,
        btnX + btnWidth + spacing, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_DOT, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "sqrt", WS_CHILD | WS_VISIBLE,
        btnX + 2 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_SQRT, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "=", WS_CHILD | WS_VISIBLE,
        btnX + 3 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_EQUALS, hInstance, NULL);
    
    // Row 6: x2, 1/x, +/-
    btnY += btnHeight + spacing;
    CreateWindowExA(0, "BUTTON", "x2", WS_CHILD | WS_VISIBLE,
        btnX, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_SQUARE, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "1/x", WS_CHILD | WS_VISIBLE,
        btnX + btnWidth + spacing, btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_RECIPROCAL, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "+/-", WS_CHILD | WS_VISIBLE,
        btnX + 2 * (btnWidth + spacing), btnY, btnWidth, btnHeight, hwnd, (HMENU)ID_BTN_NEGATE, hInstance, NULL);
    
    // Apply font to all buttons
    HWND hChild = GetWindow(hwnd, GW_CHILD);
    while (hChild != NULL) {
        int id = GetDlgCtrlID(hChild);
        if (id >= ID_BTN_0 || id == ID_BTN_DOT || id == ID_BTN_PLUS || id == ID_BTN_MINUS || 
            id == ID_BTN_MULTIPLY || id == ID_BTN_DIVIDE || id == ID_BTN_EQUALS || id == ID_BTN_CLEAR ||
            id == ID_BTN_BACKSPACE || id == ID_BTN_SQRT || id == ID_BTN_SQUARE || id == ID_BTN_RECIPROCAL ||
            id == ID_BTN_NEGATE || id == ID_BTN_PERCENT) {
            SendMessage(hChild, WM_SETFONT, (WPARAM)hFont, TRUE);
        }
        hChild = GetWindow(hChild, GW_HWNDNEXT);
    }
}

void UpdateDisplay() {
    std::string display = calc.getDisplay();
    SetWindowTextA(hDisplay, display.c_str());
}
