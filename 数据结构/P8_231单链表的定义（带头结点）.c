#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 单链表结点类型
typedef struct LNode {
    int data;               // 数据域：存放数据元素
    struct LNode *next;     // 指针域：指向下一个结点
} LNode, *LinkList;         // LNode是结点类型，LinkList是链表指针类型

// ===== 图解：带头结点的初始化 =====
//
// 头指针 L 指向头结点，头结点不存数据，指向NULL
//
// 初始化后：
// L → [头结点|next=NULL]
//      ↑
//   不存数据，只起“带头”作用

// 初始化单链表（带头结点）
bool InitList(LinkList *L) {        // 二级指针，要改头指针本身
    *L = (LNode *)malloc(sizeof(LNode));    // 分配头结点
    if (*L == NULL) {               // 内存分配失败
        return false;
    }
    (*L)->next = NULL;              // 头结点指向NULL，此时为空表
    return true;
}

// 判空（带头结点）
bool Empty(LinkList *L) {
    return ((*L)->next == NULL);       // 头结点指向NULL即为空表
}

int main() {
    LinkList L;                     // 声明头指针

    if (InitList(&L)) {             // 初始化带头结点的单链表
        printf("初始化成功！\n");
        if (Empty(&L))
            printf("链表为空\n");
    }

    // 使用结束后释放内存
    free(L);                        // 释放头结点

    return 0;
}