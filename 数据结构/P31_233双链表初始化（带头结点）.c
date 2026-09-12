#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int ElemType;

// 双链表结点结构
typedef struct DNode {
    ElemType data;           // 数据域
    struct DNode* prior;     // 前驱指针
    struct DNode* next;      // 后继指针
} DNode, *DLinkList;

// ============================================
// 初始化双链表（带头结点）
// ============================================
bool InitDLinkList(DLinkList* L) {
    *L = (DNode*)malloc(sizeof(DNode));  // 分配一个头结点
    if (*L == NULL)  // 内存不足，分配失败
        return false;
    (*L)->prior = NULL;  // 头结点的 prior 永远指向 NULL
    (*L)->next = NULL;   // 头结点之后暂时还没有节点
    return true;
}

// ============================================
// 判断双链表是否为空（带头结点）
// ============================================
bool Empty(DLinkList L) {
    if (L->next == NULL) {
        return true;
    }
    else {
        return false;
    }

}

// ============================================
// 主函数测试
// ============================================
int main() {
    DLinkList L;

    if (InitDLinkList(&L)) {
        printf("双链表初始化成功！\n");

        if (Empty(L)) {
            printf("当前双链表为空\n");
        }
    }

    // 释放链表内存
    free(L);
    return 0;
}