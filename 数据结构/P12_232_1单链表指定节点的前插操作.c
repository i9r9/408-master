#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 1. 定义结点结构体（使用标准方式）
typedef struct LNode {
    int data;
    struct LNode *next;
} LNode, *LinkList;

// 2. 前插代码
// 核心思想是"偷天换日"——因为单链表无法直接找到 p 的前驱，
// 所以先在新结点 s 中存入 p 的旧数据，再把 p 的数据改为 e，
// 这样就等效于在 p 之前插入了 e。
/* 传统方法（需要头指针）：
如果要在p结点之前插入，需要遍历找到p的前驱结点，时间复杂度为O(n) */

/* 插入前：  ... -> p(x) -> y -> ...
   插入后：  ... -> p(e) -> s(x) -> y -> ...

   步骤说明：
   1. 创建新结点s，s指向p的后继y
   2. p指向s（将s插入到p之后）
   3. 将p的数据x复制到s中
   4. 将新元素e赋值给p

   最终效果：相当于在p之前插入了e，但实际物理位置是在p之后插入，
   通过交换数据实现逻辑前插 */
bool InsertPriorNode(LNode *p, int e) {
    if (p == NULL)
        return false;
    LNode *s = (LNode *)malloc(sizeof(LNode));
    if (s == NULL)
        return false;
    s->next = p->next;
    p->next = s;
    s->data = p->data;
    p->data = e;
    return true;
}

// 3. 辅助函数：创建新结点（仅用于演示）
LNode* createNode(int data) {
    LNode *node = (LNode *)malloc(sizeof(LNode));
    node->data = data;
    node->next = NULL;
    return node;
}

// 4. 辅助函数：打印链表（用于验证）
void printList(LinkList head) {  // 使用 LinkList 类型
    for (LNode *p = head; p != NULL; p = p->next) {
        printf("%d -> ", p->data);
    }
    printf("NULL\n");
}

// 5. 主函数演示
int main() {
    // 创建链表：1 -> 2 -> 3 -> NULL
    LinkList head = createNode(1);  // 使用 LinkList 类型
    head->next = createNode(2);
    head->next->next = createNode(3);

    printf("原链表: ");
    printList(head);

    // 在第二个结点（值为2）之前插入 99
    LNode *p = head->next;  // p指向值为2的结点
    bool success = InsertPriorNode(p, 99);

    if (success) {
        printf("插入后: ");
        printList(head);   // 输出: 1 -> 99 -> 2 -> 3 -> NULL
    }

    return 0;
}