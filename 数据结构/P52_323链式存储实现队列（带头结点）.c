#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 链队列结点定义
typedef struct LinkNode {
    int data;
    struct LinkNode *next;
} LinkNode;

// 链队列定义
typedef struct {
    LinkNode *front;  // 队头指针
    LinkNode *rear;   // 队尾指针
} LinkQueue;

// ========== 初始化（带头结点） ==========
void InitQueue(LinkQueue *Q) {
    // 初始时 front、rear 都指向头结点
    Q->front = (LinkNode*)malloc(sizeof(LinkNode));
    Q->rear = Q->front;
    Q->front->next = NULL;
}

// 判断队列是否为空（带头结点）
bool QueueEmpty(LinkQueue Q) {
    return Q.front == Q.rear;
}

// ========== 入队（带头结点） ==========
void EnQueue(LinkQueue *Q, int x) {
    LinkNode *s = (LinkNode*)malloc(sizeof(LinkNode));
    s->data = x;
    s->next = NULL;
    Q->rear->next = s;  // 新结点插入到 rear 之后
    Q->rear = s;        // 修改表尾指针
}

// ========== 出队（带头结点） ==========
bool DeQueue(LinkQueue *Q, int *x) {
    if (Q->front == Q->rear) {  // 空队
        printf("队列为空，无法出队\n");
        return false;
    }
    LinkNode *p = Q->front->next;  // p指向队头元素
    *x = p->data;                  // 用变量x返回队头元素
    Q->front->next = p->next;      // 修改头结点的 next 指针

    if (Q->rear == p) {            // 此次是最后一个结点出队
        Q->rear = Q->front;        // 修改 rear 指针指向头结点
    }
    free(p);                       // 释放结点空间
    return true;
}

// ========== 获取队头元素（带头结点） ==========
bool GetHead(LinkQueue Q, int *x) {
    if (Q.front == Q.rear) {
        printf("队列为空\n");
        return false;
    }
    *x = Q.front->next->data;
    return true;
}

// ========== 遍历 ==========
void PrintQueue(LinkQueue Q) {
    if (Q.front == Q.rear) {
        printf("空队列\n");
        return;
    }
    LinkNode *p = Q.front->next;
    printf("队头->队尾：");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}
/*
* // 统计链队列元素个数
* 方法一：遍历计数（最常用）
int QueueLength(LinkQueue Q) {
    int count = 0;
    LinkNode *p = Q.front;

    // 带头结点：从头结点的下一个开始
    p = Q.front->next;
    while (p != NULL) {
        count++;
        p = p->next;
    }
    return count;
}
方法二：添加 length 变量（推荐）
// 链队列定义（增加 length 变量）
typedef struct {
    LinkNode *front;  // 队头指针
    LinkNode *rear;   // 队尾指针
    int length;       // 队列长度
} LinkQueue;

// ========== 初始化 ==========
void InitQueue(LinkQueue *Q) {
    Q->front = (LinkNode*)malloc(sizeof(LinkNode));
    Q->rear = Q->front;
    Q->front->next = NULL;
    Q->length = 0;  // 初始长度为0
}

// ========== 入队 ==========
void EnQueue(LinkQueue *Q, int x) {
    LinkNode *s = (LinkNode*)malloc(sizeof(LinkNode));
    s->data = x;
    s->next = NULL;
    Q->rear->next = s;
    Q->rear = s;
    Q->length++;  // 入队长度+1
}

// ========== 出队 ==========
bool DeQueue(LinkQueue *Q, int *x) {
    if (Q->front == Q->rear) {
        printf("队列为空\n");
        return false;
    }
    LinkNode *p = Q->front->next;
    *x = p->data;
    Q->front->next = p->next;
    if (Q->rear == p) {
        Q->rear = Q->front;
    }
    free(p);
    Q->length--;  // 出队长度-1
    return true;
}

// ========== 获取队列长度 ==========
int QueueLength(LinkQueue Q) {
    return Q.length;  // 直接返回，O(1)
}

// ========== 主函数测试 ==========
int main() {
    LinkQueue Q;
    InitQueue(&Q);

    printf("入队：10, 20, 30\n");
    EnQueue(&Q, 10);
    EnQueue(&Q, 20);
    EnQueue(&Q, 30);
    printf("队列长度：%d\n", QueueLength(Q));  // 3

    int e;
    DeQueue(&Q, &e);
    printf("出队元素：%d\n", e);
    printf("队列长度：%d\n", QueueLength(Q));  // 2

    return 0;
}
 */
// ========== 销毁队列 ==========
void DestroyQueue(LinkQueue *Q) {
    LinkNode *p = Q->front;
    while (p != NULL) {
        LinkNode *q = p->next;
        free(p);
        p = q;
    }
    Q->front = NULL;
    Q->rear = NULL;
}

// ========== 主函数测试 ==========
int main() {
    LinkQueue Q;
    InitQueue(&Q);

    printf("=== 带头结点链队列测试 ===\n\n");

    printf("入队：10, 20, 30, 40, 50\n");
    EnQueue(&Q, 10);
    EnQueue(&Q, 20);
    EnQueue(&Q, 30);
    EnQueue(&Q, 40);
    EnQueue(&Q, 50);
    PrintQueue(Q);

    int e;
    GetHead(Q, &e);
    printf("队头元素：%d\n\n", e);

    printf("出队\n");
    DeQueue(&Q, &e);
    printf("出队元素：%d\n", e);
    PrintQueue(Q);

    printf("\n继续出队\n");
    DeQueue(&Q, &e);
    printf("出队元素：%d\n", e);
    PrintQueue(Q);

    DestroyQueue(&Q);
    return 0;
}