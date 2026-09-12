#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 双链表结点定义
typedef struct DNode {
    int data;
    struct DNode *prior;
    struct DNode *next;
} DNode, *DLinkList;

// ========== 初始化（不带头结点） ==========
bool InitDLinkList(DLinkList *L) {
    *L = NULL;  // 改1：不带头结点，初始为空
    return true;
}

// ========== 插入函数 ==========
bool InsertNextDNode(DNode *p, DNode *s) {
    if (p == NULL || s == NULL) return false;

    s->next = p->next;
    if (p->next != NULL) {
        p->next->prior = s;
    }
    s->prior = p;
    p->next = s;
    return true;
}

// 改2：头插法（不带头结点需要修改头指针）
bool InsertHead(DLinkList *L, int e) {
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = e;
    s->prior = NULL;
    s->next = *L;
    if (*L != NULL) {
        (*L)->prior = s;
    }
    *L = s;
    return true;
}

// ========== 删除操作（不带头结点） ==========

// 删除p结点的后继结点（不变）
bool DeleteNextDNode(DNode *p) {
    if (p == NULL)
        return false;
    DNode *q = p->next;  // 找到p的后继结点q
    if (q == NULL)
        return false;  // p没有后继

    p->next = q->next;  // ① p的后继指向q的后继

    if (q->next != NULL) {  // ② 如果q不是最后一个结点
        q->next->prior = p;  // q的后继的前驱指向p
    }

    free(q);  // ③ 释放q结点
    return true;
}

// 改3：销毁整个双链表（不带头结点）
void DestroyList(DLinkList *L) {
    DNode *p = *L;
    while (p != NULL) {
        DNode *q = p->next;
        free(p);
        p = q;
    }
    *L = NULL;
}

// 改4：按位序删除（不带头结点需要处理i=1）
bool ListDelete(DLinkList *L, int i, int *e) {
    if (i < 1 || *L == NULL) return false;

    // 删除第一个结点（特殊处理）
    if (i == 1) {
        DNode *q = *L;
        *e = q->data;
        *L = q->next;
        if (*L != NULL) {
            (*L)->prior = NULL;
        }
        free(q);
        return true;
    }

    // 删除其他位置
    DNode *p = *L;
    int j = 1;

    // 找到第i-1个结点
    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }

    if (p == NULL || p->next == NULL) return false;

    DNode *q = p->next;  // q指向要删除的结点
    *e = q->data;

    p->next = q->next;  // ① p跳过q

    if (q->next != NULL) {  // ② 如果q不是尾结点
        q->next->prior = p;  // q的后继的前驱指向p
    }

    free(q);  // ③ 释放q
    return true;
}

// ========== 遍历（改5：不带头结点从L开始） ==========
void PrintList(DLinkList L) {
    DNode *p = L;  // 改：直接从L开始
    while (p != NULL) {
        printf("%d", p->data);
        if (p->next != NULL) {
            printf("->");
        }
        p = p->next;
    }
    printf("\n");
}

// ========== 主函数测试（改6：传地址） ==========
int main() {
    DLinkList L;
    InitDLinkList(&L);

    // 插入数据
    printf("头插法插入：10, 20, 30, 40, 50\n");
    InsertHead(&L, 10);  // 改：传地址
    InsertHead(&L, 20);
    InsertHead(&L, 30);
    InsertHead(&L, 40);
    InsertHead(&L, 50);
    PrintList(L);  // 50->40->30->20->10

    // 改7：删除头结点（删除50）
    printf("\n删除头结点（50）\n");
    // 不带头结点不能直接用DeleteNextDNode(L)，需要删除头结点
    int deleted_head;
    ListDelete(&L, 1, &deleted_head);
    printf("被删除的元素是：%d\n", deleted_head);
    PrintList(L);  // 40->30->20->10

    // 按位序删除第3个元素（删除30）
    printf("\n按位序删除第3个元素\n");
    int deleted;
    ListDelete(&L, 3, &deleted);  // 改：传地址
    printf("被删除的元素是：%d\n", deleted);
    PrintList(L);  // 40->20->10

    // 销毁链表
    printf("\n销毁链表\n");
    DestroyList(&L);  // 改：传地址
    printf("链表已销毁\n");

    return 0;
}