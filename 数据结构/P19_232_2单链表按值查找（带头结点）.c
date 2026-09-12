#include <stdio.h>
#include <stdlib.h>

typedef struct LNode {
    int data;
    struct LNode* next;
} LNode, *LinkList;

// 创建带头结点的空链表
LinkList createList() {
    LinkList head = (LinkList)malloc(sizeof(LNode));
    head->next = NULL;
    return head;
}

// 头插法
void insertHead(LinkList head, int data) {
    LNode* newNode = (LNode*)malloc(sizeof(LNode));
    newNode->data = data;
    newNode->next = head->next;
    head->next = newNode;
}

// 按值查找，找到数据域==e的结点
LNode* LocateElem(LinkList L, int e) {
    LNode* p = L->next;  // 从第1个结点开始查找数据域为e的结点
    while (p != NULL && p->data != e)
        p = p->next;
    return p;  // 找到后返回该结点指针，否则返回NULL
}

// 打印链表
void printList(LinkList head) {
    LNode* p = head->next;
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

// 释放链表内存
void freeList(LinkList head) {
    LNode* p = head;
    while (p) {
        LNode* temp = p;
        p = p->next;
        free(temp);
    }
}

int main() {
    LinkList head = createList();

    // 插入数据 5, 8, 10, 2
    insertHead(head, 2);
    insertHead(head, 10);
    insertHead(head, 8);
    insertHead(head, 5);

    printf("链表: ");
    printList(head);

    // 查找值为8的结点
    LNode* p = LocateElem(head, 8);
    if (p)
        printf("找到值为8的结点\n");
    else
        printf("未找到值为8的结点\n");

    // 查找值为7的结点
    p = LocateElem(head, 7);
    if (p)
        printf("找到值为7的结点\n");
    else
        printf("未找到值为7的结点\n");

    freeList(head);
    return 0;
}