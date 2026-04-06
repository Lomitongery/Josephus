#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

// 声明四大算法的外部函数
extern void solve_josephus_list(int n, int m, int passwords[], int result[]);
extern void solve_josephus_array_basic(int n, int m, int passwords[], int result[]);
extern void solve_josephus_array_opt(int n, int m, int passwords[], int result[]);
extern void solve_josephus_tree(int n, int m, int passwords[], int result[]);

// 辅助函数声明
int validate_passwords(int n, int passwords[]);
void clear_stdin_buffer();

int main() {
    // 解决控制台输出乱码问题
    SetConsoleOutputCP(65001);

    int choice;

    while (1) {
        printf("\n==================================================\n");
        printf("        约瑟夫环问题终极求解器 - 性能评测系统\n");
        printf("==================================================\n");
        printf("[1] 手动输入模式 (验证正确性)\n");
        printf("[2] 自动化测试：探究数据规模 N 的影响 (生成抛物线对比)\n");
        printf("[3] 自动化测试：探究密码规模 M 的影响 (生成反超交叉图)\n");
        printf("[0] 退出程序\n");
        printf("==================================================\n");
        printf("请选择运行模式: ");

        if (scanf("%d", &choice) != 1) {
            clear_stdin_buffer();
            printf("输入无效，请输入数字 0-3\n");
            continue;
        }
        clear_stdin_buffer();

        if (choice == 0) {
            printf("程序已退出。\n");
            return 0;
        }

        if (choice == 1) {
            // ================= 手动输入模式 =================
            printf("\n=== 手动输入模式 ===\n");
            int n, m;
            printf("请输入总人数 n: ");
            if (scanf("%d", &n) != 1 || n <= 0) { printf("错误\n"); continue; }
            printf("请输入初始报数上限 m: ");
            if (scanf("%d", &m) != 1 || m <= 0) { printf("错误\n"); continue; }

            int *passwords = malloc(n * sizeof(int));
            printf("请输入 %d 个人的密码: ", n);
            for (int i = 0; i < n; i++) scanf("%d", &passwords[i]);

            int *res_list = malloc(n * sizeof(int));
            int *res_arr_basic = malloc(n * sizeof(int));
            int *res_arr_opt = malloc(n * sizeof(int));
            int *res_tree = malloc(n * sizeof(int));

            // 执行四大算法并计时
            clock_t start, end;

            start = clock(); solve_josephus_list(n, m, passwords, res_list); end = clock();
            double t_list = ((double)(end - start)) / CLOCKS_PER_SEC;

            start = clock(); solve_josephus_array_basic(n, m, passwords, res_arr_basic); end = clock();
            double t_arr_basic = ((double)(end - start)) / CLOCKS_PER_SEC;

            start = clock(); solve_josephus_array_opt(n, m, passwords, res_arr_opt); end = clock();
            double t_arr_opt = ((double)(end - start)) / CLOCKS_PER_SEC;

            start = clock(); solve_josephus_tree(n, m, passwords, res_tree); end = clock();
            double t_tree = ((double)(end - start)) / CLOCKS_PER_SEC;

            printf("\n=== 四大算法计算结果 ===\n");
            printf("链表实现 (List)      [耗时: %.6f 秒]\n", t_list);
            printf("物理数组 (ArrayBasic)[耗时: %.6f 秒]\n", t_arr_basic);
            printf("优化数组 (ArrayOpt)  [耗时: %.6f 秒]\n", t_arr_opt);
            printf("线段树   (Tree)      [耗时: %.6f 秒]\n", t_tree);

            free(passwords); free(res_list); free(res_arr_basic); free(res_arr_opt); free(res_tree);
            continue;
        }

        if (choice == 2 || choice == 3) {
            // ================= 自动化批量测试模式 =================
            printf("\n=== 自动化批量测试模式 ===\n");

            FILE *data_fp = fopen("test_data.txt", "r");
            if (!data_fp) {
                printf("错误：无法打开 test_data.txt (请先运行对应的数据生成器)\n");
                continue;
            }

            FILE *log_fp = fopen("test_report.log", "w");
            FILE *csv_fp = fopen("performance.csv", "w");

            // 写入CSV文件头部 (包含四大算法)
            fprintf(csv_fp, "N,M,List_Time,ArrayBasic_Time,ArrayOpt_Time,Tree_Time\n");
            fprintf(log_fp, "约瑟夫环 终极性能测试报告\n==============================\n");

            int test_group = 1;
            char marker[50];

            while (fscanf(data_fp, "%s", marker) == 1) {
                if (strcmp(marker, "#GRADIENT_TEST") != 0) continue;

                int n, m;
                if (fscanf(data_fp, " N=%d M=%d", &n, &m) != 2) break;

                int *passwords = malloc(n * sizeof(int));
                for (int i = 0; i < n; i++) fscanf(data_fp, "%d", &passwords[i]);

                // 分配 4 个结果数组
                int *res_list = malloc(n * sizeof(int));
                int *res_arr_basic = malloc(n * sizeof(int));
                int *res_arr_opt = malloc(n * sizeof(int));
                int *res_tree = malloc(n * sizeof(int));

                // 核心性能测试
                clock_t t_start, t_end;

                t_start = clock(); solve_josephus_list(n, m, passwords, res_list); t_end = clock();
                double t_list = ((double)(t_end - t_start)) / CLOCKS_PER_SEC;

                t_start = clock(); solve_josephus_array_basic(n, m, passwords, res_arr_basic); t_end = clock();
                double t_arr_basic = ((double)(t_end - t_start)) / CLOCKS_PER_SEC;

                t_start = clock(); solve_josephus_array_opt(n, m, passwords, res_arr_opt); t_end = clock();
                double t_arr_opt = ((double)(t_end - t_start)) / CLOCKS_PER_SEC;

                t_start = clock(); solve_josephus_tree(n, m, passwords, res_tree); t_end = clock();
                double t_tree = ((double)(t_end - t_start)) / CLOCKS_PER_SEC;

                // 写入数据
                fprintf(log_fp, "[测试组 %02d] N=%d, M=%d | List: %.4fs, ArrayB: %.4fs, ArrayOpt: %.4fs, Tree: %.4fs\n",
                        test_group, n, m, t_list, t_arr_basic, t_arr_opt, t_tree);

                fprintf(csv_fp, "%d,%d,%.6f,%.6f,%.6f,%.6f\n",
                        n, m, t_list, t_arr_basic, t_arr_opt, t_tree);

                // 释放内存
                free(passwords); free(res_list); free(res_arr_basic); free(res_arr_opt); free(res_tree);

                printf("\r正在测试... 已完成 %d 组 (当前 N=%d, M=%d)", test_group, n, m);
                fflush(stdout);
                test_group++;
            }

            fclose(data_fp); fclose(log_fp); fclose(csv_fp);
            printf("\n\n测试完成！数据已保存。\n");

            // 根据用户选择调用不同的 Python 画图脚本
            int python_result;
            if (choice == 2) {
                printf("正在调用 Python 绘制 N-梯度 性能图...\n");
                python_result = system("python plot_performance.py");
                if (python_result != 0) system("python3 plot_performance.py");
            } else if (choice == 3) {
                printf("正在调用 Python 绘制 M-梯度 性能图...\n");
                python_result = system("python plot_performance_m.py");
                if (python_result != 0) system("python3 plot_performance_m.py");
            }

            printf("\n==================================================\n");
        }
    }
    return 0;
}

int validate_passwords(int n, int passwords[]) {
    for (int i = 0; i < n; i++) if (passwords[i] <= 0) return -1;
    return 0;
}

void clear_stdin_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}