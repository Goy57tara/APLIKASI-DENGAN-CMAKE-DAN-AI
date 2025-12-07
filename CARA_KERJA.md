# CARA_KERJA.md - Dokumentasi Teknis Kalkulator

## 1. OVERVIEW PROGRAM

Program kalkulator ini adalah aplikasi GUI berbasis Windows API yang mengimplementasikan calculator scientific dengan fitur lengkap.

**Tujuan Utama:**
- Menyediakan interface kalkulator yang user-friendly
- Mendukung operasi matematika basic dan advanced
- Running as standalone GUI tanpa console window

---

## 2. ARSITEKTUR SISTEM

### 2.1 Component Diagram
```
┌─────────────────────────────────────┐
│        Windows GUI Layer            │
│  (main.cpp - Event Handling)        │
├─────────────────────────────────────┤
│                                     │
│  WM_COMMAND → Button Click ─────┐  │
│                                  │  │
└──────────────────────────────────┼──┘
                                   │
                    ┌──────────────▼────────────┐
                    │   Calculator Logic        │
                    │  (src/calculator.cpp)     │
                    │  - Input Processing       │
                    │  - Math Calculations      │
                    │  - State Management       │
                    └──────────────┬────────────┘
                                   │
                    ┌──────────────▼────────────┐
                    │    Display Output         │
                    │  (Window Text Update)     │
                    └───────────────────────────┘
```

### 2.2 File Structure
```
Calculator.h
├── Private Members:
│   ├── double result             // Hasil perhitungan terakhir
│   ├── string currentInput       // Input di display
│   ├── char lastOperator        // Operator sebelumnya
│   ├── double previousValue     // Value sebelum operator
│   └── bool newNumber           // Flag untuk input baru
│
├── Public Methods:
│   ├── inputNumber(digit)       // Input angka 0-9
│   ├── inputOperator(op)        // Input operator +,-,*,/
│   ├── inputDecimal()           // Input decimal point
│   ├── calculateResult()        // Hitung dan tampilkan hasil
│   ├── clear()                  // Reset semua
│   ├── backspace()              // Hapus digit terakhir
│   ├── getDisplay()             // Return string untuk display
│   └── Advanced Operations:
│       ├── squareRoot()         // Akar kuadrat
│       ├── square()             // Kuadrat
│       ├── reciprocal()         // 1/x
│       ├── negate()             // -x
│       └── inputPercent()       // x%
```

---

## 3. FLOW DARI BUTTON CLICK SAMPAI DISPLAY

### 3.1 Sequence Diagram

```
User Click Button
       │
       ▼
Windows sends WM_COMMAND
       │
       ▼
WindowProc receives message
       │
       ├─ Extract button ID (LOWORD wParam)
       │
       ├─ Match with ID_BTN_X
       │
       ▼
Call appropriate Calculator method
       │
       ├─ inputNumber()
       ├─ inputOperator()
       ├─ calculateResult()
       ├─ squareRoot()
       └─ ... etc
       │
       ▼
Calculator updates internal state
       │
       ├─ Modify currentInput
       ├─ Update result if needed
       └─ Process the input
       │
       ▼
UpdateDisplay() called
       │
       ├─ Get display string from Calculator
       │
       ├─ Convert to Windows format (ANSI)
       │
       ▼
SetWindowTextA() updates display
       │
       ▼
User sees result on screen
```

### 3.2 Detailed Example: "5 + 3 = 8"

**Initial State:**
```
currentInput = "0"
result = 0
lastOperator = '\0'
previousValue = 0
newNumber = true
```

**Step 1: User Click "5"**
```
Call: inputNumber("5")
- newNumber = true, so replace currentInput
- currentInput = "5"
- newNumber = false
Display: "5"
```

**Step 2: User Click "+"**
```
Call: inputOperator("+")
- lastOperator is '\0', skip calculateResult()
- previousValue = stod("5") = 5.0
- lastOperator = '+'
- newNumber = true (ready for next input)
Display: "5" (no change visible)
```

**Step 3: User Click "3"**
```
Call: inputNumber("3")
- newNumber = true, so replace currentInput
- currentInput = "3"
- newNumber = false
Display: "3"
```

**Step 4: User Click "="**
```
Call: calculateResult()
- lastOperator = '+', so proceed
- currentValue = stod("3") = 3.0
- result = 5.0 + 3.0 = 8.0
- Convert to string: "8"
- currentInput = "8"
- lastOperator = '\0'
- newNumber = true
Display: "8"
```

---

## 4. STATE MANAGEMENT

### 4.1 Input Modes

Program memiliki beberapa mode input:

```
MODE 1: Starting Fresh
- newNumber = true
- Ketika digit ditekan, replace currentInput dengan digit baru

MODE 2: Continuing Input
- newNumber = false
- Ketika digit ditekan, append ke currentInput

MODE 3: After Operator
- lastOperator != '\0'
- previousValue = first operand
- Siap untuk menerima operand kedua

MODE 4: After Equals
- lastOperator = '\0'
- newNumber = true
- Siap untuk perhitungan baru
```

### 4.2 Multi-operation Chaining

Program mendukung chaining operasi tanpa equals:
```
User Input: 5 + 3 * 2 =

Step 1: Click 5     → currentInput="5", newNumber=true
Step 2: Click +     → previousValue=5, lastOperator='+', newNumber=true
Step 3: Click 3     → currentInput="3"
Step 4: Click *     
        → calculateResult(): 5+3=8
        → currentInput="8", previousValue=8, lastOperator='*'
Step 5: Click 2     → currentInput="2"
Step 6: Click =
        → calculateResult(): 8*2=16
        → currentInput="16"
Display: "16"
```

---

## 5. OPERASI MATEMATIKA

### 5.1 Basic Operations (+, -, *, /)

```cpp
// Dalam calculateResult()
switch(lastOperator) {
    case '+': result = previousValue + currentValue;
    case '-': result = previousValue - currentValue;
    case '*': result = previousValue * currentValue;
    case '/': 
        if(currentValue != 0) 
            result = previousValue / currentValue;
        else
            result = 0;  // Handle division by zero
}

// Convert result back to string untuk display
ostringstream oss;
oss.precision(10);  // 10 significant digits
oss << result;
currentInput = oss.str();

// Remove trailing zeros
if(currentInput has '.') {
    remove trailing zeros after decimal
    if ends with '.', remove it too
}
```

### 5.2 Advanced Operations

#### Square Root
```cpp
double Calculator::squareRoot() {
    double value = stod(currentInput);
    if(value < 0) {
        currentInput = "Error: Negative sqrt";
        return 0;
    }
    result = sqrt(value);  // dari <cmath>
    // ... format dan update display
}
```

#### Square
```cpp
double Calculator::square() {
    double value = stod(currentInput);
    result = value * value;
    // ... format dan update display
}
```

#### Reciprocal (1/x)
```cpp
double Calculator::reciprocal() {
    double value = stod(currentInput);
    if(value == 0) {
        currentInput = "Error: Division by zero";
        return 0;
    }
    result = 1.0 / value;
    // ... format dan update display
}
```

#### Negate (+/-)
```cpp
double Calculator::negate() {
    double value = stod(currentInput);
    result = -value;
    // ... format dan update display
}
```

#### Percent
```cpp
void Calculator::inputPercent() {
    double value = stod(currentInput);
    result = value / 100.0;  // Convert to decimal percent
    // ... format dan update display
}
```

### 5.3 Output Formatting

```cpp
// Precision handling
ostringstream oss;
oss.precision(10);  // 10 significant digits max
oss << result;
string output = oss.str();

// Remove trailing zeros
if(output contains '.') {
    while(last char is '0') {
        remove last char
    }
    if(last char is '.') {
        remove it
    }
}

// Example:
// 8.500000000 → 8.5
// 2.000000000 → 2
// 3.333333333 → 3.333333333 (up to precision)
```

---

## 6. GUI WINDOWS API

### 6.1 Window Creation Process

```cpp
// 1. Define window class
WNDCLASSA wc = {};
wc.lpfnWndProc = WindowProc;  // Callback function
wc.hInstance = hInstance;      // Application instance
wc.lpszClassName = CLASS_NAME;
wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

// 2. Register class
RegisterClassA(&wc);

// 3. Create window (centered on screen)
int x = (screenWidth - windowWidth) / 2;  // Center X
int y = (screenHeight - windowHeight) / 2; // Center Y

HWND hwnd = CreateWindowExA(
    WS_EX_OVERLAPPEDWINDOW,
    CLASS_NAME,
    "Kalkulator - Scientific Calculator",
    WS_OVERLAPPEDWINDOW,
    x, y, 400, 550,  // Width 400, Height 550
    NULL, NULL, hInstance, NULL
);

// 4. Show window
ShowWindow(hwnd, nCmdShow);
UpdateWindow(hwnd);

// 5. Message loop
MSG msg = {};
while(GetMessage(&msg, NULL, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
}
```

### 6.2 Button Layout Grid

```
400px width / 5px spacing / 4 columns = 85px per button

┌─────────────────────────────────────┐ Height 10px
│       Display (370px x 50px)        │
├─────────────────────────────────────┤ Height 10px gap
│  C    │ Back  │   %   │   /    │   │ Row 1
├─────┼────────┼────────┼────────┤   │ Height 50px + 5px
│  7   │   8   │   9   │   *    │   │ Row 2
├─────┼────────┼────────┼────────┤   │ Height 50px + 5px
│  4   │   5   │   6   │   -    │   │ Row 3
├─────┼────────┼────────┼────────┤   │ Height 50px + 5px
│  1   │   2   │   3   │   +    │   │ Row 4
├─────┼────────┼────────┼────────┤   │ Height 50px + 5px
│  0   │   .   │ sqrt  │   =    │   │ Row 5
├─────┼────────┼────────┼────────┤   │ Height 50px + 5px
│ x2   │  1/x  │  +/-  │        │   │ Row 6
└─────┴────────┴────────┴────────┘   │ Height 50px

Total height: 10 + 50 + 10 + (50+5)*6 = 550px
```

### 6.3 Button ID System

```cpp
#define ID_DISPLAY 1001

// Number buttons: 1100-1109
#define ID_BTN_0 1100
#define ID_BTN_1 1101
#define ID_BTN_2 1102
... // etc to ID_BTN_9 1109

// Decimal
#define ID_BTN_DOT 1110

// Operators: 1200-1204
#define ID_BTN_PLUS 1200
#define ID_BTN_MINUS 1201
#define ID_BTN_MULTIPLY 1202
#define ID_BTN_DIVIDE 1203
#define ID_BTN_EQUALS 1204

// Control: 1205-1211
#define ID_BTN_CLEAR 1205
#define ID_BTN_BACKSPACE 1206
#define ID_BTN_SQRT 1207
#define ID_BTN_SQUARE 1208
#define ID_BTN_RECIPROCAL 1209
#define ID_BTN_NEGATE 1210
#define ID_BTN_PERCENT 1211

// Extraction:
int buttonId = LOWORD(wParam);
if(buttonId >= ID_BTN_0 && buttonId <= ID_BTN_9) {
    int digit = buttonId - ID_BTN_0;  // Get 0-9
    calc.inputNumber(std::to_string(digit).c_str());
}
```

### 6.4 Message Handling

```cpp
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch(uMsg) {
        case WM_CREATE:
            // Setup: create display dan buttons
            // Allocate fonts
            break;
        
        case WM_COMMAND:
            // Button clicked
            // Extract ID dan call calculator method
            // Update display
            break;
        
        case WM_DESTROY:
            // Cleanup: delete fonts
            // PostQuitMessage(0)
            break;
        
        default:
            // Default behavior
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}
```

---

## 7. BUILD PROCESS

### 7.1 CMake Configuration

```cmake
cmake_minimum_required(VERSION 3.10.0)
project(KALKULATOR VERSION 1.0.0)

# Set C++ standard ke 17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source files
add_executable(KALKULATOR 
    main.cpp              # GUI + entry point
    src/calculator.cpp    # Logic
)

# Include directories untuk header files
target_include_directories(KALKULATOR PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Link Windows libraries
target_link_libraries(KALKULATOR user32 gdi32)
# - user32: Windows UI API (CreateWindow, SendMessage, dll)
# - gdi32: Graphics Device Interface (CreateFont, dll)

# Hide console window (Windows only)
if(MSVC)
    target_link_options(KALKULATOR PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
endif()
```

### 7.2 Compilation Steps

```bash
# Step 1: Generate build files
cmake -B build -G "Ninja" -DCMAKE_BUILD_TYPE=Release

# Step 2: Compile
cd build
ninja

# Output: KALKULATOR.exe (~300KB)
```

### 7.3 Windows Subsystem

```
/SUBSYSTEM:WINDOWS - Don't create console window
/ENTRY:mainCRTStartup - Use WinMain as entry point instead of main

Without these:
- Console window akan terbuka ketika run .exe

Dengan these:
- Langsung buka GUI window, tidak ada console
```

---

## 8. ERROR HANDLING & EDGE CASES

### 8.1 Division by Zero
```cpp
if(currentValue == 0 && lastOperator == '/') {
    currentInput = "Error: Division by zero";
    lastOperator = '\0';
    return;
}
```

### 8.2 Negative Square Root
```cpp
double value = stod(currentInput);
if(value < 0) {
    currentInput = "Error: Negative sqrt";
    return 0;
}
```

### 8.3 Multiple Decimal Points
```cpp
void Calculator::inputDecimal() {
    if(currentInput.find('.') == std::string::npos) {
        // No decimal point found, add it
        currentInput += ".";
    }
    // Else: already has decimal, ignore
}
```

### 8.4 Multiple Leading Zeros
```cpp
void Calculator::inputNumber(const char* digit) {
    if(newNumber) {
        currentInput = digit;
    } else if(currentInput == "0" && digit[0] != '0') {
        currentInput = digit;  // Replace the 0
    } else if(currentInput != "0") {
        currentInput += digit;  // Append
    }
    // Else: avoid 00, 000, etc.
}
```

### 8.5 Input Parsing
```cpp
try {
    double value = stod(currentInput);
    // ... process
} catch(...) {
    currentInput = "Error";
    return;
}
```

---

## 9. PERFORMANCE CONSIDERATIONS

### 9.1 Memory Usage
- No memory leaks: Objects destructed properly
- String operations: std::string self-manages
- Fonts: DeleteObject called on cleanup

### 9.2 Execution Speed
- Direct Windows API calls: Very fast
- No network/disk operations
- Simple state machine: O(1) operations
- Minimal string operations

### 9.3 Resource Cleanup
```cpp
case WM_DESTROY:
    DeleteObject(hFont);           // Release font resource
    DeleteObject(hDisplayFont);    // Release display font
    PostQuitMessage(0);            // Exit program
```

---

## 10. EXTENSION POINTS

Untuk menambah fitur, dapat modify:

1. **src/calculator.h & .cpp**
   - Add method: `double logarithm()`
   - Add method: `double power(double exponent)`
   - Add state untuk history

2. **main.cpp**
   - Add button: `#define ID_BTN_LOG 1212`
   - Add button creation di CreateButtons()
   - Add case di WM_COMMAND

3. **CMakeLists.txt**
   - No changes needed if using internal libraries

---

## 11. TESTING SUGGESTIONS

```
Test Cases:
1. Basic: 5 + 3 = ? (Expected: 8)
2. Chain: 10 - 2 * 3 = ? (Expected: 24)
3. Decimal: 1.5 + 2.5 = ? (Expected: 4)
4. Error: 5 / 0 = ? (Expected: Error message)
5. Advanced: sqrt(16) = ? (Expected: 4)
6. Advanced: 5^2 = ? (Expected: 25)
7. Advanced: 1/4 = ? (Expected: 0.25)
8. Advanced: -5 * -3 = ? (Expected: 15)
9. Backspace: 123 Back Back → ? (Expected: 1)
10. Clear: 5 + 3 Clear → ? (Expected: 0)
```

---

## Ringkasan

Kalkulator ini adalah demonstrasi lengkap:
- **GUI Programming**: Windows API fundamentals
- **State Management**: Proper encapsulation dan design
- **Math Operations**: Precision dan error handling
- **Modern C++**: STL usage, standards compliance
- **Build System**: CMake best practices
- **Clean Code**: Modular, maintainable architecture
