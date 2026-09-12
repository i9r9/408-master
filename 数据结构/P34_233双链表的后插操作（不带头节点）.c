#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 双链表结点定义
typedef struct DNode {
    int data;
    struct DNode *prior;
    struct DNode *next;
} DNode, *DLinkList;

// ========== 初始化 ==========
bool InitDLinkList(DLinkList *L) {
    *L = NULL;  // 不带头结点：初始为空
    return true;
}

// ========== 核心插入函数（后插） ==========
// 在p结点之后插入s结点（这个函数不变）
bool InsertNextDNode(DNode *p, DNode *s) {
    if (p == NULL || s == NULL) return false;

    s->next = p->next;
    if (p->next != NULL) {
        p->next->prior = s;
    }
    s->prior = p;
    p->next = s;
    return true;
}

// ========== 其他插入都调用后插 ==========

// 头插法：不带头结点需要修改头指针
bool InsertHead(DLinkList *L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    s->prior = NULL;      // 新结点作为第一个结点，前驱为NULL
    s->next = *L;         // 新结点指向原第一个结点

    if (*L != NULL) {     // 如果原链表不为空
        (*L)->prior = s;  // 原第一个结点的前驱指向新结点
    }
    *L = s;               // 头指针指向新结点
    return true;
}

// 按位序插入：不带头结点需要特殊处理i=1的情况
bool ListInsert(DLinkList *L, int i, int e) {
    if (i < 1) return false;

    // 插入到第一个位置（需要修改头指针）
    if (i == 1) {
        return InsertHead(L, e);
    }

    // 插入到其他位置：找到第i-1个结点
    DNode *p = *L;
    int j = 1;  // 不带头结点从1开始计数

    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }

    if (p == NULL) return false;

    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    return InsertNextDNode(p, s);
}

// 尾插法：不带头结点需要处理空链表情况
bool InsertTail(DLinkList *L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    s->next = NULL;

    // 如果链表为空，直接让头指针指向新结点
    if (*L == NULL) {
        s->prior = NULL;
        *L = s;
        return true;
    }

    // 链表不为空，找到尾结点
    DNode *p = *L;
    while (p->next != NULL) {
        p = p->next;
    }

    return InsertNextDNode(p, s);
}

// ========== 遍历 ==========
void PrintList(DLinkList L) {
    DNode *p = L;  // 不带头结点：直接从L开始
    while (p != NULL) {
        printf("%d", p->data);
        if (p->next != NULL) {
            printf("->");
        }
        p = p->next;
    }
    printf("\n");
}

// ========== 主函数测试 ==========
int main() {
    DLinkList L;
    InitDLinkList(&L);

    printf("头插法插入：10, 20, 30\n");
    InsertHead(&L, 10);
    InsertHead(&L, 20);
    InsertHead(&L, 30);
    PrintList(L);

    printf("\n尾插法插入：40, 50\n");
    InsertTail(&L, 40);
    InsertTail(&L, 50);
    PrintList(L);

    printf("\n在第3个位置插入：100\n");
    ListInsert(&L, 3, 100);
    PrintList(L);

    return 0;
}