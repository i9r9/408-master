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
// 初始化双链表（不带头结点）
// ============================================
bool InitDLinkList(DLinkList* L) {
    *L = NULL;  // 修改：直接设为空链表，不分配头结点
    return true;
}

// ============================================
// 判断双链表是否为空（不带头结点）
// ============================================
bool Empty(DLinkList L) {
    if (L == NULL) {
        return true;
    }
    else {
        return false;
    }  // 修改：直接判断L是否为NULL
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

    // 不带头结点没有头结点需要释放，L本身就是NULL
    // 无需free，因为L没有分配内存
    return 0;
}