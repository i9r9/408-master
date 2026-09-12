#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode* next;
} LNode, *LinkList;

// 头插法建立单链表（不带头结点）
LinkList List_HeadInsert(LinkList* L) {
    LNode* s;
    int x;
    
    *L = NULL;  // 修改（相对于带头结点）：不分配头结点，直接初始化为空链表
    
    printf("请输入元素（输入9999结束）:\n");
    scanf("%d", &x);
    while (x != 9999) {
        s = (LNode*)malloc(sizeof(LNode));
        s->data = x;
        s->next = *L;  // 修改（相对于带头结点）：新结点指向原第一个结点，而不是头结点的next
        *L = s;        // 修改（相对于带头结点）：头指针指向新结点，而不是修改头结点的next
        scanf("%d", &x);
    }
    return *L;
}

void printList(LinkList L) {
    LNode* p = L;  // 修改（相对于带头结点）：直接从L开始，而不是L->next
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

void freeList(LinkList L) {
    LNode* p = L;  // 修改（相对于带头结点）：直接从L开始，不需要跳过头结点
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