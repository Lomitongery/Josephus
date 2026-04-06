#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    printf("正在生成探究 M 影响的测试数据...\n");

    FILE *fp = fopen("test_data.txt", "w");
    if (!fp) {
        printf("错误：无法创建 test_data.txt 文件\n");
        return 1;
    }

    // 控制变量：固定人数 N 为 50000
    // (50000 足以让 O(N^2) 的物理数组耗时在 0.5~1 秒左右，便于观察)
    int fixed_n = 50000;    

    // 定义 M 的梯度范围
    int start_m = 500;      // 起始 M
    int step_m = 500;       // 步长
    int end_m = 10000;      // 结束 M
    int repeat_per_m = 1;   // 每个 M 生成的组数

    srand((unsigned int)time(NULL));
    int test_case_num = 0;

    for (int current_m = start_m; current_m <= end_m; current_m += step_m) {
        for (int r = 0; r < repeat_per_m; r++) {
            fprintf(fp, "#GRADIENT_TEST\n");
            
            // 初始 M 设定为当前梯度值
            fprintf(fp, "N=%d M=%d\n", fixed_n, current_m);

            // 生成 fixed_n 个随机密码，限制在当前 M 范围内
            for (int j = 0; j < fixed_n; j++) {
                int password = (rand() % current_m) + 1;
                fprintf(fp, "%d", password);
                if (j < fixed_n - 1) {
                    fprintf(fp, " ");
                }
            }
            fprintf(fp, "\n");
            test_case_num++;
        }
        printf("已生成 M=%d 的测试数据 (固定 N=%d)\n", current_m, fixed_n);
    }

    fclose(fp);
    printf("M-梯度 测试数据已生成至 test_data.txt (共 %d 组)\n", test_case_num);
    return 0;
}