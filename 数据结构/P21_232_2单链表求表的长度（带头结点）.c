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

// 求表的长度（带头结点）
int Length(LinkList L) {
    int len = 0;          // 统计表长
    LNode* p = L;
    while (p->next != NULL) {
        p = p->next;
        len++;
    }
    return len;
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
    
    int len = Length(head);
    printf("表长: %d\n", len);
    
    freeList(head);
    return 0;
}