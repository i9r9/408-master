#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 循环双链表结点定义
typedef struct DNode {
    int data;
    struct DNode *prior;
    struct DNode *next;
} DNode, *DLinkList;

// ========== 初始化（不带头结点） ==========
bool InitDLinkList(DLinkList *L) {
    *L = NULL;  // 不带头结点，初始为空
    return true;
}

// 判断循环双链表是否为空
bool Empty(DLinkList L) {
    return L == NULL;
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
    p->next->prior = s;
    s->prior = p;
    p->next = s;
    return true;
}

// 在p结点之前插入s结点（前插）
bool InsertPriorDNode(DNode *p, DNode *s) {
    if (p == NULL || s == NULL) return false;

    s->prior = p->prior;
    p->prior->next = s;
    s->next = p;
    p->prior = s;
    return true;
}

// 头插法（不带头结点需要修改头指针）
bool InsertHead(DLinkList *L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;

    if (*L == NULL) {  // 空表特殊处理
        s->prior = s;
        s->next = s;
        *L = s;
    } else {
        s->prior = (*L)->prior;  // s的前驱指向尾结点
        s->next = *L;            // s的后继指向原头结点
        (*L)->prior->next = s;   // 尾结点的后继指向s
        (*L)->prior = s;         // 原头结点的前驱指向s
        *L = s;                  // 头指针指向s
    }
    return true;
}

// 尾插法（不带头结点需要修改头指针）
bool InsertTail(DLinkList *L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;

    if (*L == NULL) {  // 空表特殊处理
        s->prior = s;
        s->next = s;
        *L = s;
    } else {
        s->prior = (*L)->prior;  // s的前驱指向原尾结点
        s->next = *L;            // s的后继指向头结点
        (*L)->prior->next = s;   // 原尾结点的后继指向s
        (*L)->prior = s;         // 头结点的前驱指向s（新尾结点）
    }
    return true;
}

// 按位序插入
bool ListInsert(DLinkList *L, int i, int e) {
    if (i < 1) return false;

    // 插入第一个位置
    if (i == 1) {
        return InsertHead(L, e);
    }

    if (*L == NULL) return false;  // 空表且i>1

    DNode *p = *L;
    int j = 1;
    while (p->next != *L && j < i - 1) {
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
    if (p->next == p) return false;  // 只有一个结点

    DNode *q = p->next;
    p->next = q->next;
    q->next->prior = p;
    free(q);
    return true;
}

// 删除头结点（不带头结点需要修改头指针）
bool DeleteHead(DLinkList *L, int *e) {
    if (*L == NULL) return false;

    DNode *q = *L;
    *e = q->data;

    if ((*L)->next == *L) {  // 只有一个结点
        *L = NULL;
    } else {
        DNode *tail = (*L)->prior;  // 尾结点
        *L = q->next;               // 头指针指向第二个结点
        (*L)->prior = tail;         // 新头结点的前驱指向尾结点
        tail->next = *L;            // 尾结点的后继指向新头结点
    }
    free(q);
    return true;
}

// 按位序删除
bool ListDelete(DLinkList *L, int i, int *e) {
    if (i < 1 || *L == NULL) return false;

    // 删除第一个位置
    if (i == 1) {
        return DeleteHead(L, e);
    }

    DNode *p = *L;
    int j = 1;
    while (p->next != *L && j < i - 1) {
        p = p->next;
        j++;
    }
    if (j != i - 1 || p->next == *L) return false;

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
    if (L == NULL) {
        printf("空链表\n");
        return;
    }

    DNode *p = L;
    printf("沿next从前往后：");
    do {
        printf("%d ", p->data);
        p = p->next;
    } while (p != L);
    printf("\n");
}

// 前向遍历
void BackwardTraversal(DLinkList L) {
    if (L == NULL) {
        printf("空链表\n");
        return;
    }

    DNode *p = L->prior;  // 从尾结点开始
    printf("沿prior从后往前：");
    do {
        printf("%d ", p->data);
        p = p->prior;
    } while (p != L->prior);
    printf("\n");
}

// 显示链表
void PrintList(DLinkList L) {
    if (L == NULL) {
        printf("空链表\n");
        return;
    }

    DNode *p = L;
    do {
        printf("%d", p->data);
        if (p->next != L) printf("<->");
        p = p->next;
    } while (p != L);
    printf("<->(回到头)\n");
}

// ========== 查找 ==========

DNode* LocateElem(DLinkList L, int e) {
    if (L == NULL) return NULL;

    DNode *p = L;
    do {
        if (p->data == e) return p;
        p = p->next;
    } while (p != L);
    return NULL;
}

// ========== 销毁 ==========

void DestroyList(DLinkList *L) {
    if (*L == NULL) return;

    DNode *p = *L;
    DNode *q;
    do {
        q = p->next;
        free(p);
        p = q;
    } while (p != *L);
    *L = NULL;
}

// ========== 主函数 ==========

int main() {
    DLinkList L;
    InitDLinkList(&L);

    printf("头插：10,20,30\n");
    InsertHead(&L, 10);
    InsertHead(&L, 20);
    InsertHead(&L, 30);
    PrintList(L);  // 30<->20<->10<->(回到头)

    printf("\n尾插：40,50\n");
    InsertTail(&L, 40);
    InsertTail(&L, 50);
    PrintList(L);  // 30<->20<->10<->40<->50<->(回到头)

    printf("\n后向遍历：");
    ForwardTraversal(L);   // 30 20 10 40 50

    printf("前向遍历：");
    BackwardTraversal(L);  // 50 40 10 20 30

    printf("\n第3位插入100\n");
    ListInsert(&L, 3, 100);
    PrintList(L);  // 30<->20<->100<->10<->40<->50<->(回到头)

    printf("\n删除第4位\n");
    int e;
    ListDelete(&L, 4, &e);
    printf("删除：%d\n", e);
    PrintList(L);  // 30<->20<->100<->40<->50<->(回到头)

    DestroyList(&L);
    return 0;
}