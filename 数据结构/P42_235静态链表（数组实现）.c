#include <stdio.h>
#include <stdbool.h>

#define MaxSize 10  // 最大长度

// 静态链表结点定义
typedef struct {
    int data;   // 数据域
    int next;   // 下一个结点的数组下标（-1表示NULL）
} SLinkList[MaxSize];  // 等价于 typedef struct Node SLinkList[MaxSize]

// ========== 初始化 ==========
// 初始化静态链表（带头结点）
void InitList(SLinkList L) {
    for (int i = 0; i < MaxSize; i++) {
        L[i].data = 0;
        L[i].next = -1;  // -1 表示空指针
    }
    L[0].next = -1;  // 头结点指向空
}

// 获取备用链表（空闲结点）
int GetFreeNode(SLinkList L) {
    for (int i = 1; i < MaxSize; i++) {
        if (L[i].next == -2) {  // -2 表示空闲结点
            return i;
        }
    }
    return -1;  // 没有空闲结点
}

// 初始化备用链表（将所有空闲结点连起来）
void InitFreeList(SLinkList L) {
    for (int i = 1; i < MaxSize - 1; i++) {
        L[i].next = i + 1;
    }
    L[MaxSize - 1].next = -1;  // 最后一个指向空
    L[0].next = -1;  // 头结点指向空
}

// ========== 插入 ==========

// 头插法（带头结点）
bool InsertHead(SLinkList L, int e) {
    // 1. 找一个空闲结点
    int freeNode = GetFreeNode(L);
    if (freeNode == -1) return false;  // 空间已满

    // 2. 将数据存入空闲结点
    L[freeNode].data = e;

    // 3. 插入到头结点之后
    L[freeNode].next = L[0].next;
    L[0].next = freeNode;

    return true;
}

// 在指定位置插入
bool ListInsert(SLinkList L, int i, int e) {
    if (i < 1) return false;

    // 找到第i-1个结点
    int p = 0;  // 从头结点开始
    int j = 0;
    while (p != -1 && j < i - 1) {
        p = L[p].next;
        j++;
    }
    if (p == -1) return false;  // i不合法

    // 找空闲结点
    int freeNode = GetFreeNode(L);
    if (freeNode == -1) return false;

    // 插入
    L[freeNode].data = e;
    L[freeNode].next = L[p].next;
    L[p].next = freeNode;

    return true;
}

// ========== 删除 ==========

bool ListDelete(SLinkList L, int i, int *e) {
    if (i < 1) return false;

    // 找到第i-1个结点
    int p = 0;
    int j = 0;
    while (p != -1 && j < i - 1) {
        p = L[p].next;
        j++;
    }
    if (p == -1 || L[p].next == -1) return false;

    int q = L[p].next;  // q是要删除的结点
    *e = L[q].data;
    L[p].next = L[q].next;
    L[q].next = -2;  // 标记为空闲结点

    return true;
}

// ========== 查找 ==========

// 按值查找
int LocateElem(SLinkList L, int e) {
    int p = L[0].next;  // 从第一个结点开始
    while (p != -1 && L[p].data != e) {
        p = L[p].next;
    }
    return p;  // 返回下标，-1表示未找到
}

// 按位查找
int GetElem(SLinkList L, int i) {
    if (i < 1) return -1;

    int p = L[0].next;
    int j = 1;
    while (p != -1 && j < i) {
        p = L[p].next;
        j++;
    }
    return p;  // 返回下标，-1表示未找到
}

// ========== 遍历 ==========

void PrintList(SLinkList L) {
    int p = L[0].next;
    if (p == -1) {
        printf("空链表\n");
        return;
    }

    while (p != -1) {
        printf("%d", L[p].data);
        if (L[p].next != -1) printf("->");
        p = L[p].next;
    }
    printf("\n");
}

// 打印整个数组（查看存储状态）
void PrintArray(SLinkList L) {
    printf("下标\tdata\tnext\n");
    printf("0\t%d\t%d\t(头结点)\n", L[0].data, L[0].next);
    for (int i = 1; i < MaxSize; i++) {
        printf("%d\t%d\t%d\n", i, L[i].data, L[i].next);
    }
}

// ========== 主函数 ==========

int main() {
    SLinkList L;

    // 初始化（手动设置空闲标记）
    for (int i = 0; i < MaxSize; i++) {
        L[i].data = 0;
        L[i].next = -2;  // -2 表示空闲
    }
    L[0].next = -1;  // 头结点指向空

    printf("=== 静态链表测试 ===\n\n");

    printf("头插：10, 20, 30\n");
    InsertHead(L, 10);
    InsertHead(L, 20);
    InsertHead(L, 30);
    PrintList(L);  // 30->20->10
    printf("\n");

    printf("存储状态：\n");
    PrintArray(L);
    printf("\n");

    printf("在第3位插入：100\n");
    ListInsert(L, 3, 100);
    PrintList(L);  // 30->20->100->10
    printf("\n");

    printf("删除第2位\n");
    int e;
    ListDelete(L, 2, &e);
    printf("删除的元素：%d\n", e);
    printf("下标为：%d\n",L[2].next);
    PrintList(L);  // 30->100->10
    printf("\n");

    printf("查找元素100\n");
    int pos = LocateElem(L, 100);
    if (pos != -1) {
        printf("找到，下标为：%d\n", pos);
    } else {
        printf("未找到\n");
    }

    return 0;
}