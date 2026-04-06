#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main() {
    // 解决控制台输出乱码问题
    SetConsoleOutputCP(65001);

    printf("正在生成高鲁棒性梯度测试数据...\n");

    FILE *fp = fopen("test_data.txt", "w");
    if (!fp) {
        printf("错误：无法创建 test_data.txt 文件\n");
        return 1;
    }

    // 定义等步长梯度规模
    int start = 100000;      // 起始值
    int step = 500000;       // 步长
    int end = 2000000;      // 上限值
    int repeat_per_n = 1;  // ★ 新增：每个 N 生成的测试组数

    // 初始化随机数种子
    srand((unsigned int)time(NULL));

    int current_n = start;
    int test_case_num = 0;

    while (current_n <= end) {
        // ★ 新增：嵌套循环，让当前规模的 N 重复生成 repeat_per_n 次
        for (int r = 0; r < repeat_per_n; r++) {
            // 将标签移到这里：确保每一组数据前都有这个标识
            fprintf(fp, "#GRADIENT_TEST\n");

            // 随机生成初始m值（1到100000之间）
            int m = (rand() % 99999) + 1;

            fprintf(fp, "N=%d M=%d\n", current_n, m);

            // 生成n个随机密码（1到100之间）
            for (int j = 0; j < current_n; j++) {
                int password = (rand() % 100) + 1;
                fprintf(fp, "%d", password);
                if (j < current_n - 1) {
                    fprintf(fp, " ");
                }
            }
            fprintf(fp, "\n"); // 当前组密码写完，换行

            test_case_num++;
        }

        printf("已生成 N=%d 的 %d 组测试数据\n", current_n, repeat_per_n);
        current_n += step;
    }

    fclose(fp);
    printf("梯度测试数据已生成至 test_data.txt (共 %d 组测试数据)\n", test_case_num);

    return 0;
}