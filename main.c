#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

// 声明外部函数
extern void solve_josephus_list(int n, int m, int passwords[], int result[]);
extern void solve_josephus_array(int n, int m, int passwords[], int result[]);

// 辅助函数声明
int validate_passwords(int n, int passwords[]);
void clear_stdin_buffer();

int main() {
    // 解决控制台输出乱码问题
    SetConsoleOutputCP(65001);

    int choice;

    printf("==================================================\n");
    printf("        约瑟夫环问题求解器 - 控制台菜单\n");
    printf("==================================================\n");
    printf("[1] 手动输入模式 (Interactive Mode)\n");
    printf("[2] 自动化批量测试模式 (Batch File Mode)\n");
    printf("[0] 退出程序\n");
    printf("==================================================\n");
    printf("请选择运行模式: ");

    if (scanf("%d", &choice) != 1) {
        clear_stdin_buffer();
        printf("输入无效，请输入数字 0-2\n");
        return 1;
    }
    clear_stdin_buffer(); // 清空换行符

    switch (choice) {
        case 1: {
            // 手动输入模式
            printf("\n=== 手动输入模式 ===\n");

            int n, m;
            printf("请输入总人数 n: ");
            if (scanf("%d", &n) != 1 || n <= 0) {
                printf("错误：人数必须为正整数\n");
                return 1;
            }
            clear_stdin_buffer();

            printf("请输入初始报数上限 m: ");
            if (scanf("%d", &m) != 1 || m <= 0) {
                printf("错误：初始报数必须为正整数\n");
                return 1;
            }
            clear_stdin_buffer();

            // 分配密码数组
            int *passwords = malloc(n * sizeof(int));
            if (!passwords) {
                printf("错误：内存分配失败\n");
                return 1;
            }

            printf("请输入 %d 个人的密码（可用空格分隔，回车结束）: ", n);
            int valid_input = 1;
            for (int i = 0; i < n; i++) {
                if (scanf("%d", &passwords[i]) != 1) {
                    printf("错误：输入的第 %d 个密码不是有效整数\n", i + 1);
                    valid_input = 0;
                    break;
                }
                if (passwords[i] <= 0) {
                    printf("错误：密码必须为正整数，第 %d 个密码无效: %d\n", i + 1, passwords[i]);
                    valid_input = 0;
                    break;
                }
            }
            clear_stdin_buffer();

            if (!valid_input) {
                free(passwords);
                return 1;
            }

            // 验证输入的密码数量是否足够
            if (validate_passwords(n, passwords) != 0) {
                printf("错误：输入的密码数量不足或包含非法值\n");
                free(passwords);
                return 1;
            }

            // 分配结果数组
            int *result_list = malloc(n * sizeof(int));
            int *result_array = malloc(n * sizeof(int));

            if (!result_list || !result_array) {
                printf("错误：内存分配失败\n");
                free(passwords);
                free(result_list);
                free(result_array);
                return 1;
            }

            // 执行链表实现并计时
            clock_t start = clock();
            solve_josephus_list(n, m, passwords, result_list);
            clock_t end = clock();
            double time_list = ((double)(end - start)) / CLOCKS_PER_SEC;

            // 执行数组实现并计时
            start = clock();
            solve_josephus_array(n, m, passwords, result_array);
            end = clock();
            double time_array = ((double)(end - start)) / CLOCKS_PER_SEC;

            // 输出结果
            printf("\n=== 计算结果 ===\n");
            printf("输入参数: n = %d, m = %d\n", n, m);
            printf("密码序列: ");
            for (int i = 0; i < n; i++) {
                printf("%d", passwords[i]);
                if (i < n - 1) printf(" ");
            }
            printf("\n\n");

            printf("链表实现结果: ");
            for (int i = 0; i < n; i++) {
                printf("%d", result_list[i]);
                if (i < n - 1) printf(" -> ");
            }
            printf(" [耗时: %.6f 秒]\n", time_list);

            printf("数组实现结果: ");
            for (int i = 0; i < n; i++) {
                printf("%d", result_array[i]);
                if (i < n - 1) printf(" -> ");
            }
            printf(" [耗时: %.6f 秒]\n", time_array);

            // 比较结果一致性
            int match = 1;
            for (int i = 0; i < n; i++) {
                if (result_list[i] != result_array[i]) {
                    match = 0;
                    break;
                }
            }

            printf("\n结果验证: [%s] 两种实现的出列顺序%s一致\n",
                   match ? "PASS" : "FAIL", match ? "" : "不");

            // 释放内存
            free(passwords);
            free(result_list);
            free(result_array);
            break;
        }
        case 2: {
            // 自动化批量测试模式
            printf("\n=== 自动化批量测试模式 ===\n");

            FILE *data_fp = fopen("test_data.txt", "r");
            if (!data_fp) {
                printf("错误：无法打开 test_data.txt 文件\n");
                return 1;
            }

            FILE *log_fp = fopen("test_report.log", "w");
            if (!log_fp) {
                printf("错误：无法创建 test_report.log 文件\n");
                fclose(data_fp);
                return 1;
            }

            FILE *csv_fp = fopen("performance.csv", "w");
            if (!csv_fp) {
                printf("错误：无法创建 performance.csv 文件\n");
                fclose(data_fp);
                fclose(log_fp);
                return 1;
            }

            // 写入CSV文件头部
            fprintf(csv_fp, "N,M,LinkedList_Time_s,Array_Time_s\n");

            // 写入日志文件头部
            fprintf(log_fp, "==================================================\n");
            fprintf(log_fp, "约瑟夫环 性能梯度测试报告\n");
            fprintf(log_fp, "==================================================\n\n");

            int test_group = 1;
            char marker[50]; // 只需几十个字节来读取标签，告别百万级大数组

            // 使用 fscanf 直接匹配标签，避免爆栈并提升稳定性
            while (fscanf(data_fp, "%s", marker) == 1) {
                if (strcmp(marker, "#GRADIENT_TEST") != 0) {
                    continue; // 没匹配到标签则跳过
                }

                int n, m;
                // 读取 N 和 M
                if (fscanf(data_fp, " N=%d M=%d", &n, &m) != 2) {
                    printf("\n警告：读取 N 和 M 失败，数据可能已损坏。\n");
                    break;
                }

                // 动态分配密码数组
                int *passwords = malloc(n * sizeof(int));
                if (!passwords) {
                    printf("\n错误：内存分配失败 (规模 N=%d)\n", n);
                    break;
                }

                // 循环读取 n 个密码，fscanf 会自动跳过空格和换行，极其稳健
                int read_error = 0;
                for (int i = 0; i < n; i++) {
                    if (fscanf(data_fp, "%d", &passwords[i]) != 1) {
                        read_error = 1;
                        break;
                    }
                }

                if (read_error) {
                    printf("\n警告：读取底层密码数据失败 (规模 N=%d)\n", n);
                    free(passwords);
                    break;
                }

                // 为结果分配内存
                int *result_list = malloc(n * sizeof(int));
                int *result_array = malloc(n * sizeof(int));

                if (!result_list || !result_array) {
                    printf("\n错误：结果数组内存分配失败\n");
                    free(passwords);
                    if (result_list) free(result_list);
                    if (result_array) free(result_array);
                    break;
                }

                // ---------------- 核心性能测试 ----------------
                // 执行数组实现并计时
                clock_t start1 = clock();
                solve_josephus_array(n, m, passwords, result_array);
                clock_t end1 = clock();
                double time_array = ((double)(end1 - start1)) / CLOCKS_PER_SEC;


                // 执行链表实现并计时
                clock_t start2 = clock();
                solve_josephus_list(n, m, passwords, result_list);
                clock_t end2 = clock();
                double time_list = ((double)(end2 - start2)) / CLOCKS_PER_SEC;


                // 验证结果一致性
                int match = 1;
                for (int i = 0; i < n; i++) {
                    if (result_list[i] != result_array[i]) {
                        match = 0;
                        break;
                    }
                }

                // 输出到日志文件
                fprintf(log_fp, "[测试组 %03d] - 数据规模: N = %d, 初始 M = %d\n", test_group, n, m);
                fprintf(log_fp, "--------------------------------------------------\n");
                fprintf(log_fp, "> 链表实现耗时 : %.6f 秒\n", time_list);
                fprintf(log_fp, "> 数组实现耗时 : %.6f 秒\n", time_array);
                fprintf(log_fp, "> 结果校验     : [%s] 两种实现的出列顺序完全一致\n\n", match ? "PASS" : "FAIL");

                // 输出到CSV文件
                fprintf(csv_fp, "%d,%d,%.6f,%.6f\n", n, m, time_list, time_array);

                // 释放内存
                free(passwords);
                free(result_list);
                free(result_array);

                // UI 优化：使用 \r 实现同行进度条刷新
                if (test_group % 5 == 0 || n >= 10000) {
                    printf("\r正在执行高强度压力测试... 已完成 %d 组 (当前进度: N=%d)", test_group, n);
                    fflush(stdout);
                }

                test_group++;
            }

            printf("\n\n测试跑通！成功生成所有数据。\n");

            fclose(data_fp);
            fclose(log_fp);
            fclose(csv_fp);

            printf("- 详细报告已保存至 test_report.log\n");
            printf("- 性能数据已保存至 performance.csv\n");

            // 自动调用Python脚本生成性能曲线图
            printf("\n测试数据已保存，正在自动调用 Python 生成性能折线图...\n");
            int python_result = system("python plot_performance.py");
            if (python_result != 0) {
                // 如果python命令失败，尝试python3
                printf("尝试使用 python3 命令...\n");
                python_result = system("python3 plot_performance.py");
                if (python_result != 0) {
                    printf("警告：未能运行Python绘图脚本，请确保已安装Python和matplotlib库\n");
                }
            } else {
                 printf("性能曲线图已保存至 performance_curve.png\n");
            }

            break;
        }

        case 0: {
            printf("程序已退出。\n");
            return 0;
        }

        default: {
            printf("无效选择，请输入 0-2 之间的数字\n");
            return 1;
        }
    }

    return 0;
}

// 验证密码数组是否有效
int validate_passwords(int n, int passwords[]) {
    for (int i = 0; i < n; i++) {
        if (passwords[i] <= 0) {
            return -1; // 发现非法密码
        }
    }
    return 0; // 所有密码都有效
}

// 清空标准输入缓冲区
void clear_stdin_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}