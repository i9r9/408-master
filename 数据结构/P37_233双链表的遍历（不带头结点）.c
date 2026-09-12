#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct DNode {
    int data;
    struct DNode *prior;
    struct DNode *next;
} DNode, *DLinkList;

// ========== 初始化（不带头结点） ==========
bool InitDLinkList(DLinkList *L) {
    *L = NULL;  // 改1：不带头结点，初始为空
    return true;
}

// 后插（不变）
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

// 改2：头插法（不带头结点需要修改头指针）
bool InsertHead(DLinkList *L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    s->prior = NULL;
    s->next = *L;
    if (*L != NULL) {
        (*L)->prior = s;
    }
    *L = s;
    return true;
}

// ========== 遍历（不带头结点） ==========
/*后向（Forward） = 向"后面"走，即沿着 next 指针指向的方向
前向（Backward） = 向"前面"走，即沿着 prior 指针指向的方向*/

// 改3：后向遍历（不带头结点从L开始）
void ForwardTraversal(DLinkList L) {
    DNode *p = L;  // 改：直接从L开始，不跳过头结点
    printf("后向遍历：");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 改4：前向遍历（不带头结点，不需要跳过头结点）
void BackwardTraversal(DLinkList L) {
    if (L == NULL) return;  // 空链表直接返回

    DNode *p = L;
    while (p->next != NULL) {
        p = p->next;
    }
    printf("前向遍历：");
    while (p != NULL) {  // 改：不需要跳过头结点，p=NULL时结束
        printf("%d ", p->data);
        p = p->prior;
    }
    printf("\n");
}

// 改5：前向遍历（另一种写法，不带头结点）
void BackwardTraversal2(DLinkList L) {
    if (L == NULL) return;  // 空链表直接返回

    DNode *p = L;
    while (p->next != NULL) {
        p = p->next;
    }
    printf("前向遍历（不带头结点）：");
    while (p != NULL) {  // 改：p=NULL时结束
        printf("%d ", p->data);
        p = p->prior;
    }
    printf("\n");
}

// 改6：显示原始链表（不带头结点从L开始）
void PrintList(DLinkList L) {
    DNode *p = L;  // 改：直接从L开始
    while (p != NULL) {
        printf("%d", p->data);
        if (p->next != NULL) {
            printf("->");
        }
        p = p->next;
    }
    printf("\n");
}

int main() {
    DLinkList L;
    InitDLinkList(&L);

    // 插入数据
    printf("插入数据：10, 20, 30, 40, 50（头插法）\n");
    InsertHead(&L, 10);  // 改7：传地址
    InsertHead(&L, 20);
    InsertHead(&L, 30);
    InsertHead(&L, 40);
    InsertHead(&L, 50);

    // 显示原始链表
    printf("原始链表：");
    PrintList(L);  // 50->40->30->20->10
    printf("\n");

    // 遍历
    ForwardTraversal(L);      // 后向遍历：50 40 30 20 10
    BackwardTraversal(L);     // 前向遍历：10 20 30 40 50
    BackwardTraversal2(L);    // 前向遍历2：10 20 30 40 50

    return 0;
}