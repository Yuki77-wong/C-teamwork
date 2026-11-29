// 成员B：三个冒泡排序。每次交换都要同时交换学号、姓名和成绩。
#include "functions.h"
#include <iostream>
#include <cstring>
#include <stdexcept>

void swapStudent(int ids[], char names[][20], double scores[], int count, int i, int j) {
    if (i < 0 || i >= count || j < 0 || j >= count) {
        throw std::logic_error("交换下标无效");
    }
    int tempId = ids[i];
    ids[i] = ids[j];
    ids[j] = tempId;

    // 字符数组不能直接用等号赋值，要用strcpy复制。
    char tempName[20];
    std::strcpy(tempName, names[i]);
    std::strcpy(names[i], names[j]);
    std::strcpy(names[j], tempName);

    double tempScore = scores[i];
    scores[i] = scores[j];
    scores[j] = tempScore;
}

void sortByScore(int ids[], char names[][20], double scores[], int count) {
    if (count == 0) {
        std::cout << "暂无学生数据。\n";
        return;
    }
    // 外层控制轮数，内层比较相邻两人。分数小的放到后面。
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (scores[j] < scores[j + 1]) {
                swapStudent(ids, names, scores, count, j, j + 1);
            }
        }
    }
    std::cout << "按成绩从高到低排序：\n";
    for (int i = 0; i < count; i++) {
        showStudent(ids, names, scores, count, i);
    }
}

void sortByName(int ids[], char names[][20], double scores[], int count) {
    if (count == 0) {
        std::cout << "暂无学生数据。\n";
        return;
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            // strcmp返回正数，表示前一个姓名的字典序更大，需要交换。
            // 中文姓名按编码比较，不保证是拼音顺序。
            if (std::strcmp(names[j], names[j + 1]) > 0) {
                swapStudent(ids, names, scores, count, j, j + 1);
            }
        }
    }
    std::cout << "按姓名字典序排序：\n";
    for (int i = 0; i < count; i++) {
        showStudent(ids, names, scores, count, i);
    }
}

void sortById(int ids[], char names[][20], double scores[], int count) {
    if (count == 0) {
        std::cout << "暂无学生数据。\n";
        return;
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (ids[j] > ids[j + 1]) {
                swapStudent(ids, names, scores, count, j, j + 1);
            }
        }
    }
    std::cout << "按学号从小到大排序：\n";
    for (int i = 0; i < count; i++) {
        showStudent(ids, names, scores, count, i);
    }
}
