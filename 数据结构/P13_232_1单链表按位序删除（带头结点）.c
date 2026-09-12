#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

// 按位序删除（带头结点）
bool ListDelete(LinkList *L, int i, ElemType *e) {
    if (i < 1)
        return false;

    LNode *p;          // 指针p指向当前扫描到的结点
    int j = 0;         // 当前p指向的是第几个结点
    p = *L;            // L指向头结点，头结点是第0个结点（不存放数据）

    while (p != NULL && j < i - 1) {  // 循环找到第 i-1 个结点
        p = p->next;
        j++;
    }

    if (p == NULL)      // i值不合法
        return false;
    if (p->next == NULL) // 第i-1个结点之后已无其他结点
        return false;

    LNode *q = p->next;  // 令q指向被删除结点
    *e = q->data;        // 用e返回元素的值
    p->next = q->next;   // 将*q结点从链中"断开"
    free(q);             // 释放结点的存储空间
    return true;         // 删除成功
}

// 初始化带头结点的链表
bool InitList(LinkList *L) {
    *L = (LNode *)malloc(sizeof(LNode));
    if (*L == NULL) return false;
    (*L)->next = NULL;
    return true;
}

// 尾插法创建链表
void CreateList(LinkList L, ElemType arr[], int n) {
    LNode *r = L;  // 尾指针
    for (int i = 0; i < n; i++) {
        LNode *s = (LNode *)malloc(sizeof(LNode));
        s->data = arr[i];
        s->next = NULL;
        r->next = s;
        r = s;
    }
}

// 打印链表
void PrintList(LinkList L) {
    LNode *p = L->next;  // 跳过头结点
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 测试主函数
int main() {
    LinkList L;
    InitList(&L);

    // 创建链表：1 -> 2 -> 3 -> 4 -> 5
    ElemType arr[] = {1, 2, 3, 4, 5};
    CreateList(L, arr, 5);

    printf("原始链表: ");
    PrintList(L);

    // 分析：如果 i = 4...
    // 循环找到第3个结点（值为3），然后删除它的后继（值为4）
    ElemType e;
    if (ListDelete(&L, 4, &e)) {
        printf("删除第4个元素成功，删除值为: %d\n", e);
        printf("删除后链表: ");
        PrintList(L);
    }

    // 释放链表内存
    LNode *p = L;
    while (p != NULL) {
        LNode *q = p;
        p = p->next;
        free(q);
    }
    /*
    最好时间复杂度：O(1) - 删除第1个元素
    最坏/平均时间复杂度：O(n) - 删除最后一个或中间元素

    思考题：不带头结点时，删除第1个元素需要特殊处理吗？
    答：需要！必须修改头指针 L 指向原第2个结点。
        带头结点则只需修改 L->next，头指针 L 本身不变。
    */
    return 0;
}