#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct LNode {
    int data;
    struct LNode *next;
} LNode, *LinkList;

// ========== 初始化 ==========
bool InitList(LinkList *L) {
    *L = (LNode*)malloc(sizeof(LNode));
    if (*L == NULL) return false;
    (*L)->next = *L;  // 头结点指向自己
    return true;
}

bool Empty(LinkList L) {
    return L->next == L;
}

bool isTail(LinkList L, LNode *p) {
    return p->next == L;
}

// ========== 插入 ==========
// 头插
bool InsertHead(LinkList L, int e) {
    LNode *s = (LNode*)malloc(sizeof(LNode));
    s->data = e;
    s->next = L->next;
    L->next = s;
    return true;
}

// 尾插
bool InsertTail(LinkList L, int e) {
    LNode *s = (LNode*)malloc(sizeof(LNode));
    s->data = e;
    s->next = L;
    
    LNode *p = L;
    while (p->next != L) p = p->next;
    p->next = s;
    return true;
}

// 按位插入
bool ListInsert(LinkList L, int i, int e) {
    if (i < 1) return false;
    
    LNode *p = L;
    int j = 0;
    while (p->next != L && j < i - 1) {
        p = p->next;
        j++;
    }
    if (j != i - 1) return false;
    
    LNode *s = (LNode*)malloc(sizeof(LNode));
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}

// ========== 删除 ==========
bool ListDelete(LinkList L, int i, int *e) {
    if (i < 1 || L->next == L) return false;
    
    LNode *p = L;
    int j = 0;
    while (p->next != L && j < i - 1) {
        p = p->next;
        j++;
    }
    if (j != i - 1 || p->next == L) return false;
    
    LNode *q = p->next;
    *e = q->data;
    p->next = q->next;
    free(q);
    return true;
}

// ========== 遍历 ==========
void PrintList(LinkList L) {
    if (L->next == L) {
        printf("空链表\n");
        return;
    }
    LNode *p = L->next;
    while (p != L) {
        printf("%d", p->data);
        if (p->next != L) printf("->");
        p = p->next;
    }
    printf("->(回到头)\n");
}

// ========== 查找 ==========
//经常需要对表头表尾指针进行操作可以让L指向表尾元素（要注意插入和删除的时候也需要修改L）
LNode* LocateElem(LinkList L, int e) {
    LNode *p = L->next;
    while (p != L && p->data != e) p = p->next;
    return (p != L) ? p : NULL;
}

// ========== 销毁 ==========
void DestroyList(LinkList *L) {
    LNode *p = (*L)->next;
    while (p != *L) {
        LNode *q = p->next;
        free(p);
        p = q;
    }
    free(*L);
    *L = NULL;
}

// ========== 主函数 ==========
int main() {
    LinkList L;
    InitList(&L);
    
    printf("头插：10,20,30\n");
    InsertHead(L, 10);
    InsertHead(L, 20);
    InsertHead(L, 30);
    PrintList(L);  // 30->20->10->(回到头)
    
    printf("\n尾插：40,50\n");
    InsertTail(L, 40);
    InsertTail(L, 50);
    PrintList(L);  // 30->20->10->40->50->(回到头)
    
    printf("\n第3位插入100\n");
    ListInsert(L, 3, 100);
    PrintList(L);  // 30->20->100->10->40->50->(回到头)
    
    printf("\n删除第4位\n");
    int e;
    ListDelete(L, 4, &e);
    printf("删除：%d\n", e);
    PrintList(L);  // 30->20->100->40->50->(回到头)
    
    DestroyList(&L);
    return 0;
}