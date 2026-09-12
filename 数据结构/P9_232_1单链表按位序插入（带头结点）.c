#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct LNode{
    int data;
    struct LNode *next;
}LNode, *LinkList;

// 在第 i 个位置插入元素 e（带头结点）
bool ListInsert(LinkList *L, int i, int e){  // 改为指针形式（C语言不支持引用）
    if(i < 1)
        return false;

    LNode *p;          // 指针p指向当前扫描到的结点
    int j = 0;         // 当前p指向的是第几个结点
    p = *L;            // L指向头结点，头结点是第0个结点（不存数据）

    while (p != NULL && j < i - 1) {  // 循环找到第 i-1 个结点
        p = p->next;
        j++;
    }

    if(p == NULL)        // i值不合法
        return false;

    LNode *s = (LNode *)malloc(sizeof(LNode));
    if(s == NULL)        // 内存分配失败检查
        return false;

    s->data = e;
    s->next = p->next;
    p->next = s;         // 将结点s连到p之后
    return true;         // 插入成功
}

// 初始化带头结点的空链表
bool InitList(LinkList *L) {
    *L = (LNode *)malloc(sizeof(LNode));
    if(*L == NULL)
        return false;
    (*L)->next = NULL;
    return true;
}

// 打印链表
void PrintList(LinkList L) {
    LNode *p = L->next;
    while(p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 测试代码
int main() {
    LinkList L;
    InitList(&L);

    // 测试插入
    ListInsert(&L, 1, 10);    // 在位置1插入10
    ListInsert(&L, 2, 20);    // 在位置2插入20
    ListInsert(&L, 3, 30);    // 在位置3插入30
    ListInsert(&L, 2, 99);    // 在位置2插入99
    ListInsert(&L, 5, 88);    // 在位置5插入88（表尾）

    printf("链表元素：");
    PrintList(L);             // 输出：10 99 20 30 88

    return 0;
}