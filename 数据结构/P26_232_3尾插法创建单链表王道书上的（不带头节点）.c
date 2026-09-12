#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode* next;
} LNode, *LinkList;

// 尾插法建立单链表（不带头结点）
LinkList List_TailInsert(LinkList* L) {
    int x;
    *L = NULL;  // 修改：初始化为空链表
    LNode* s, * r = NULL;  // 修改：r为表尾指针，初始为NULL

    scanf("%d", &x);
    while (x != 9999) {
        s = (LNode*)malloc(sizeof(LNode));
        s->data = x;
        s->next = NULL;  // 新结点next先置NULL

        if (*L == NULL) {  // 修改：插入第一个结点时特殊处理
            *L = s;  // 头指针指向第一个结点
            r = s;   // 尾指针指向第一个结点
        } else {  // 修改：已有结点，正常插入尾部
            r->next = s;
            r = s;
        }
        scanf("%d", &x);
    }
    // 修改：不需要额外置NULL，因为每个结点创建时已置NULL
    return *L;
}

// 打印链表（不带头结点）
void printList(LinkList L) {
    LNode* p = L;  // 修改：直接从L开始
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

// 释放链表内存（不带头结点）
void freeList(LinkList L) {
    LNode* p = L;  // 修改：直接从L开始
    while (p) {
        LNode* temp = p;
        p = p->next;
        free(temp);
    }
}

int main() {
    LinkList L;

    printf("请输入元素（输入9999结束）:\n");
    List_TailInsert(&L);

    printf("链表: ");
    printList(L);

    freeList(L);
    return 0;
}