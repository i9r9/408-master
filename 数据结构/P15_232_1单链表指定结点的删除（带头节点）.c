//不是真正删除 p 本身，而是将 p 的后继结点 q 的数据复制到 p，然后删除 q。
//p 是最后一个结点	p->next == NULL，此时 p->next->data 会访问空指针，程序崩溃 ❌最多扣一分
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//typedef int ElemType;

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

// 打印链表
void printList(LinkList head) {
    LNode* p = head->next;
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

// 删除指定结点 p（仅适用于非尾结点）
bool DeleteNode(LNode* p) {
    if (p == NULL)
        return false;
    LNode* q = p->next;          // 令q指向*p的后继结点
    p->data = p->next->data;     // 和后继结点交换数据域
    p->next = q->next;           // 将*q结点从链中"断开"
    free(q);                     // 释放后继结点的存储空间
    return true;
}

// 按值查找结点
LNode* findNode(LinkList head, int target) {
    LNode* p = head->next;
    while (p) {
        if (p->data == target)
            return p;
        p = p->next;
    }
    return NULL;
}

int main() {
    LinkList head = createList();

    // 插入 1-5
    for (int i = 5; i >= 1; i--)
        insertHead(head, i);

    printf("原链表: ");
    printList(head);

    // 删除结点3
    LNode* p = findNode(head, 3);
    if (p && DeleteNode(p)) {
        printf("删除3后: ");
        printList(head);
    }

    // 删除结点4
    p = findNode(head, 4);
    if (p && DeleteNode(p)) {
        printf("删除4后: ");
        printList(head);
    }

    return 0;
}
