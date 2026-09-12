#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 双链表结点定义
typedef struct DNode {
    int data;
    struct DNode *prior;
    struct DNode *next;
} DNode, *DLinkList;

// ========== 初始化（带头结点） ==========
bool InitDLinkList(DLinkList *L) {
    *L = (DNode*)malloc(sizeof(DNode));
    if (*L == NULL) return false;

    (*L)->prior = NULL;
    (*L)->next = NULL;
    return true;
}

// ========== 插入函数 ==========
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

bool InsertHead(DLinkList L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    return InsertNextDNode(L, s);
}

// ========== 删除操作（带头结点） ==========

// 删除p结点的后继结点
bool DeleteNextDNode(DNode *p) {
    if (p == NULL)
        return false;
    DNode *q = p->next;  // 找到p的后继结点q
    if (q == NULL)
        return false;  // p没有后继

    p->next = q->next;  // ① p的后继指向q的后继

    if (q->next != NULL) {  // ② 如果q不是最后一个结点
        q->next->prior = p;  // q的后继的前驱指向p
    }

    free(q);  // ③ 释放q结点
    return true;
}

// 销毁整个双链表（带头结点）
void DestroyList(DLinkList *L) {
    // 循环删除头结点之后的所有数据结点
    while ((*L)->next != NULL) {
        DeleteNextDNode(*L);  // 删除头结点的后继
    }

    free(*L);  // 释放头结点
    *L = NULL; // 头指针指向NULL
}

// 按位序删除（带头结点）
bool ListDelete(DLinkList L, int i, int *e) {
    if (i < 1) return false;

    DNode *p = L;  // 从头结点开始
    int j = 0;

    // 找到第i-1个结点
    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }

    if (p == NULL || p->next == NULL) return false;

    DNode *q = p->next;  // q指向要删除的结点
    *e = q->data;

    p->next = q->next;  // ① p跳过q

    if (q->next != NULL) {  // ② 如果q不是尾结点
        q->next->prior = p;  // q的后继的前驱指向p
    }

    free(q);  // ③ 释放q
    return true;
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

    // 插入数据
    printf("头插法插入：10, 20, 30, 40, 50\n");
    InsertHead(L, 10);
    InsertHead(L, 20);
    InsertHead(L, 30);
    InsertHead(L, 40);
    InsertHead(L, 50);
    PrintList(L);  // 50->40->30->20->10

    // 删除头结点的后继（删除50）
    printf("\n删除头结点的后继（50）\n");
    DeleteNextDNode(L);
    PrintList(L);  // 40->30->20->10

    // 按位序删除第3个元素（删除30）
    printf("\n按位序删除第3个元素\n");
    int deleted;
    ListDelete(L, 3, &deleted);
    printf("被删除的元素是：%d\n", deleted);
    PrintList(L);  // 40->20->10

    // 销毁链表
    printf("\n销毁链表\n");
    DestroyList(&L);
    printf("链表已销毁\n");

    return 0;
}