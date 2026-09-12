#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode* next;
} LNode, *LinkList;

// 初始化空链表（不带头结点）
bool InitList(LinkList* L) {
    *L = NULL;  // 修改（相对于带头结点）：直接设为NULL，不分配头结点
    return true;
}

// 在第 i 个位置插入元素 e（不带头结点）
bool ListInsert(LinkList* L, int i, ElemType e) {
    if (i < 1)
        return false;
    
    // 修改（相对于带头结点）：插入位置为1时需要特殊处理
    if (i == 1) {
        LNode* s = (LNode*)malloc(sizeof(LNode));
        s->data = e;
        s->next = *L;  // 新结点指向原来的第一个结点
        *L = s;        // 头指针指向新结点
        return true;
    }
    
    LNode* p = *L;     // 修改（相对于带头结点）：p指向第一个结点
    int j = 1;         // 修改（相对于带头结点）：从1开始，第1个是有效结点
    
    // 修改（相对于带头结点）：找到第 i-1 个结点
    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }
    
    if (p == NULL)  // i值不合法
        return false;
    
    LNode* s = (LNode*)malloc(sizeof(LNode));
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}

// 尾插法建立单链表（不带头结点）
LinkList TailInsert(LinkList* L) {
    InitList(L);  // 初始化空表
    ElemType e;
    int length = 0;
    
    printf("请输入要插入的元素（输入-1结束）:\n");
    while (1) {
        scanf("%d", &e);
        if (e == -1)
            break;
        ListInsert(L, length + 1, e);  // 修改（相对于带头结点）：传入L的地址
        length++;
    }
    return *L;
}

// 打印链表（不带头结点）
void printList(LinkList L) {
    LNode* p = L;          // 修改（相对于带头结点）：直接从L开始
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

// 释放链表内存（不带头结点）
void freeList(LinkList L) {
    LNode* p = L;          // 修改（相对于带头结点）：直接从L开始
    while (p) {
        LNode* temp = p;
        p = p->next;
        free(temp);
    }
}

int main() {
    LinkList L;

    printf("使用尾插法建立单链表（不带头结点）\n");
    TailInsert(&L);

    printf("链表: ");
    printList(L);

    freeList(L);
    return 0;
}