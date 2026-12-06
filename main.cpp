#include <algorithm>
#include <fcntl.h>
#include <io.h>
#include <iostream>
#include <string>
#define NOMINMAX
#include <windows.h>

class Pet {
    std::wstring name;
    std::wstring type;
    int fullness = 50;
    int happiness = 50;

public:
    Pet(const std::wstring& petName, const std::wstring& petType)
        : name(petName), type(petType) {}

    void feed() { fullness = std::min(100, fullness + 10); }
    void play() { happiness = std::min(100, happiness + 10); }

    void show() const {
        std::wcout << L"===== " << name << L"（" << type << L"）=====\n"
                   << L"饱食度：" << fullness << L"/100\n"
                   << L"快乐值：" << happiness << L"/100\n\n";
    }
};

// 整行读取，让名字可以包含空格。遇到输入结束时退出程序。
bool readLine(std::wstring& text) {
    if (!std::getline(std::wcin, text)) return false;
    const wchar_t* spaces = L" \t\r\u3000";
    text.erase(0, text.find_first_not_of(spaces));
    if (!text.empty()) text.erase(text.find_last_not_of(spaces) + 1);
    return true;
}

int main() {
    // Windows 控制台使用宽字符，可以直接输入和显示中文。
    _setmode(_fileno(stdin), _isatty(_fileno(stdin)) ? _O_U16TEXT : _O_U8TEXT);
    _setmode(_fileno(stdout), _isatty(_fileno(stdout)) ? _O_U16TEXT : _O_U8TEXT);
    const std::wstring types[] = {L"小狗", L"小猫", L"鹦鹉"};
    std::wstring choice, name;
    std::wcout << L"选择宠物\n1. 小狗\n2. 小猫\n3. 鹦鹉\n请输入编号：";
    while (readLine(choice) && choice != L"1" && choice != L"2" && choice != L"3") {
        std::wcout << L"请输入 1、2 或 3：";
    }
    if (!std::wcin) return 0;
    const std::wstring type = types[choice[0] - L'1'];

    std::wcout << L"给" << type << L"起个名字：";
    while (readLine(name) && name.empty()) std::wcout << L"名字不能为空，请重新输入：";
    if (!std::wcin) return 0;

    Pet pet(name, type);
    HANDLE screen = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    const bool canRefresh = GetConsoleMode(screen, &mode) &&
        SetConsoleMode(screen, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    std::wstring message;
    while (true) {
        // 将光标移回左上角，重新显示同一块状态面板。
        if (canRefresh) std::wcout << L"\x1b[H\x1b[2J";
        pet.show();
        if (!message.empty()) std::wcout << message << L'\n';
        std::wcout << L"1. 喂食    2. 玩耍    0. 退出\n请输入编号：";
        if (!readLine(choice) || choice == L"0") break;

        if (choice == L"1") {
            pet.feed();
            message = L"已喂食。";
        } else if (choice == L"2") {
            pet.play();
            message = L"陪宠物玩了一会儿。";
        } else {
            message = L"请输入 1、2 或 0。";
        }
    }
    std::wcout << L"再见！\n";
    if (canRefresh) SetConsoleMode(screen, mode);
    return 0;
}
