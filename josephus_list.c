#include <stdio.h>
#include <stdlib.h>

// 定义链表节点结构
typedef struct Node {
    int id;              // 人的编号
    int password;        // 密码
    struct Node* next;   // 指向下一个节点的指针
} Node;

/**
 * 创建循环链表
 * @param n 人数
 * @param passwords 每个人的密码数组
 * @return 指向头节点的指针
 */
Node* create_circular_list(int n, int passwords[]) {
    if (n <= 0) return NULL;
    
    // 创建第一个节点
    Node* head = (Node*)malloc(sizeof(Node));
    if (!head) return NULL;
    
    head->id = 1;
    head->password = passwords[0];
    head->next = head;  // 初始时指向自己形成循环
    
    Node* current = head;
    
    // 添加剩余节点
    for (int i = 1; i < n; i++) {
        Node* new_node = (Node*)malloc(sizeof(Node));
        if (!new_node) {
            // 如果分配失败，释放已分配的节点
            Node* temp = head;
            for (int j = 0; j < i; j++) {
                Node* next = temp->next;
                free(temp);
                temp = next;
            }
            return NULL;
        }
        
        new_node->id = i + 1;
        new_node->password = passwords[i];
        new_node->next = head;  // 新节点指向头节点
        
        current->next = new_node;  // 当前节点指向新节点
        current = new_node;        // 更新当前节点
    }
    
    return head;
}

/**
 * 释放循环链表内存
 * @param head 指向头节点的指针
 */
void free_circular_list(Node* head) {
    if (!head) return;
    
    Node* current = head->next;
    while (current != head) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    free(head);
}

/**
 * 计算链表中剩余节点数量
 * @param head 指向头节点的指针
 * @return 剩余节点数量
 */
int count_remaining_nodes(Node* head) {
    if (!head) return 0;
    
    int count = 1;
    Node* current = head->next;
    while (current != head) {
        count++;
        current = current->next;
    }
    return count;
}

/**
 * 使用循环链表解决约瑟夫环问题
 * @param n 人数
 * @param m 初始报数值
 * @param passwords 每个人的密码数组
 * @param result 存储出圈顺序的数组
 */
void solve_josephus_list(int n, int m, int passwords[], int result[]) {
    if (n <= 0 || m <= 0) {
        return;
    }

    // 验证密码有效性
    for (int i = 0; i < n; i++) {
        if (passwords[i] <= 0) {
            return; // 输入验证失败
        }
    }

    // 创建循环链表
    Node* head = create_circular_list(n, passwords);
    if (!head) {
        return;
    }

    Node* current = head;
    Node* prev = head;

    // 找到最后一个节点作为初始prev
    if (n > 1) {
        while (prev->next != head) {
            prev = prev->next;
        }
    }

    int count = 0;  // 已经出圈的人数

    // 循环直到所有人都出圈
    while (count < n && head != NULL) {
        // 计算实际需要移动的步数，避免当m很大时的无谓循环
        int remaining = count_remaining_nodes(head);
        if (remaining <= 0) break;

        int steps = (m - 1) % remaining;  // 取模优化

        // 移动到要移除的节点
        for (int i = 0; i < steps; i++) {
            prev = current;
            current = current->next;
        }

        // 记录出圈的人
        result[count++] = current->id;
        m = current->password;  // 更新m值为出圈人的密码

        // 从链表中移除当前节点
        Node* next_node = current->next;
        prev->next = next_node;

        // 如果删除的是头节点，更新头节点
        if (current == head) {
            if (next_node == current) {
                // 这是最后一个节点
                head = NULL;
                free(current);
                break;
            } else {
                head = next_node;
                current = next_node;
            }
        } else {
            // 如果不是删除头节点，current应指向下一个节点
            if (current == next_node) {
                // 如果只有一个节点了
                head = NULL;
                free(current);
                break;
            } else {
                free(current);
                current = next_node;
            }
        }
    }
    
    // 清理内存
    if (head) {
        free_circular_list(head);
    }
}