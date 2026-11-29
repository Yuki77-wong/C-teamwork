// 成员B：统计分析。前提：A模块保证成绩是[0,100]内的有效数字。
#include "functions.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

void countLevels(const double scores[], int count, int levels[LEVELS]) {
    // 每次重新统计，先清零，避免重复累加。
    for (int i = 0; i < LEVELS; i++) {
        levels[i] = 0;
    }
    for (int i = 0; i < count; i++) {
        if (scores[i] < 60) levels[0]++;
        else if (scores[i] < 70) levels[1]++;
        else if (scores[i] < 80) levels[2]++;
        else if (scores[i] < 90) levels[3]++;
        else levels[4]++;
    }
}

void showLevels(const double scores[], int count) {
    if (count == 0) {
        std::cout << "暂无学生数据。\n";
        return;
    }
    int levels[LEVELS];
    countLevels(scores, count, levels);
    const char labels[LEVELS][20] = {
        "[0,60)", "[60,70)", "[70,80)", "[80,90)", "[90,100]"
    };
    std::cout << "分数段人数（每个*代表1人）：\n";
    for (int i = 0; i < LEVELS; i++) {
        std::cout << labels[i] << "  " << levels[i] << "人  ";
        for (int j = 0; j < levels[i]; j++) {
            std::cout << '*';
        }
        std::cout << '\n';
    }
}

double getSum(const double scores[], int count) {
    double sum = 0;
    for (int i = 0; i < count; i++) {
        sum += scores[i];
    }
    return sum;
}

double getAverage(const double scores[], int count) {
    if (count <= 0) throw std::logic_error("没有数据，不能计算平均分");
    return getSum(scores, count) / count;
}

double getMax(const double scores[], int count) {
    if (count <= 0) throw std::logic_error("没有数据，不能计算最高分");
    double maxScore = scores[0];
    for (int i = 1; i < count; i++) {
        if (scores[i] > maxScore) maxScore = scores[i];
    }
    return maxScore;
}

double getMin(const double scores[], int count) {
    if (count <= 0) throw std::logic_error("没有数据，不能计算最低分");
    double minScore = scores[0];
    for (int i = 1; i < count; i++) {
        if (scores[i] < minScore) minScore = scores[i];
    }
    return minScore;
}

double getVariance(const double scores[], int count) {
    if (count <= 0) throw std::logic_error("没有数据，不能计算方差");
    double average = getAverage(scores, count);
    double sum = 0;
    for (int i = 0; i < count; i++) {
        double difference = scores[i] - average;
        sum += difference * difference;
    }
    // 本作业要求除以n，不是n-1。
    return sum / count;
}

void showAverage(const double scores[], int count) {
    if (count == 0) {
        std::cout << "暂无学生数据。\n";
        return;
    }
    // 保存并恢复输出格式，避免影响菜单和A模块的输出。
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2)
              << "平均分：" << getAverage(scores, count) << '\n';
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

void showReport(const int ids[], const char names[][20], const double scores[], int count) {
    if (count == 0) {
        std::cout << "暂无学生数据。\n";
        return;
    }
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n========== 班级成绩分析报告 ==========\n";
    std::cout << "总人数：" << count << '\n';
    std::cout << "最高分：" << getMax(scores, count) << '\n';
    std::cout << "最低分：" << getMin(scores, count) << '\n';
    std::cout << "平均分：" << getAverage(scores, count) << '\n';
    std::cout << "方差：" << getVariance(scores, count) << '\n';
    showLevels(scores, count);

    int passCount = 0;
    int excellentCount = 0;
    for (int i = 0; i < count; i++) {
        if (scores[i] >= 60) passCount++;
        if (scores[i] >= 90) excellentCount++;
    }
    // 用100.0保证进行小数计算，不发生整数除法截断。
    double passRate = passCount * 100.0 / count;
    double excellentRate = excellentCount * 100.0 / count;
    std::cout << "特色统计一 及格率：" << passRate << "%\n";
    std::cout << "特色统计二 优秀率：" << excellentRate << "%\n";

    // 输出未及格学生，方便根据报告定位记录。
    std::cout << "未及格学生：\n";
    if (passCount == count) {
        std::cout << "无，全员及格。\n";
    } else {
        for (int i = 0; i < count; i++) {
            if (scores[i] < 60) {
                showStudent(ids, names, scores, count, i);
            }
        }
    }
    // 这是小组自定的简单评价规则，可按实际需求修改阈值。
    if (passRate >= 90) {
        std::cout << "分析：大部分学生已及格，可进一步提高优秀率。\n";
    } else {
        std::cout << "分析：建议关注未及格学生，加强基础练习。\n";
    }
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}
