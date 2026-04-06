#include <stdio.h>
#include <stdlib.h>

/* =========================================================
 * 算法 3：标记数组 (状态机模拟优化)
 * 特点：O(1) 逻辑删除 + 取模逻辑跳跃，利用 L1 Cache 极速遍历
 * 终极优化：在物理层面的高频循环中，彻底剔除了极其昂贵的取模(%)除法指令，改用加法和条件重置。
 * ========================================================= */
void solve_josephus_array_opt(int n, int m, int passwords[], int result[]) {
    if (n <= 0 || m <= 0) return;

    // 创建标记数组并初始化为活跃状态
    char* active = (char*)calloc(n, sizeof(char));
    if (!active) return;
    for (int i = 0; i < n; i++) active[i] = 1;

    int count = 0;
    int current_pos = 0;

    while (count < n) {
        int remaining = n - count;
        // 这里的取模是逻辑层面的宏观跳跃，只执行一次，必须保留
        int effective_steps = (m - 1) % remaining;

        int skipped = 0;
        // 【优化点 1】：物理寻址的高频循环，用加法和判断替代取模
        while (skipped < effective_steps) {
            current_pos++;
            if (current_pos >= n) {
                current_pos = 0;
            }
            if (active[current_pos]) {
                skipped++;
            }
        }

        // 【优化点 2】：确保当前落脚点是活人
        while (!active[current_pos]) {
            current_pos++;
            if (current_pos >= n) {
                current_pos = 0;
            }
        }

        // 记录出局者、标记死亡、更新密码
        result[count++] = current_pos + 1;
        active[current_pos] = 0;
        m = passwords[current_pos];

        // 【优化点 3】：移动到下一个起始位置并确保是活人
        if (count < n) {
            current_pos++;
            if (current_pos >= n) {
                current_pos = 0;
            }
            while (!active[current_pos]) {
                current_pos++;
                if (current_pos >= n) {
                    current_pos = 0;
                }
            }
        }
    }

    free(active);
}

/* =========================================================
 * 算法 4：线段树 (Segment Tree)
 * 特点：真正的空间换时间，O(N log N) 降维打击
 * ========================================================= */
// 线段树建树过程
void build_tree(int* tree, int node, int start, int end) {
    if (start == end) {
        tree[node] = 1; // 1 表示该位置的人还活着
        return;
    }
    int mid = (start + end) / 2;
    build_tree(tree, 2 * node, start, mid);
    build_tree(tree, 2 * node + 1, mid + 1, end);
    tree[node] = tree[2 * node] + tree[2 * node + 1]; // 父节点记录存活总人数
}

// 在线段树中查找第 k 个活人，并出圈（减 1）
int query_and_remove(int* tree, int node, int start, int end, int k) {
    tree[node]--; // 提前将路径上节点的存活人数 -1
    if (start == end) {
        return start; // 找到目标，返回其原始索引
    }
    int mid = (start + end) / 2;
    int left_alive = tree[2 * node];

    if (k <= left_alive) {
        // 目标在左子树
        return query_and_remove(tree, 2 * node, start, mid, k);
    } else {
        // 目标在右子树，需要减去左子树的活人数
        return query_and_remove(tree, 2 * node + 1, mid + 1, end, k - left_alive);
    }
}

void solve_josephus_tree(int n, int m, int passwords[], int result[]) {
    if (n <= 0 || m <= 0) return;

    // 线段树数组大小通常需要 4*N
    int* tree = (int*)malloc(4 * n * sizeof(int));
    if (!tree) return;

    build_tree(tree, 1, 0, n - 1);

    int current_k = 0; // 记录当前在存活者序列中的相对位置（0-indexed）

    for (int i = 0; i < n; i++) {
        int remaining = n - i;
        current_k = (current_k + m - 1) % remaining;

        // query_and_remove 找的是第 (current_k + 1) 个活着的人
        int target_idx = query_and_remove(tree, 1, 0, n - 1, current_k + 1);

        result[i] = target_idx + 1; // 转换为真实的 1-based ID
        m = passwords[target_idx];
    }

    free(tree);
}