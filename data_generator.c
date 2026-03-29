#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main() {
    // 解决控制台输出乱码问题
    SetConsoleOutputCP(65001);

    printf("正在生成梯度测试数据...\n");

    FILE *fp = fopen("test_data.txt", "w");
    if (!fp) {
        printf("错误：无法创建 test_data.txt 文件\n");
        return 1;
    }

    fprintf(fp, "#GRADIENT_TEST\n");

    // 定义等步长梯度规模 (步长为5000，上限为100000)
    int start = 1000;      // 起始值
    int step = 5000;       // 步长
    int end = 100000;      // 上限值

    // 初始化随机数种子
    srand((unsigned int)time(NULL));

    int current_n = start;
    int test_case_num = 0;

    while (current_n <= end) {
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
        fprintf(fp, "\n");

        current_n += step;
        if (current_n <= end) {
            fprintf(fp, "#GRADIENT_TEST\n");
        }

        printf("已生成 N=%d 的测试数据\n", current_n - step);
        test_case_num++;
    }

    fclose(fp);
    printf("梯度测试数据已生成至 test_data.txt (共 %d 组测试数据)\n", test_case_num);

    return 0;
}