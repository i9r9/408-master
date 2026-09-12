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
    *L = (DNode*)malloc(sizeof(DNode));
    if (*L == NULL) return false;

    (*L)->prior = NULL;
    (*L)->next = NULL;
    return true;
}

// ========== 核心插入函数（后插） ==========
bool InsertNextDNode(DNode *p, DNode *s) {
    if (p == NULL || s == NULL)
        return false;
    s->next = p->next;
    if (p->next != NULL) { //如果p结点有后继节点在执行
        p->next->prior = s;
    }
    s->prior = p;
    p->next = s;
    return true;
}

// ========== 其他插入都调用后插 ==========

// 头插法
bool InsertHead(DLinkList L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    return InsertNextDNode(L, s);
}

// 按位序插入
bool ListInsert(DLinkList L, int i, int e) {
    if (i < 1) return false;

    DNode *p = L;
    int j = 0;

    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }

    if (p == NULL) return false;

    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    return InsertNextDNode(p, s);
}

// 尾插法
bool InsertTail(DLinkList L, int e) {
    DNode *p = L;
    while (p->next != NULL) {
        p = p->next;
    }

    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    return InsertNextDNode(p, s);
}

// ========== 遍历 ==========
void PrintList(DLinkList L) {
    DNode *p = L->next;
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
    InsertHead(L, 10);
    InsertHead(L, 20);
    InsertHead(L, 30);
    PrintList(L);  // 30->20->10

    printf("\n尾插法插入：40, 50\n");
    InsertTail(L, 40);
    InsertTail(L, 50);
    PrintList(L);  // 30->20->10->40->50

    printf("\n在第3个位置插入：100\n");
    ListInsert(L, 3, 100);
    PrintList(L);  // 30->20->100->10->40->50

    return 0;
}