// A负责：菜单、整行输入校验、异常兜底与最终整合。
// 业务实现见 manage.cpp；排序与统计见 sort.cpp、statistics.cpp。
#include "functions.h"

#include <iostream>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

// 读取一整行。遇到 EOF 或流错误返回 false；去掉 Windows 行尾的 '\r'。
bool readLine(std::string& line) {
    if (!std::getline(std::cin, line)) return false;
    if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
    return true;
}

// 严格解析菜单编号：要求整行（允许首尾空格/制表符）只有十进制数字。
// 拒绝 "1abc"、"1.5"、"-1"、空行等混合或非法输入；范围由调用方判断。
bool parseMenuChoice(const std::string& line, int& choice) {
    const std::string::size_type first = line.find_first_not_of(" \t");
    if (first == std::string::npos) return false;
    const std::string::size_type last = line.find_last_not_of(" \t");
    int value = 0;
    for (std::string::size_type i = first; i <= last; ++i) {
        if (line[i] < '0' || line[i] > '9') return false;
        value = value * 10 + (line[i] - '0');
        if (value > 999) return false;  // 拒绝超长数字，避免溢出
    }
    choice = value;
    return true;
}

// Windows 控制台默认代码页为 GBK，而源码与输出均为 UTF-8；
// 切换为 UTF-8 避免中文乱码。输入输出被重定向时该调用无副作用。
void enableUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

}  // namespace

void showMenu() {
    std::cout << "\n========== 学生成绩管理系统 ==========\n"
              << "   1 添加学生        2 查询学生\n"
              << "   3 删除学生        4 修改成绩\n"
              << "   5 按成绩排序      6 按姓名排序\n"
              << "   7 按学号排序      8 分段统计\n"
              << "   9 平均分         10 分析报告\n"
              << "   0 退出\n"
              << "请选择(0-10): ";
}

int main() {
    enableUtf8Console();

    int ids[MAXN] = {};
    char names[MAXN][NAME_LEN] = {};
    double scores[MAXN] = {};
    int count = 0;
    bool running = true;

    while (running) {
        // 子功能内部遇到 EOF 时不再重复打印菜单，直接结束。
        if (std::cin.eof()) break;

        showMenu();
        std::string line;
        if (!readLine(line)) break;

        int choice = -1;
        if (!parseMenuChoice(line, choice)) {
            std::cout << "输入无效：请输入 0-10 的整数菜单编号。\n";
            continue;
        }

        try {
            switch (choice) {
                case 0: running = false; break;
                case 1: addStudent(ids, names, scores, count); break;
                case 2: queryStudent(ids, names, scores, count); break;
                case 3: deleteStudent(ids, names, scores, count); break;
                case 4: modifyStudent(ids, names, scores, count); break;
                case 5: sortByScore(ids, names, scores, count); break;
                case 6: sortByName(ids, names, scores, count); break;
                case 7: sortById(ids, names, scores, count); break;
                case 8: showLevels(scores, count); break;
                case 9: showAverage(scores, count); break;
                case 10: showReport(ids, names, scores, count); break;
                default: std::cout << "无此菜单项：请输入 0-10。\n";
            }
        } catch (const std::logic_error& e) {
            std::cout << e.what() << '\n';
        } catch (const std::exception& e) {
            std::cout << "发生错误：" << e.what() << '\n';
        }
    }

    std::cout << "\n已退出。\n";
    return 0;
}
