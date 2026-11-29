#ifndef FUNCTIONS_H
#define FUNCTIONS_H

constexpr int MAXN = 50;
constexpr int NAME_LEN = 20;
constexpr int LEVELS = 5;
// count: 有效记录数 [0,MAXN]；同一下标的三个元素必须属于同一人。
// names 每行最多19字节加终止符；UTF-8汉字不是每字1字节。
void showMenu();
void showStudent(const int ids[], const char names[][20], const double scores[], int count, int idx);
void addStudent(int ids[], char names[][20], double scores[], int& count);
// 查询无交互；返回首个匹配下标，未找到返回-1。重名修改/删除须用学号确认。
int findById(const int ids[], int count, int id);
int findByName(const char names[][20], int count, const char name[]);
void queryStudent(const int ids[], const char names[][20], const double scores[], int count);
// removeAt 不做确认；调用方确认后才调用。成功返回1，非法下标返回0。
int removeAt(int idx, int ids[], char names[][20], double scores[], int& count);
void deleteStudent(int ids[], char names[][20], double scores[], int& count);
// 修改前显示原值并确认，只修改成绩；不改学号。
void modifyStudent(int ids[], char names[][20], double scores[], int count);
// 排序原地进行，count不变；三个数组同步交换。同键保留原顺序。
void swapStudent(int ids[], char names[][20], double scores[], int count, int i, int j);
void sortByScore(int ids[], char names[][20], double scores[], int count); // 降序
void sortByName(int ids[], char names[][20], double scores[], int count); // strcmp升序
void sortById(int ids[], char names[][20], double scores[], int count); // 升序
// 分段：[0,60)、[60,70)、[70,80)、[80,90)、[90,100]；每次清零levels。
void countLevels(const double scores[], int count, int levels[LEVELS]);
void showLevels(const double scores[], int count);
double getSum(const double scores[], int count); // 空集和为0
// 以下平均/极值/方差要求count>0；空集由调用方提示，不能展示虚假0。
double getAverage(const double scores[], int count);
double getMax(const double scores[], int count);
double getMin(const double scores[], int count);
double getVariance(const double scores[], int count); // 平方离差和/count
void showAverage(const double scores[], int count);
void showReport(const int ids[], const char names[][20], const double scores[], int count);
#endif
