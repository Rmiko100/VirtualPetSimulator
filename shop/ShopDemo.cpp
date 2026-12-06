#include "Shop.h"
#include <algorithm>
#include <cstdio>
#include <fcntl.h>
#include <io.h>

int main() {
    _setmode(_fileno(stdin), _isatty(_fileno(stdin)) ? _O_U16TEXT : _O_U8TEXT);
    _setmode(_fileno(stdout), _isatty(_fileno(stdout)) ? _O_U16TEXT : _O_U8TEXT);

    Shop shop;
    int fullness = 50;
    std::wstring choice, message;
    while (true) {
        std::wcout << L"\n===== 食物商店演示 =====\n金币：" << shop.balance()
                   << L"  饱食度：" << fullness << L"/100\n";
        if (!message.empty()) std::wcout << message << L'\n';
        std::wcout << L"1. 购买食物    2. 从背包喂食    0. 退出\n请输入编号：";
        if (!std::getline(std::wcin, choice)) break;
        const wchar_t* spaces = L" \t\r\u3000";
        choice.erase(0, choice.find_first_not_of(spaces));
        if (!choice.empty()) choice.erase(choice.find_last_not_of(spaces) + 1);
        if (choice == L"0") break;
        if (choice == L"1") {
            message = shop.buyFood();
        } else if (choice == L"2") {
            int points = shop.takeFood(fullness == 100, message);
            fullness = std::min(100, fullness + points);
        } else {
            message = L"请输入 1、2 或 0。";
        }
    }
    return 0;
}
