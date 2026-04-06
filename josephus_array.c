#include <stdio.h>
#include <stdlib.h>

/**
 * 基础顺序表实现 - 真正的物理删除
 * 与优化版的区别：每次移除元素后，将后面的元素整体前移
 * 时间复杂度：O(n³) - 外层循环O(n) * 查找O(n) * 删除后移动O(n)
 *
 * @param n: 总人数
 * @param m: 报数上限
 * @param passwords: 每个人的密码数组
 * @param result: 存储出列顺序的数组
 */
void solve_josephus_array_basic(int n, int m, int passwords[], int result[]) {
    if (n <= 0 || m <= 0) {
        return;
    }

    // 验证密码有效性
    for (int i = 0; i < n; i++) {
        if (passwords[i] <= 0) {
            return; // 输入验证失败
        }
    }

    // 创建动态数组存储人员信息 [id, password]
    int *people_ids = (int*)malloc(n * sizeof(int));
    int *people_pwds = (int*)malloc(n * sizeof(int));

    if (!people_ids || !people_pwds) {
        if (people_ids) free(people_ids);
        if (people_pwds) free(people_pwds);
        return;
    }

    // 初始化数组：id从1到n
    for (int i = 0; i < n; i++) {
        people_ids[i] = i + 1;      // 人员ID
        people_pwds[i] = passwords[i]; // 对应密码
    }

    int current_size = n;  // 当前数组中剩余人数
    int current_pos = 0;   // 当前位置（0-indexed）
    int count = 0;         // 已出列人数

    // 直到所有人都出列
    while (count < n) {
        // 计算需要移动的步数（使用取模优化）
        int steps = (m - 1) % current_size;

        // 移动到要移除的人的位置
        current_pos = (current_pos + steps) % current_size;

        // 记录出列的人
        result[count++] = people_ids[current_pos];
        m = people_pwds[current_pos];  // 更新m为出列人的密码

        // 物理删除：将当前位置后面的所有元素前移一位
        for (int i = current_pos; i < current_size - 1; i++) {
            people_ids[i] = people_ids[i + 1];
            people_pwds[i] = people_pwds[i + 1];
        }

        // 减少数组大小
        current_size--;

        // 更新当前位置
        // 如果删除的是最后一个元素，则当前位置变为0
        // 否则当前位置保持不变（因为后面元素前移了一位）
        if (current_pos >= current_size) {
            current_pos = 0;
        }
        // 如果删除的不是最后一个元素，current_pos自然指向下一个元素
    }

    // 释放内存
    free(people_ids);
    free(people_pwds);
}

/**
 * 辅助函数：打印数组内容（调试用）
 */
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}