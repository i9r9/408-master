#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode* next;
} LNode, *LinkList;

// 尾插法建立单链表（带头结点）
/*核心思想：维护一个尾指针 r，始终指向链表的最后一个结点
每次新结点直接插入到 r 后面，然后更新 r 指向新结点*/
LinkList List_TailInsert(LinkList* L) {  // 修改：使用二级指针
    int x;  // 设ElemType为整型
    *L = (LinkList)malloc(sizeof(LNode));  // 建立头结点
    LNode* s, * r = *L;  // r为表尾指针
    scanf("%d", &x);  // 输入结点的值
    while (x != 9999) {  // 输入9999表示结束
        s = (LNode*)malloc(sizeof(LNode));
        s->data = x;
        r->next = s;
        r = s;  // r指向新的表尾结点
        scanf("%d", &x);
    }
    r->next = NULL;  // 尾结点指针置空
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

    printf("请输入元素（输入9999结束）:\n");
    List_TailInsert(&L);

    printf("链表: ");
    printList(L);

    freeList(L);
    return 0;
}