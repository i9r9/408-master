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

// ========== 初始化（不带头结点） ==========
void InitQueue(LinkQueue *Q) {
    // 初始时 front、rear 都指向 NULL
    Q->front = NULL;
    Q->rear = NULL;
}

// 判断队列是否为空（不带头结点）
bool QueueEmpty(LinkQueue Q) {
    if (Q.front==NULL) {
        return true;
    }
    else {
        return false;
    }
}

// ========== 入队（不带头结点） ==========
void EnQueue(LinkQueue *Q, int x) {
    LinkNode *s = (LinkNode*)malloc(sizeof(LinkNode));
    s->data = x;
    s->next = NULL;

    if (Q->front == NULL) {  //在空队列中插入第一个元素
        Q->front = s;       //修改队头队尾指针
        Q->rear = s;
    } else {
        Q->rear->next = s;  //新结点插入到real结点之后
        Q->rear = s;        //修改rear指针
    }
}

// ========== 出队（不带头结点） ==========
bool DeQueue(LinkQueue *Q, int *x) {
    if (Q->front == NULL) {  // 空队
        printf("队列为空，无法出队\n");
        return false;
    }
    LinkNode *p = Q->front;  // p指向此次出队的结点
    *x = p->data;            // 用变量x返回队头元素
    Q->front = p->next;      // 修改 front 指针

    if (Q->rear == p) {      // 此次是最后一个结点出队
        Q->front = NULL;     // front 指向 NULL
        Q->rear = NULL;      // rear 指向 NULL
    }
    free(p);                 // 释放结点空间
    return true;
}

// ========== 获取队头元素（不带头结点） ==========
bool GetHead(LinkQueue Q, int *x) {
    if (Q.front == NULL) {
        printf("队列为空\n");
        return false;
    }
    *x = Q.front->data;
    return true;
}

// ========== 遍历 ==========
void PrintQueue(LinkQueue Q) {
    if (Q.front == NULL) {
        printf("空队列\n");
        return;
    }
    LinkNode *p = Q.front;
    printf("队头->队尾：");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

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

    printf("=== 不带头结点链队列测试 ===\n\n");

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