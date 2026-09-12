#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode* next;
} LNode, *LinkList;

// 头插法建立单链表（带头结点）
LinkList List_HeadInsert(LinkList* L) { //逆向建立单链表
    LNode* s;  // 声明s，用于指向新创建的结点
    int x;

    *L = (LinkList)malloc(sizeof(LNode));  // 创建头结点
    (*L)->next = NULL;  // 初始为空链表防止有脏数据（不管是头插法还是尾插法要初始化一个单链表的时候都先把头指针指向NULL）

    printf("请输入元素（输入9999结束）:\n");
    scanf("%d", &x);  // 输入结点的值
    while (x != 9999) {  // 输入9999表示结束
        s = (LNode*)malloc(sizeof(LNode));  // 创建新结点
        s->data = x;
        s->next = (*L)->next;  // 新结点指向原第一个结点
        (*L)->next = s;  // 将新结点插入表中，L为头指针
        scanf("%d", &x);
    }
    return *L;
}
/*输入: 10 16 27 9999

1. 初始: L → 头 → NULL

2. 插入10: L → 头 → 10 → NULL
   (s->next = L->next; L->next = s;)

3. 插入16: L → 头 → 16 → 10 → NULL
   (s->next = L->next; L->next = s;)

4. 插入27: L → 头 → 27 → 16 → 10 → NULL
   (s->next = L->next; L->next = s;)*/

// 打印链表
void printList(LinkList L) {
    LNode* p = L->next;  // 跳过头结点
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

    List_HeadInsert(&L);
    printf("链表: ");
    printList(L);

    freeList(L);
    return 0;
}