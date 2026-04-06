#include <stdio.h>
#include <stdlib.h>

/**
 * 使用数组实现解决约瑟夫环问题
 * @param n 人数
 * @param m 初始报数值
 * @param passwords 每个人的密码数组
 * @param result 存储出圈顺序的数组
 */
void solve_josephus_array(int n, int m, int passwords[], int result[]) {
    if (n <= 0 || m <= 0) {
        return;
    }

    // 验证密码有效性
    for (int i = 0; i < n; i++) {
        if (passwords[i] <= 0) {
            return; // 输入验证失败
        }
    }

    // 创建标记数组，记录每个人是否还在圈内
    char* active = (char*)calloc(n, sizeof(char));
    if (!active) {
        return;
    }

    // 初始化：所有人开始都在圈内
    for (int i = 0; i < n; i++) {
        active[i] = 1;
    }

    int count = 0;       // 已出圈的人数
    int current_pos = 0; // 当前位置

    // 循环直到所有人都出圈
    while (count < n) {
        // 计算需要跳过的有效人数（取模优化）
        int remaining = n - count;
        int effective_steps = (m - 1) % remaining;

        // 跳过effective_steps个在圈内的人
        // 这里是关键：我们需要真正遍历并跳过inactive的人
        int skipped = 0;
        while (skipped < effective_steps) {
            current_pos = (current_pos + 1) % n;
            // 必须检查当前是否active，如果是inactive则不算作一次skip
            if (active[current_pos]) {
                skipped++;  // 只有active的人才算作一次跳过
            }
        }

        // 找到下一个在圈内的人（即要移除的人）
        while (!active[current_pos]) {
            current_pos = (current_pos + 1) % n;
        }

        // 记录出圈的人
        result[count++] = current_pos + 1;  // ID从1开始
        active[current_pos] = 0;            // 标记为不在圈内
        m = passwords[current_pos];         // 更新m值为出圈人的密码

        // 移动到下一个人继续计数
        if (count < n) {
            current_pos = (current_pos + 1) % n;
            // 找到下一个active的人
            while (!active[current_pos]) {
                current_pos = (current_pos + 1) % n;
            }
        }
    }

    // 释放内存
    free(active);
}