#include <stdio.h>
#include <stdlib.h>

typedef struct LNode {
    int data;
    struct LNode* next;
} LNode, *LinkList;

// 创建空链表（不带头结点）
LinkList createList() {
    return NULL;  // 修改（相对于带头结点）：不分配头结点，直接返回NULL
}

// 头插法（不带头结点）
void insertHead(LinkList* head, int data) {  // 修改（相对于带头结点）：使用二级指针
    LNode* newNode = (LNode*)malloc(sizeof(LNode));
    newNode->data = data;
    newNode->next = *head;  // 修改（相对于带头结点）：新结点指向原来的第一个结点
    *head = newNode;        // 修改（相对于带头结点）：头指针指向新结点
}

// 求表的长度（不带头结点）
int Length(LinkList L) {
    int len = 0;
    LNode* p = L;          // 修改（相对于带头结点）：p直接指向第一个结点
    while (p != NULL) {    // 修改（相对于带头结点）：直接判断p是否为NULL
        p = p->next;
        len++;
    }
    return len;
}

// 打印链表（不带头结点）
void printList(LinkList head) {
    LNode* p = head;       // 修改（相对于带头结点）：p直接指向第一个结点
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

// 释放链表内存（不带头结点）
void freeList(LinkList head) {
    LNode* p = head;       // 修改（相对于带头结点）：p直接指向第一个结点
    while (p) {
        LNode* temp = p;
        p = p->next;
        free(temp);
    }
}

int main() {
    LinkList head = createList();

    // 插入数据 5, 8, 10, 2
    insertHead(&head, 2);   // 修改（相对于带头结点）：传地址
    insertHead(&head, 10);  // 修改（相对于带头结点）：传地址
    insertHead(&head, 8);   // 修改（相对于带头结点）：传地址
    insertHead(&head, 5);   // 修改（相对于带头结点）：传地址

    printf("链表: ");
    printList(head);

    int len = Length(head);
    printf("表长: %d\n", len);

    freeList(head);
    return 0;
}