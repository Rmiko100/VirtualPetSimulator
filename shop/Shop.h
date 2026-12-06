#pragma once

#include <iostream>
#include <sstream>
#include <string>

class Shop {
    // 每种食物同时记录售价、恢复量和玩家持有的份数。
    struct Food {
        std::wstring name;
        int price;
        int points;
        int count;
    };
    Food foods[3] = {
        {L"肉干", 15, 20, 0},
        {L"饼干",  5, 10, 0},
        {L"虾仁", 10, 15, 0}
    };
    int coins = 30;

    // 返回商品编号 1～3。输入 0 或遇到输入结束时返回 0。
    int choose(const wchar_t* title) const {
        std::wcout << L'\n' << title << L"（余额：" << coins << L" 金币）\n";
        for (int i = 0; i < 3; ++i) {
            const Food& food = foods[i];
            std::wcout << i + 1 << L". " << food.name << L"  " << food.price
                       << L" 金币  饱食度 +" << food.points
                       << L"  背包：" << food.count << L" 份\n";
        }
        std::wcout << L"0. 返回\n请输入编号：";
        std::wstring line;
        while (std::getline(std::wcin, line)) {
            std::wistringstream input(line);
            int number;
            wchar_t extra;
            if (input >> number && !(input >> extra) && number >= 0 && number <= 3)
                return number;
            std::wcout << L"请输入 0 至 3 之间的一个编号：";
        }
        return 0;
    }

public:
    int balance() const { return coins; }

    std::wstring buyFood() {
        int number = choose(L"食物商店");
        if (number == 0) return L"已返回。";
        Food& food = foods[number - 1];
        if (coins < food.price) return L"金币不足。";
        coins -= food.price;
        ++food.count;
        return L"已购买一份" + food.name + L"，已放入背包。";
    }

    // 取出一份食物，返回它恢复的饱食度。返回 0 表示背包没有变化。
    int takeFood(bool petIsFull, std::wstring& message) {
        if (petIsFull) {
            message = L"宠物已经吃饱了。";
            return 0;
        }
        int number = choose(L"选择要喂的食物");
        if (number == 0) {
            message = L"已返回。";
            return 0;
        }
        Food& food = foods[number - 1];
        if (food.count == 0) {
            message = L"背包里没有" + food.name + L"，可以先去商店购买。";
            return 0;
        }
        --food.count;
        message = L"已喂一份" + food.name + L"。";
        return food.points;
    }
};
