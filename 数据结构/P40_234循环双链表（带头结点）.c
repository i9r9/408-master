#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 循环双链表结点定义
typedef struct DNode {
    int data;
    struct DNode *prior;
    struct DNode *next;
} DNode, *DLinkList;

// ========== 初始化（带头结点） ==========
bool InitDLinkList(DLinkList *L) {
    *L = (DNode*)malloc(sizeof(DNode));
    if (*L == NULL) return false;
    (*L)->prior = *L;  // 头结点的prior指向头结点
    (*L)->next = *L;   // 头结点的next指向头结点
    return true;
}

// 判断循环双链表是否为空
bool Empty(DLinkList L) {
    return L->next == L;
}

// 判断结点p是否为循环双链表的表尾结点
bool isTail(DLinkList L, DNode *p) {
    return p->next == L;
}

// ========== 插入 ==========

// 在p结点之后插入s结点（后插）
bool InsertNextDNode(DNode *p, DNode *s) {
    if (p == NULL || s == NULL) return false;
    
    s->next = p->next;
    p->next->prior = s;  // 循环双链表不需要判空，p->next一定不为NULL
    s->prior = p;
    p->next = s;
    return true;
}

// 在p结点之前插入s结点（前插）
bool InsertPriorDNode(DNode *p, DNode *s) {
    if (p == NULL || s == NULL) return false;
    
    s->prior = p->prior;
    p->prior->next = s;  // 循环双链表不需要判空，p->prior一定不为NULL
    s->next = p;
    p->prior = s;
    return true;
}

// 头插法
bool InsertHead(DLinkList L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    return InsertNextDNode(L, s);  // 在头结点之后插入
}

// 尾插法
bool InsertTail(DLinkList L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    return InsertPriorDNode(L, s);  // 在头结点之前插入（即尾结点之后）
}

// 按位序插入
bool ListInsert(DLinkList L, int i, int e) {
    if (i < 1) return false;
    
    DNode *p = L;
    int j = 0;
    while (p->next != L && j < i - 1) {
        p = p->next;
        j++;
    }
    if (j != i - 1) return false;
    
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    return InsertNextDNode(p, s);
}

// ========== 删除 ==========

// 删除p结点的后继结点
bool DeleteNextDNode(DNode *p) {
    if (p == NULL) return false;
    if (p->next == p) return false;  // 只有一个头结点，没有后继可删
    
    DNode *q = p->next;
    p->next = q->next;
    q->next->prior = p;
    free(q);
    return true;
}

// 按位序删除
bool ListDelete(DLinkList L, int i, int *e) {
    if (i < 1 || L->next == L) return false;
    
    DNode *p = L;
    int j = 0;
    while (p->next != L && j < i - 1) {
        p = p->next;
        j++;
    }
    if (j != i - 1 || p->next == L) return false;
    
    DNode *q = p->next;
    *e = q->data;
    p->next = q->next;
    q->next->prior = p;
    free(q);
    return true;
}

// ========== 遍历 ==========

// 后向遍历
void ForwardTraversal(DLinkList L) {
    if (L->next == L) {
        printf("空链表\n");
        return;
    }
    
    DNode *p = L->next;
    printf("沿next从前往后：");
    while (p != L) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 前向遍历
void BackwardTraversal(DLinkList L) {
    if (L->next == L) {
        printf("空链表\n");
        return;
    }
    
    DNode *p = L->prior;  // 从尾结点开始
    printf("沿prior从后往前：");
    while (p != L) {
        printf("%d ", p->data);
        p = p->prior;
    }
    printf("\n");
}

// 显示链表
void PrintList(DLinkList L) {
    if (L->next == L) {
        printf("空链表\n");
        return;
    }
    
    DNode *p = L->next;
    while (p != L) {
        printf("%d", p->data);
        if (p->next != L) printf("<->");
        p = p->next;
    }
    printf("<->(回到头)\n");
}

// ========== 查找 ==========

DNode* LocateElem(DLinkList L, int e) {
    DNode *p = L->next;
    while (p != L && p->data != e) {
        p = p->next;
    }
    return (p != L) ? p : NULL;
}

// ========== 销毁 ==========

void DestroyList(DLinkList *L) {
    DNode *p = (*L)->next;
    while (p != *L) {
        DNode *q = p->next;
        free(p);
        p = q;
    }
    free(*L);
    *L = NULL;
}

// ========== 主函数 ==========

int main() {
    DLinkList L;
    InitDLinkList(&L);
    
    printf("头插：10,20,30\n");
    InsertHead(L, 10);
    InsertHead(L, 20);
    InsertHead(L, 30);
    PrintList(L);  // 30<->20<->10<->(回到头)
    
    printf("\n尾插：40,50\n");
    InsertTail(L, 40);
    InsertTail(L, 50);
    PrintList(L);  // 30<->20<->10<->40<->50<->(回到头)
    
    printf("\n后向遍历：");
    ForwardTraversal(L);   // 30 20 10 40 50
    
    printf("前向遍历：");
    BackwardTraversal(L);  // 50 40 10 20 30
    
    printf("\n第3位插入100\n");
    ListInsert(L, 3, 100);
    PrintList(L);  // 30<->20<->100<->10<->40<->50<->(回到头)
    
    printf("\n删除第4位\n");
    int e;
    ListDelete(L, 4, &e);
    printf("删除：%d\n", e);
    PrintList(L);  // 30<->20<->100<->40<->50<->(回到头)
    
    DestroyList(&L);
    return 0;
}