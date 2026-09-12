#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct DNode {
    int data;
    struct DNode *prior;
    struct DNode *next;
} DNode, *DLinkList;

// 初始化（带头结点）
bool InitDLinkList(DLinkList *L) {
    *L = (DNode*)malloc(sizeof(DNode));
    if (*L == NULL) return false;
    (*L)->prior = NULL;
    (*L)->next = NULL;
    return true;
}

// 后插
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

// 头插
bool InsertHead(DLinkList L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    return InsertNextDNode(L, s);
}

// ========== 遍历（带头结点） ==========
/*后向（Forward） = 向"后面"走，即沿着 next 指针指向的方向
前向（Backward） = 向"前面"走，即沿着 prior 指针指向的方向*/
// 后向遍历
void ForwardTraversal(DLinkList L) {
    DNode *p = L->next;
    printf("后向遍历：");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 前向遍历（跳过头结点）
void BackwardTraversal(DLinkList L) {
    DNode *p = L;
    while (p->next != NULL) {
        p = p->next;
    }
    printf("前向遍历：");
    while (p->prior != NULL) {  // 跳过头结点
        printf("%d ", p->data);
        p = p->prior;
    }
    printf("\n");
}

// 前向遍历（另一种写法）
void BackwardTraversal2(DLinkList L) {
    DNode *p = L;
    while (p->next != NULL) {
        p = p->next;
    }
    printf("前向遍历2：");
    while (p != L) {  // 跳过头结点
        printf("%d ", p->data);
        p = p->prior;
    }
    printf("\n");
}
// 显示原始链表（带箭头）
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

int main() {
    DLinkList L;
    InitDLinkList(&L);
    
    // 插入数据
    printf("插入数据：10, 20, 30, 40, 50（头插法）\n");
    InsertHead(L, 10);
    InsertHead(L, 20);
    InsertHead(L, 30);
    InsertHead(L, 40);
    InsertHead(L, 50);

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