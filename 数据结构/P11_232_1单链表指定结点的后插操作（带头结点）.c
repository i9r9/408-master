#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//typedef int ElemType;
typedef struct LNode {
    int data;
    struct LNode *next;
} LNode, *LinkList;

// 1. 函数声明（原型）
bool InsertNextNode(LNode *p, int e);
void PrintList(LinkList L);

// 在第 i 个位置插入元素 e（带头结点）
bool ListInsert(LinkList *L, int i, int e) {
    if (i < 1)
        return false;

    LNode *p;               // 指针p指向当前扫描到的结点
    int j = 0;              // 当前p指向的是第几个结点
    p = *L;                 // L指向头结点，头结点是第0个结点（不存数据）

    while (p != NULL && j < i - 1) { // 循环找到第 i-1 个结点
        p = p->next;
        j++;
    }

    if (p == NULL)          // i值合法
        return false;

    LNode *s = (LNode *)malloc(sizeof(LNode));
    s->data = e;
    s->next = p->next;
    p->next = s;            // 将结点s连到p之后
    return true;            // 插入成功
}

// 后插操作：在p结点之后插入元素 e
bool InsertNextNode(LNode *p, int e) {
    if (p == NULL)
        return false;

    LNode *s = (LNode *)malloc(sizeof(LNode));
    if (s == NULL)          // 内存分配失败
        return false;

    s->data = e;            // 用结点s保存数据元素e
    s->next = p->next;
    p->next = s;            // 将结点s连到p之后
    return true;
}

// 打印链表函数（辅助测试）
void PrintList(LinkList L) {
    LNode *p = L->next;     // 从第一个数据结点开始
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

int main() {
    LinkList L = (LNode *)malloc(sizeof(LNode));
    L->next = NULL;         // 初始化空链表

    // 测试按位序插入
    ListInsert(&L, 1, 10);  // 插入第1个位置：10
    ListInsert(&L, 2, 20);  // 插入第2个位置：20
    ListInsert(&L, 1, 5);   // 插入第1个位置：5
    ListInsert(&L, 3, 15);  // 插入第3个位置：15

    printf("链表元素：");
    PrintList(L);           // 输出：5 10 15 20

    // 测试后插操作（在某个结点后插入）
    LNode *p = L->next;     // p指向第一个数据结点（值为5）
    InsertNextNode(p, 100); // 在第一个结点后插入100

    printf("链表元素：");
    PrintList(L);           // 输出：5 100 10 15 20

    return 0;
}