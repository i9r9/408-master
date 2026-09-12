#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
//重要应用！！！链表的逆置
// 原链表: 10 -> 16 -> 27 -> NUL
//结果: 27 -> 16 -> 10 -> NULL
typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode* next;
} LNode, *LinkList;

// 初始化带头结点的空链表
bool InitList(LinkList* L) {
    *L = (LinkList)malloc(sizeof(LNode));
    if (*L == NULL)
        return false;
    (*L)->next = NULL;
    return true;
}

// 后插操作：在p结点之后插入元素e
bool InsertNextNode(LNode* p, ElemType e) {
    if (p == NULL)
        return false;
    LNode* s = (LNode*)malloc(sizeof(LNode));
    if (s == NULL)  // 内存分配失败
        return false;
    s->data = e;    // 用结点s保存数据元素e
    s->next = p->next;
    p->next = s;    // 将结点s连到p之后
    return true;
}

// 头插法建立单链表（带头结点）
LinkList List_HeadInsert(LinkList* L) {
    InitList(L);  // 初始化空表
    ElemType x;
    
    printf("请输入元素（输入9999结束）:\n");
    scanf("%d", &x);
    while (x != 9999) {
        InsertNextNode(*L, x);  // 在头结点之后插入元素
        scanf("%d", &x);
    }
    return *L;
}

// 打印链表（带头结点）
void printList(LinkList L) {
    LNode* p = L->next;
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

// 释放链表内存（带头结点）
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
    
    printf("使用头插法建立单链表\n");
    List_HeadInsert(&L);
    
    printf("链表: ");
    printList(L);
    
    freeList(L);
    return 0;
}