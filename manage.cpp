// A负责：增删改查、输入校验、交互确认与三数组一致性。
// 所有操作在输入非法或用户取消时都不修改数组和 count。
#include "functions.h"

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

// 读取一整行；EOF 时返回 false。去掉 Windows 行尾的 '\r'。
bool readLine(std::string& line) {
    if (!std::getline(std::cin, line)) return false;
    if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
    return true;
}

std::string trim(const std::string& text) {
    const std::string::size_type first = text.find_first_not_of(" \t");
    if (first == std::string::npos) return std::string();
    const std::string::size_type last = text.find_last_not_of(" \t");
    return text.substr(first, last - first + 1);
}

bool isAllDigits(const std::string& text) {
    if (text.empty()) return false;
    for (std::string::size_type i = 0; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') return false;
    }
    return true;
}

// 学号：仅十进制数字、必须为正数、不得超过 int 范围。
bool parseId(const std::string& text, int& id) {
    const std::string value = trim(text);
    if (!isAllDigits(value)) return false;
    long long number = 0;
    for (std::string::size_type i = 0; i < value.size(); ++i) {
        number = number * 10 + (value[i] - '0');
        if (number > 2147483647LL) return false;
    }
    if (number <= 0) return false;
    id = static_cast<int>(number);
    return true;
}

// 菜单子选项：整行必须为不超过 maxValue 的纯数字。
bool parseSmallChoice(const std::string& text, int& value, int maxValue) {
    const std::string numberText = trim(text);
    if (!isAllDigits(numberText)) return false;
    int number = 0;
    for (std::string::size_type i = 0; i < numberText.size(); ++i) {
        number = number * 10 + (numberText[i] - '0');
        if (number > maxValue) return false;
    }
    value = number;
    return true;
}

// 成绩：严格十进制（可含一个小数点），拒绝字母、指数、NaN、inf、
// 混合输入（如 "80abc"）、越界及含符号的写法；只接受 [0,100]。
bool parseScore(const std::string& text, double& score) {
    const std::string value = trim(text);
    if (value.empty()) return false;
    bool hasDigit = false;
    bool hasDot = false;
    for (std::string::size_type i = 0; i < value.size(); ++i) {
        const char c = value[i];
        if (c >= '0' && c <= '9') {
            hasDigit = true;
        } else if (c == '.' && !hasDot) {
            hasDot = true;
        } else {
            return false;
        }
    }
    if (!hasDigit) return false;

    errno = 0;
    char* end = nullptr;
    const double parsed = std::strtod(value.c_str(), &end);
    if (end != value.c_str() + value.size()) return false;
    if (errno == ERANGE || !std::isfinite(parsed)) return false;
    if (parsed < 0.0 || parsed > 100.0) return false;
    score = parsed;
    return true;
}

// 校验 UTF-8 合法性：拒绝截断的多字节序列、过长编码和代理项，
// 避免把半个汉字复制进 names 后显示乱码。
bool isValidUtf8(const std::string& text) {
    std::string::size_type i = 0;
    while (i < text.size()) {
        const unsigned char lead = static_cast<unsigned char>(text[i]);
        int extra = 0;
        unsigned int code = 0;
        unsigned int minimum = 0;
        if (lead < 0x80) {
            if (lead < 0x20 || lead == 0x7F) return false;  // 控制字符
            ++i;
            continue;
        } else if ((lead & 0xE0) == 0xC0) {
            extra = 1;
            code = lead & 0x1Fu;
            minimum = 0x80u;
        } else if ((lead & 0xF0) == 0xE0) {
            extra = 2;
            code = lead & 0x0Fu;
            minimum = 0x800u;
        } else if ((lead & 0xF8) == 0xF0) {
            extra = 3;
            code = lead & 0x07u;
            minimum = 0x10000u;
        } else {
            return false;
        }
        if (i + static_cast<std::string::size_type>(extra) >= text.size()) return false;
        for (int k = 1; k <= extra; ++k) {
            const unsigned char next =
                static_cast<unsigned char>(text[i + static_cast<std::string::size_type>(k)]);
            if ((next & 0xC0) != 0x80) return false;
            code = (code << 6) | (next & 0x3Fu);
        }
        if (code < minimum || code > 0x10FFFFu) return false;
        if (code >= 0xD800u && code <= 0xDFFFu) return false;
        i += static_cast<std::string::size_type>(extra + 1);
    }
    return true;
}

// 姓名：去掉首尾空白后非空、最多 19 字节（保留 '\0' 位置）、UTF-8 完整。
bool parseName(const std::string& text, std::string& name) {
    const std::string value = trim(text);
    if (value.empty()) return false;
    if (value.size() > static_cast<std::string::size_type>(NAME_LEN - 1)) return false;
    if (value.find('\0') != std::string::npos) return false;
    if (!isValidUtf8(value)) return false;
    name = value;
    return true;
}

bool promptId(int& id) {
    while (true) {
        std::cout << "学号(正整数，直接回车取消): ";
        std::string line;
        if (!readLine(line)) {
            std::cout << "\n输入结束，操作取消。\n";
            return false;
        }
        if (trim(line).empty()) {
            std::cout << "已取消。\n";
            return false;
        }
        if (!parseId(line, id)) {
            std::cout << "学号无效：请输入正整数（例如 1001）。\n";
            continue;
        }
        return true;
    }
}

bool promptName(std::string& name) {
    while (true) {
        std::cout << "姓名(1-19字节，中文按UTF-8字节计，直接回车取消): ";
        std::string line;
        if (!readLine(line)) {
            std::cout << "\n输入结束，操作取消。\n";
            return false;
        }
        if (trim(line).empty()) {
            std::cout << "已取消。\n";
            return false;
        }
        if (!parseName(line, name)) {
            std::cout << "姓名无效：不能为空，最多 19 字节且必须是完整字符。\n";
            continue;
        }
        return true;
    }
}

bool promptScore(const char* label, double& score) {
    while (true) {
        std::cout << label;
        std::string line;
        if (!readLine(line)) {
            std::cout << "\n输入结束，操作取消。\n";
            return false;
        }
        if (trim(line).empty()) {
            std::cout << "已取消。\n";
            return false;
        }
        if (!parseScore(line, score)) {
            std::cout << "成绩无效：请输入 0-100 之间的数字（可含小数）。\n";
            continue;
        }
        return true;
    }
}

// 只把 y/Y/yes 视为确认，其余（含空行、EOF）均视为取消。
bool confirm(const char* prompt) {
    std::cout << prompt;
    std::string line;
    if (!readLine(line)) {
        std::cout << "\n输入结束，操作取消。\n";
        return false;
    }
    const std::string answer = trim(line);
    return answer == "y" || answer == "Y" || answer == "yes" || answer == "YES" || answer == "Yes";
}

int countMatchesByName(const char names[][20], int count, const char name[]) {
    int matches = 0;
    for (int i = 0; i < count; ++i) {
        if (std::strcmp(names[i], name) == 0) ++matches;
    }
    return matches;
}

void showAllByName(const int ids[], const char names[][20], const double scores[], int count,
                   const char name[]) {
    for (int i = 0; i < count; ++i) {
        if (std::strcmp(names[i], name) == 0) {
            std::cout << "  [" << (i + 1) << "] ";
            showStudent(ids, names, scores, count, i);
        }
    }
}

// 交互式选择“按学号/按姓名/取消”。
bool promptLookupMode(const char* action, int& mode) {
    while (true) {
        std::cout << action << "方式：1 按学号  2 按姓名  0 取消：";
        std::string line;
        if (!readLine(line)) {
            std::cout << "\n输入结束，操作取消。\n";
            return false;
        }
        int value = 0;
        if (!parseSmallChoice(line, value, 2)) {
            std::cout << "请输入 0、1 或 2。\n";
            continue;
        }
        if (value == 0) {
            std::cout << "已取消。\n";
            return false;
        }
        mode = value;
        return true;
    }
}

// 取得待修改/删除记录的下标。姓名重名时列出候选并要求改用学号，
// 避免只按姓名误改或误删。
bool resolveTarget(const int ids[], const char names[][20], const double scores[], int count,
                   const char* action, int& idx) {
    int mode = 0;
    if (!promptLookupMode(action, mode)) return false;

    if (mode == 1) {
        int id = 0;
        if (!promptId(id)) return false;
        const int found = findById(ids, count, id);
        if (found < 0) {
            std::cout << "未找到学号 " << id << " 的记录。\n";
            return false;
        }
        idx = found;
        return true;
    }

    std::string name;
    if (!promptName(name)) return false;
    const int matches = countMatchesByName(names, count, name.c_str());
    if (matches == 0) {
        std::cout << "未找到姓名为“" << name << "”的记录。\n";
        return false;
    }
    if (matches == 1) {
        idx = findByName(names, count, name.c_str());
        return true;
    }

    std::cout << "存在 " << matches << " 条同名记录，姓名无法唯一确定，请改用学号：\n";
    showAllByName(ids, names, scores, count, name.c_str());
    int id = 0;
    if (!promptId(id)) return false;
    const int found = findById(ids, count, id);
    if (found < 0) {
        std::cout << "未找到学号 " << id << " 的记录。\n";
        return false;
    }
    idx = found;
    return true;
}

std::string formatScore(double score) {
    std::ostringstream text;
    text << std::fixed << std::setprecision(2) << score;
    return text.str();
}

}  // namespace

int findById(const int ids[], int count, int id) {
    for (int i = 0; i < count; ++i) {
        if (ids[i] == id) return i;
    }
    return -1;
}

int findByName(const char names[][20], int count, const char name[]) {
    for (int i = 0; i < count; ++i) {
        if (std::strcmp(names[i], name) == 0) return i;
    }
    return -1;
}

void showStudent(const int ids[], const char names[][20], const double scores[], int count,
                 int idx) {
    if (idx < 0 || idx >= count) {
        std::cout << "无效下标。\n";
        return;
    }
    const std::ios::fmtflags oldFlags = std::cout.flags();
    const std::streamsize oldPrecision = std::cout.precision();
    std::cout << "学号 " << ids[idx] << " | 姓名 " << names[idx] << " | 成绩 "
              << std::fixed << std::setprecision(2) << scores[idx];
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
    std::cout << '\n';
}

void addStudent(int ids[], char names[][20], double scores[], int& count) {
    if (count >= MAXN) {
        std::cout << "人数已达上限 " << MAXN << " 人，无法继续添加。\n";
        return;
    }

    int id = 0;
    while (true) {
        if (!promptId(id)) return;
        const int existing = findById(ids, count, id);
        if (existing >= 0) {
            std::cout << "学号 " << id << " 已存在（第 " << (existing + 1)
                      << " 条），请更换学号。\n";
            continue;
        }
        break;
    }

    std::string name;
    if (!promptName(name)) return;

    double score = 0.0;
    if (!promptScore("成绩(0-100，直接回车取消): ", score)) return;

    // 全部校验通过后才写入，保证失败或取消时数组和 count 不变。
    ids[count] = id;
    std::memset(names[count], 0, NAME_LEN);
    std::memcpy(names[count], name.c_str(), name.size() + 1);
    scores[count] = score;
    ++count;

    std::cout << "添加成功，当前共 " << count << " 人。\n";
    showStudent(ids, names, scores, count, count - 1);
}

void queryStudent(const int ids[], const char names[][20], const double scores[], int count) {
    if (count <= 0) {
        std::cout << "暂无学生记录，无法查询。\n";
        return;
    }

    int mode = 0;
    if (!promptLookupMode("查询", mode)) return;

    if (mode == 1) {
        int id = 0;
        if (!promptId(id)) return;
        const int idx = findById(ids, count, id);
        if (idx < 0) {
            std::cout << "未找到学号 " << id << " 的记录。\n";
            return;
        }
        showStudent(ids, names, scores, count, idx);
        return;
    }

    std::string name;
    if (!promptName(name)) return;
    const int matches = countMatchesByName(names, count, name.c_str());
    if (matches == 0) {
        std::cout << "未找到姓名为“" << name << "”的记录。\n";
        return;
    }
    if (matches == 1) {
        showStudent(ids, names, scores, count, findByName(names, count, name.c_str()));
        return;
    }
    std::cout << "共有 " << matches << " 条同名记录，findByName 返回首个匹配，全部如下：\n";
    showAllByName(ids, names, scores, count, name.c_str());
    std::cout << "修改或删除同名记录请使用学号定位。\n";
}

int removeAt(int idx, int ids[], char names[][20], double scores[], int& count) {
    if (count <= 0 || idx < 0 || idx >= count) return 0;
    for (int i = idx; i < count - 1; ++i) {
        ids[i] = ids[i + 1];
        std::memcpy(names[i], names[i + 1], NAME_LEN);
        scores[i] = scores[i + 1];
    }
    --count;
    ids[count] = 0;
    std::memset(names[count], 0, NAME_LEN);
    scores[count] = 0.0;
    return 1;
}

void deleteStudent(int ids[], char names[][20], double scores[], int& count) {
    if (count <= 0) {
        std::cout << "暂无学生记录，无法删除。\n";
        return;
    }

    int idx = -1;
    if (!resolveTarget(ids, names, scores, count, "删除", idx)) return;

    std::cout << "待删除记录：\n";
    showStudent(ids, names, scores, count, idx);
    if (!confirm("确认删除该记录？(y/N): ")) {
        std::cout << "已取消，数据未修改。\n";
        return;
    }
    if (!removeAt(idx, ids, names, scores, count)) {
        std::cout << "删除失败：记录已变化，请重新操作。\n";
        return;
    }
    std::cout << "删除成功，当前共 " << count << " 人。\n";
}

void modifyStudent(int ids[], char names[][20], double scores[], int count) {
    if (count <= 0) {
        std::cout << "暂无学生记录，无法修改。\n";
        return;
    }

    int idx = -1;
    if (!resolveTarget(ids, names, scores, count, "修改", idx)) return;

    std::cout << "原记录：\n";
    showStudent(ids, names, scores, count, idx);

    double newScore = 0.0;
    if (!promptScore("新成绩(0-100，直接回车取消): ", newScore)) return;

    const double oldScore = scores[idx];
    std::ostringstream question;
    question << "确认将学号 " << ids[idx] << "（" << names[idx] << "）的成绩由 "
             << formatScore(oldScore) << " 改为 " << formatScore(newScore) << "？(y/N): ";
    if (!confirm(question.str().c_str())) {
        std::cout << "已取消，数据未修改。\n";
        return;
    }

    scores[idx] = newScore;
    std::cout << "修改成功，当前共 " << count << " 人。\n";
    showStudent(ids, names, scores, count, idx);
}
