#include <stdio.h>
#include <stdbool.h>

typedef struct LNode {
    int data;               // 数据域
    struct LNode *next;     // 指针域，指向后继结点
} LNode, *LinkList;         // LNode是结点类型，LinkList是头指针（LNode*）

// ===== 图解：为什么初始化要用二级指针 =====
//
// ❌ 不用二级指针（传值）：
// ┌─────────────┐     拷贝      ┌─────────────┐
// │ 主函数 L     │ ──────────→  │ 形参 L      │
// │ 地址：0x100  │              │ 地址：0x200 │
// │ 值：野指针   │               │ 值：野指针  │
// └─────────────┘               └─────────────┘
//                                     │
//                                     ↓ L = NULL
//                               只改了形参，主函数L不变
//
// ✅ 用二级指针（传地址）：
// ┌─────────────┐               ┌─────────────┐
// │ 主函数 L    │               │ 形参 L      │
// │ 地址：0x100 │ ←────────── │ 存的是0x100 │
// │ 值：野指针  │               │（L的地址）  │
// └─────────────┘               └─────────────┘
//                                     │
//                                     ↓ *L = NULL
//                               通过地址改主函数的L
//                               L 变成 NULL
//二级指针存储的是一级指针变量的地址，解引用一次就是找到了一级指针的地址，而地址就可以找到它对应的变量，相当于等价于这个变量。
// 初始化空链表（不带头结点）
bool InitList(LinkList *L) {    // LinkList* = LNode**，二级指针
    *L = NULL;                  // 解引用，让头指针指向NULL
    return true;
}

// 判空
bool Empty(LinkList *L) {       // 也传二级指针
    return (*L == NULL);        // 判断头指针是否为NULL
}

int main() {
    LinkList L;                 // L是LNode*类型，一级指针

    InitList(&L);               // 传L的地址 → LinkList*类型（二级指针）

    if (Empty(&L))              // 判空也传地址
        printf("链表为空\n");

    return 0;
}