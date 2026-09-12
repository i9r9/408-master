#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 定义元素类型（示例为int，可根据需要修改）
//typedef int ElemType;

// 定义单链表结点结构
typedef struct LNode {
    int data;          // 数据域
    struct LNode *next;     // 指针域
} LNode, *LinkList;

/**
 * 按位序插入（不带头结点）
 * @param L 链表头指针（引用传递，C++风格）
 * @param i 插入位置（从1开始）
 * @param e 待插入元素
 * @return 插入成功返回true，失败返回false
 */
bool ListInsert(LinkList *L, int i, int e) {
    // 判断i是否合法（i<1不合法）
    if (i < 1)
        return false;

    // 插入第1个结点的操作与其他结点操作不同
    if (i == 1) {
        // 为新结点分配内存空间
        LNode *s = (LNode *)malloc(sizeof(LNode));
        s->data = e;        // 设置新结点的数据域
        s->next = *L;       // 新结点的next指向原头结点
        *L = s;             // 头指针指向新结点
        return true;
    }

    LNode *p;               // 指针p指向当前扫描到的结点
    int j = 1;              // 当前p指向的是第几个结点
    p = *L;                 // p指向第1个结点（注意：不是头结点）

    // 循环找到第 i-1 个结点
    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }

    // 如果p为NULL，说明i值不合法（超出了链表长度+1的范围）
    if (p == NULL)
        return false;

    // 找到第i-1个结点后，插入新结点
    LNode *s = (LNode *)malloc(sizeof(LNode));
    s->data = e;            // 设置新结点的数据域
    s->next = p->next;      // 新结点的next指向原第i个结点
    p->next = s;            // 第i-1个结点的next指向新结点
    return true;            // 插入成功
}

// 示例：打印链表（用于测试）
void PrintList(LinkList L) {
    LNode *p = L;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 测试代码（可选）
int main() {
    LinkList L = NULL;      // 初始化空链表

    // 插入测试
    ListInsert(&L, 1, 10);  // 插入第1个位置：10
    ListInsert(&L, 2, 20);  // 插入第2个位置：20
    ListInsert(&L, 1, 5);   // 插入第1个位置：5（头插）
    ListInsert(&L, 3, 15);  // 插入第3个位置：15

    printf("链表元素：");
    PrintList(L);           // 输出：5 10 15 20

    return 0;
}