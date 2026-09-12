#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode* next;
} LNode, *LinkList;

// 初始化一个单链表（带头结点）
bool InitList(LinkList* L) {
    *L = (LNode*)malloc(sizeof(LNode));  // 分配一个头结点
    if (*L == NULL)  // 内存不足，分配失败
        return false;
    (*L)->next = NULL;  // 头结点之后暂时还没有节点
    return true;
}

// 在第 i 个位置插入元素 e（带头结点）
bool ListInsert(LinkList L, int i, ElemType e) {
    if (i < 1)
        return false;
    LNode* p = L;      // 指针p指向当前扫描到的结点
    int j = 0;         // 当前p指向的是第几个结点
    while (p != NULL && j < i - 1) {  // 循环找到第 i-1 个结点
        p = p->next;
        j++;
    }
    if (p == NULL)  // i值不合法
        return false;
    LNode* s = (LNode*)malloc(sizeof(LNode));
    s->data = e;
    s->next = p->next;
    p->next = s;  // 将结点s连到p之后
    return true;  // 插入成功
}

// 尾插法建立单链表（带头结点）
LinkList TailInsert(LinkList* L) {
    InitList(L);  // 初始化空表
    ElemType e;
    int length = 0;  // 记录链表长度

    printf("请输入要插入的元素（输入-1结束）:\n");
    while (1) {
        scanf("%d", &e);
        if (e == -1)  // 结束输入
            break;
        ListInsert(*L, length + 1, e);  // 插到尾部
        length++;
    }
    return *L;
}

// 打印链表
void printList(LinkList L) {
    LNode* p = L->next;
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

// 释放链表内存
void freeList(LinkList L) {
    LNode* p = L;
    while (p) {
        LNode* temp = p;
        p = p->next;
        free(temp);
    }
}

int main() {
    LinkList L;

    printf("使用尾插法建立单链表（带头结点）\n");
    TailInsert(&L);

    printf("链表: ");
    printList(L);

    freeList(L);
    return 0;
}