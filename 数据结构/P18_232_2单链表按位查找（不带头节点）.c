#include <stdio.h>
#include <stdlib.h>

typedef struct LNode {
    int data;
    struct LNode* next;
} LNode, *LinkList;

// 创建空链表（不带头结点）
LinkList createList() {
    return NULL;
}

// 头插法（不带头结点）
void insertHead(LinkList* head, int data) {
    LNode* newNode = (LNode*)malloc(sizeof(LNode));
    newNode->data = data;
    newNode->next = *head;
    *head = newNode;
}

// 按位查找，返回第 i 个元素（不带头结点）
LNode* GetElem(LinkList L, int i) {
    if (i < 1)  // 只修改这里：i<1返回NULL
        return NULL;
    LNode* p;           // 指针p指向当前扫描到的结点
    int j = 1;          // 只修改这里：从1开始
    p = L;              // L指向第一个结点
    while (p != NULL && j < i) {  // 循环找到第 i 个结点
        p = p->next;
        j++;
    }
    return p;
}

// 打印链表
void printList(LinkList head) {
    LNode* p = head;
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

    for (int i = 5; i >= 1; i--)
        insertHead(&head, i);

    printf("链表: ");
    printList(head);

    LNode* p = GetElem(head, 3);
    printf("第3个结点的值: %d\n", p->data);

    freeList(head);
    return 0;
}