#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

// 按位序删除（不带头结点）
bool ListDelete(LinkList *L, int i, ElemType *e) {
    if (i < 1 || *L == NULL)  // i不合法或链表为空
        return false;

    LNode *p;          // 指针p指向当前扫描到的结点
    int j = 1;         // 当前p指向的是第几个结点（从1开始）
    p = *L;            // p指向第一个数据结点

    // 特殊处理：删除第1个结点
    if (i == 1) {
        *e = p->data;          // 用e返回元素的值
        *L = p->next;          // 头指针指向原第2个结点
        free(p);               // 释放结点
        return true;           // 删除成功
    }

    // 循环找到第 i-1 个结点
    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }

    if (p == NULL || p->next == NULL)  // i值不合法
        return false;

    LNode *q = p->next;  // 令q指向被删除结点
    *e = q->data;        // 用e返回元素的值
    p->next = q->next;   // 将*q结点从链中"断开"
    free(q);             // 释放结点的存储空间
    return true;         // 删除成功
}

// 初始化不带头结点的链表
bool InitList(LinkList *L) {
    *L = NULL;  // 空链表，不分配头结点
    return true;
}

// 尾插法创建链表（不带头结点）
void CreateList(LinkList *L, ElemType arr[], int n) {
    *L = NULL;  // 初始为空
    LNode *r = NULL;  // 尾指针

    for (int i = 0; i < n; i++) {
        LNode *s = (LNode *)malloc(sizeof(LNode));
        s->data = arr[i];
        s->next = NULL;

        if (*L == NULL) {  // 第一个结点
            *L = s;
            r = s;
        } else {
            r->next = s;
            r = s;
        }
    }
}

// 打印链表（不带头结点，直接从第一个数据结点开始）
void PrintList(LinkList L) {
    LNode *p = L;  // 直接从第一个数据结点开始
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 测试主函数
int main() {
    LinkList L;
    InitList(&L);

    // 创建链表：1 -> 2 -> 3 -> 4 -> 5
    ElemType arr[] = {1, 2, 3, 4, 5};
    CreateList(&L, arr, 5);

    printf("原始链表: ");
    PrintList(L);

    // 分析：如果 i = 4...
    // 循环找到第3个结点（值为3），然后删除它的后继（值为4）
    ElemType e;
    if (ListDelete(&L, 4, &e)) {
        printf("删除第4个元素成功，删除值为: %d\n", e);
        printf("删除后链表: ");
        PrintList(L);
    }

    // 测试删除第1个元素（需要特殊处理）
    if (ListDelete(&L, 1, &e)) {
        printf("删除第1个元素成功，删除值为: %d\n", e);
        printf("删除后链表: ");
        PrintList(L);
    }

    // 释放链表内存
    LNode *p = L;
    while (p != NULL) {
        LNode *q = p;
        p = p->next;
        free(q);
    }
    return 0;
}