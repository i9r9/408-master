#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct LNode {
    int data;
    struct LNode *next;
} LNode, *LinkList;

// ========== 初始化（不带头结点） ==========
bool InitList(LinkList *L) {
    *L = NULL;  // 不带头结点，初始为空
    return true;
}

bool Empty(LinkList L) {
    return L == NULL;  // 不带头结点：判空看头指针是否为NULL
}

bool isTail(LinkList L, LNode *p) {
    return p->next == L;  // 不带头结点：尾结点指向头结点（第一个结点）
}

// ========== 插入（不带头结点） ==========

// 头插（需要修改头指针）
bool InsertHead(LinkList *L, int e) {
    LNode *s = (LNode*)malloc(sizeof(LNode));
    s->data = e;
    
    if (*L == NULL) {  // 空表特殊处理
        s->next = s;   // 指向自己
        *L = s;
    } else {
        // 找到尾结点
        LNode *p = *L;
        while (p->next != *L) p = p->next;
        
        s->next = *L;   // 新结点指向原头结点
        p->next = s;    // 尾结点指向新结点
        *L = s;         // 头指针指向新结点
    }
    return true;
}

// 尾插（需要修改头指针）
bool InsertTail(LinkList *L, int e) {
    LNode *s = (LNode*)malloc(sizeof(LNode));
    s->data = e;
    
    if (*L == NULL) {  // 空表特殊处理
        s->next = s;
        *L = s;
    } else {
        // 找到尾结点
        LNode *p = *L;
        while (p->next != *L) p = p->next;
        
        s->next = *L;   // 新结点指向头结点
        p->next = s;    // 尾结点指向新结点
    }
    return true;
}

// 按位插入
bool ListInsert(LinkList *L, int i, int e) {
    if (i < 1) return false;
    
    // 插入第一个位置（特殊处理）
    if (i == 1) {
        return InsertHead(L, e);
    }
    
    if (*L == NULL) return false;  // 空表且i>1
    
    LNode *p = *L;
    int j = 1;
    // 找到第i-1个结点
    while (p->next != *L && j < i - 1) {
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

// ========== 删除（不带头结点） ==========

// 删除第一个结点（特殊处理）
bool DeleteHead(LinkList *L, int *e) {
    if (*L == NULL) return false;
    
    LNode *q = *L;
    *e = q->data;
    
    if ((*L)->next == *L) {  // 只有一个结点
        *L = NULL;
    } else {
        // 找到尾结点
        LNode *p = *L;
        while (p->next != *L) p = p->next;
        
        *L = q->next;    // 头指针指向第二个结点
        p->next = *L;    // 尾结点指向新的头结点
    }
    free(q);
    return true;
}

// 按位删除
bool ListDelete(LinkList *L, int i, int *e) {
    if (i < 1 || *L == NULL) return false;
    
    // 删除第一个位置（特殊处理）
    if (i == 1) {
        return DeleteHead(L, e);
    }
    
    LNode *p = *L;
    int j = 1;
    // 找到第i-1个结点
    while (p->next != *L && j < i - 1) {
        p = p->next;
        j++;
    }
    if (j != i - 1 || p->next == *L) return false;
    
    LNode *q = p->next;
    *e = q->data;
    p->next = q->next;
    free(q);
    return true;
}

// ========== 遍历（不带头结点） ==========
void PrintList(LinkList L) {
    if (L == NULL) {
        printf("空链表\n");
        return;
    }
    
    LNode *p = L;
    printf("链表：");
    do {
        printf("%d", p->data);
        if (p->next != L) printf("->");
        p = p->next;
    } while (p != L);
    printf("->(回到头)\n");
}

// ========== 查找 ==========
LNode* LocateElem(LinkList L, int e) {
    if (L == NULL) return NULL;
    
    LNode *p = L;
    do {
        if (p->data == e) return p;
        p = p->next;
    } while (p != L);
    return NULL;
}

// ========== 销毁 ==========
void DestroyList(LinkList *L) {
    if (*L == NULL) return;
    
    LNode *p = *L;
    LNode *q;
    do {
        q = p->next;
        free(p);
        p = q;
    } while (p != *L);
    *L = NULL;
}

// ========== 主函数 ==========
int main() {
    LinkList L;
    InitList(&L);
    
    printf("头插：10,20,30\n");
    InsertHead(&L, 10);
    InsertHead(&L, 20);
    InsertHead(&L, 30);
    PrintList(L);  // 30->20->10->(回到头)
    
    printf("\n尾插：40,50\n");
    InsertTail(&L, 40);
    InsertTail(&L, 50);
    PrintList(L);  // 30->20->10->40->50->(回到头)
    
    printf("\n第3位插入100\n");
    ListInsert(&L, 3, 100);
    PrintList(L);  // 30->20->100->10->40->50->(回到头)
    
    printf("\n删除第4位\n");
    int e;
    ListDelete(&L, 4, &e);
    printf("删除：%d\n", e);
    PrintList(L);  // 30->20->100->40->50->(回到头)
    
    DestroyList(&L);
    return 0;
}