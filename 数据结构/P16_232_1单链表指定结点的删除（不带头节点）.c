#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
/*带头结点：有额外的头结点，操作更统一，不用考虑空链表特殊处理

不带头结点：没有头结点，头指针可能变化，需要二级指针

你图片里的 DeleteNode 函数在两个版本中完全一样，因为它操作的是具体结点指针，不关心头结点是否存在。*/
typedef struct LNode {
    int data;
    struct LNode* next;
} LNode, *LinkList;

// 创建空链表（不带头结点）
LinkList createList() {
    return NULL;  // 空链表就是 NULL
}

// 头插法（不带头结点）
void insertHead(LinkList* head, int data) {
    LNode* newNode = (LNode*)malloc(sizeof(LNode));
    newNode->data = data;
    newNode->next = *head;  // 新结点指向原来的第一个结点
    *head = newNode;        // head 指向新结点
}

// 打印链表（不带头结点）
void printList(LinkList head) {
    LNode* p = head;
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

// 按值查找结点（不带头结点）
LNode* findNode(LinkList head, int target) {
    LNode* p = head;
    while (p) {
        if (p->data == target)
            return p;
        p = p->next;
    }
    return NULL;
}

int main() {
    LinkList head = createList();  // head = NULL

    // 插入 1-5
    for (int i = 5; i >= 1; i--)
        insertHead(&head, i);      // 注意传地址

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