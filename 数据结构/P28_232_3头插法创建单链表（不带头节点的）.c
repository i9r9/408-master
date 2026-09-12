#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode* next;
} LNode, *LinkList;

// 初始化空链表（不带头结点）
bool InitList(LinkList* L) {
    *L = NULL;  // 修改：直接设为NULL
    return true;
}

// 头插法建立单链表（不带头结点）
/*带头结点的头插法：插入位置固定是"头结点之后"，调用 InsertNextNode(*L, x) 即可。
不带头结点的头插法：插入位置是"链表最前面"，直接操作头指针即可，不需要额外的后插函数。*/
LinkList List_HeadInsert(LinkList* L) {
    InitList(L);  // 初始化为空链表
    ElemType x;

    printf("请输入元素（输入9999结束）:\n");
    scanf("%d", &x);
    while (x != 9999) {
        LNode* s = (LNode*)malloc(sizeof(LNode));  // 创建新结点
        s->data = x;
        s->next = *L;   // 修改：新结点指向原来的第一个结点
        *L = s;         // 修改：头指针指向新结点
        scanf("%d", &x);
    }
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
    
    printf("使用头插法建立单链表（不带头结点）\n");
    List_HeadInsert(&L);
    
    printf("链表: ");
    printList(L);
    
    freeList(L);
    return 0;
}