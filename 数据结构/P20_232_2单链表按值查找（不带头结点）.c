#include <stdio.h>
#include <stdlib.h>

typedef struct LNode {
    int data;
    struct LNode* next;
} LNode, *LinkList;

// 创建空链表（不带头结点）  // 修改：返回NULL
LinkList createList() {
    return NULL;  // 修改
}

// 头插法（不带头结点）  // 修改：参数改为二级指针
void insertHead(LinkList* head, int data) {  // 修改
    LNode* newNode = (LNode*)malloc(sizeof(LNode));
    newNode->data = data;
    newNode->next = *head;  // 修改：指向原来的头结点
    *head = newNode;  // 修改：头指针指向新结点
}

// 按值查找，找到数据域==e的结点（不带头结点）
LNode* LocateElem(LinkList L, int e) {
    LNode* p = L;  // 修改：从L开始，不是L->next p指向第一个结点（不带头结点，直接从L开始）
    while (p != NULL && p->data != e)
        p = p->next;
    return p;  // 找到返回结点指针，未找到返回NULL
}

// 打印链表（不带头结点）
void printList(LinkList head) {
    LNode* p = head;  // 修改：从head开始，不是head->next
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

// 释放链表内存（不带头结点）
void freeList(LinkList head) {
    LNode* p = head;  // 修改：从head开始，不是head->next
    while (p) {
        LNode* temp = p;
        p = p->next;
        free(temp);
    }
}

int main() {
    LinkList head = createList();

    // 插入数据 5, 8, 10, 2
    insertHead(&head, 2);  // 修改：传地址
    insertHead(&head, 10);  // 修改
    insertHead(&head, 8);   // 修改
    insertHead(&head, 5);   // 修改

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