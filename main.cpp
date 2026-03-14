#include <windows.h>
#include <iostream>
#include <vector>
#include <string>

void SimulateDeletion() {
    HWND hwnd = GetConsoleWindow();
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    ShowWindow(hwnd, SW_SHOW);
    SetForegroundWindow(hwnd);
    keybd_event(VK_MENU, 0x38, 0, 0);
    keybd_event(VK_RETURN, 0x1c, 0, 0);
    keybd_event(VK_RETURN, 0x1c, KEYEVENTF_KEYUP, 0);
    keybd_event(VK_MENU, 0x38, KEYEVENTF_KEYUP, 0);

    Sleep(500);
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 0;
    cfi.dwFontSize.Y = 22;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_BOLD;
    lstrcpyW(cfi.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(hConsole, FALSE, &cfi);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

    system("cls");
    SetConsoleTextAttribute(hConsole, 12);
    std::cout << "[WARNING] Initiated forced deletion procedure...\n";
    Sleep(1500);

    std::vector<std::string> fakeFiles = {
        "kernel32.dll", "ntoskrnl.exe", "hal.dll", "cmd.exe",
        "explorer.exe", "svchost.exe", "winlogon.exe", "bootmgr",
        "ntdll.dll", "advapi32.dll", "user32.dll", "system.ini"
    };

    for (int i = 0; i < 40; ++i) {
        const std::string& file = fakeFiles[rand() % fakeFiles.size()];
        std::cout << R"(Deleting: C:\Windows\System32\)" << file << " ... [OK]" << std::endl;
        Sleep(20 + (rand() % 100));
    }

    std::cout << "\n[CRITICAL ERROR] System kernel corrupted.\n";
    Beep(750, 1000);
    std::cout << "System halt in 3... 2... 1...\n";
    Sleep(3000);
    system("shutdown /s /t 2 /c \"CRITICAL KERNEL FAILURE\"");
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    HWND hwnd = GetConsoleWindow();
    ShowWindow(hwnd, SW_HIDE);

    int userChoice = MessageBoxW(
        nullptr,
        L"Добрий день! Я тупінький вірус. Але через відсутність глибоких знань мого автора, я, на жаль, не можу завдати шкоди вашому ПК. \n"
        "Будь ласка, благаю Вас видалити декілька важливих файлів самостійно та відправити мене своїм знайомим. \nДякую за вашу співпрацю! З найкращими побажаннями, тупінький вірус.",
        L"Увага! Вірус!",
        MB_YESNOCANCEL | MB_ICONQUESTION
    );

    switch (userChoice) {
        case IDYES:
            MessageBoxW(nullptr, L"Ми вип'ємо за ваше здоров'я і поставимо свічку за ваше здоров'я!", L"Щиро дякую!", MB_OK);
            break;

        case IDNO:
            MessageBoxW(nullptr, L"Розуміємо, вибачте за витрачений час!", L"Нам прикро це чути!", MB_OK);
            SimulateDeletion();
            break;

        case IDCANCEL:
            MessageBoxW(nullptr, L"Сподіваємось ви повернетесь до нас!", L"Ой", MB_OK);
            break;
        default: break;
    }

    return 0;
}