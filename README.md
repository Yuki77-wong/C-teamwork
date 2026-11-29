# 学生成绩管理系统 A与B整合版

本包已把队友完成的A部分与你的B部分合并，10项功能均已实现。队友的main.cpp、manage.cpp、functions.h保持原样，只将原先占位的sort.cpp、statistics.cpp换为完成版。

## 文件与分工
| 文件 | 内容 | 模块 |
|---|---|---|
| functions.h | 常量和统一函数声明 | 共同接口，沿用A版本 |
| main.cpp | while + switch主菜单、Windows中文控制台设置 | A |
| manage.cpp | 添加、学号/姓名查询、删除、修改、输入校验 | A |
| sort.cpp | 三数组同步交换、三种冒泡排序 | B |
| statistics.cpp | 分段、平均/极值/方差、特色报告 | B |
| docs | 分工、接口、测试、整合说明、总结、签名模板 | 共同补全 |

## 编译运行
在本目录打开终端，使用GCC或Clang，编译四个cpp：
```sh
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp manage.cpp sort.cpp statistics.cpp -o grade-system
./grade-system
```
Windows MinGW：
```text
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp manage.cpp sort.cpp statistics.cpp -o grade-system.exe
.\grade-system.exe
```
Dev-C++或Code::Blocks：新建C++控制台项目，加入四个cpp和functions.h，开启C++11，去掉IDE自动生成的重复main文件，再编译运行。不要只编译main.cpp。
本次在macOS/Clang测试通过；Windows需要组长在实际提交环境复测。源文件使用UTF-8。

## 操作方法
启动时没有预置数据。先选1，依次输入正整数学号、姓名、0到100的成绩，每项回车。可重复添加。
2查询，3删除，4修改；查找方式1学号/2姓名/0取消。
删除或修改确认时输入y（不是1），其他输入取消。学号、姓名、成绩输入阶段可直接回车取消；非法输入会提示在当前步骤重输。
5成绩降序、6姓名strcmp字典序、7学号升序；排序后直接显示记录。
8分段、9平均、10分析报告、0退出。退出后数据不会保存。

## 数据与计算口径
使用int ids[50]、char names[50][20]、double scores[50]三个平行数组；count表示有效人数。
姓名最多19字节并保留终止符，UTF-8常见汉字通常每字3字节。学号唯一且为正整数，int不保留前导零。查询基础函数返回首个匹配下标或-1，交互支持重名候选显示。
成绩降序、姓名字节字典序升序、学号升序，同键保留原顺序；中文排序不承诺拼音顺序。
分段为[0,60)、[60,70)、[70,80)、[80,90)、[90,100]。方差为平方离差和除以n，平均及报告保留两位小数。
特色包含及格率、优秀率、星号图、未及格名单和简单评价。空集提示暂无数据。

## 测试与提交
本次整合版本已编译并通过功能联调和边界测试，见docs/测试记录.md与整合运行记录。
姓名、学号、签名、个人收获、实际Git协作历史与本机截图需要组长组织补齐；不代填。
原作业要求3～4人一组，分工说明按实际人数核对；若仅两人应先确认允许。截止日期原文件留空，另行确认。
交接步骤见根目录《给组长的交接说明.txt》。ZIP不是Git历史，请在小组已有仓库中合并，保留真实开发记录。
