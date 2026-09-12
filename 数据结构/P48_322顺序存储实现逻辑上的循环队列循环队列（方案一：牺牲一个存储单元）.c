#include <stdio.h>
#include <stdbool.h>

#define MaxSize 10  // 定义队列中元素的最大个数

// 顺序队列定义
typedef struct {
    int data[MaxSize];  // 静态数组存放队列元素
    int front, rear;    // 队头指针和队尾指针
} SqQueue;

// ========== 初始化 ==========
void InitQueue(SqQueue *Q) {
    Q->front = 0;
    Q->rear = 0;  // 初始时队头、队尾指针指向0
}

// 判断队列是否为空
bool QueueEmpty(SqQueue Q) {
    return Q.rear == Q.front;  // 队空条件
}

// 判断队列是否已满（方案一：牺牲一个存储单元）
bool QueueFull(SqQueue Q) {
    return (Q.rear + 1) % MaxSize == Q.front;
}

// ========== 入队 ==========
bool EnQueue(SqQueue *Q, int x) {
    if ((Q->rear + 1) % MaxSize == Q->front) {  // 队满则报错
        printf("队列已满，无法入队\n");
        return false;
    }
    Q->data[Q->rear] = x;  // 新元素插入队尾
    Q->rear = (Q->rear + 1) % MaxSize;  // 队尾指针加1取模
    return true;
}

// ========== 出队 ==========
bool DeQueue(SqQueue *Q, int *x) {
    if (Q->rear == Q->front) {  // 队空则报错
        printf("队列为空，无法出队\n");
        return false;
    }
    *x = Q->data[Q->front];  // 取出队头元素
    Q->front = (Q->front + 1) % MaxSize;  // 队头指针加1取模
    return true;
}

// ========== 获取队头元素 ==========
bool GetHead(SqQueue Q, int *x) {
    if (Q.rear == Q.front) {
        printf("队列为空\n");
        return false;
    }
    *x = Q.data[Q.front];
    return true;
}

// ========== 获取队列元素个数 ==========
int QueueLength(SqQueue Q) {
    return (Q.rear + MaxSize - Q.front) % MaxSize;
}

// ========== 遍历 ==========
void PrintQueue(SqQueue Q) {
    if (Q.rear == Q.front) {
        printf("空队列\n");
        return;
    }
    printf("队头->队尾：");
    int i = Q.front;
    while (i != Q.rear) {
        printf("%d ", Q.data[i]);
        i = (i + 1) % MaxSize;
    }
    printf("\n");
}

// ========== 主函数测试 ==========
int main() {
    SqQueue Q;
    InitQueue(&Q);

    printf("=== 循环队列测试（方案一） ===\n\n");

    printf("入队：10, 20, 30, 40, 50\n");
    EnQueue(&Q, 10);
    EnQueue(&Q, 20);
    EnQueue(&Q, 30);
    EnQueue(&Q, 40);
    EnQueue(&Q, 50);
    PrintQueue(Q);
    printf("队列元素个数：%d\n\n", QueueLength(Q));

    int e;
    GetHead(Q, &e);
    printf("队头元素：%d\n\n", e);

    printf("出队\n");
    DeQueue(&Q, &e);
    printf("出队元素：%d\n", e);
    PrintQueue(Q);
    printf("队列元素个数：%d\n\n", QueueLength(Q));

    printf("继续入队：60, 70\n");
    EnQueue(&Q, 60);
    EnQueue(&Q, 70);
    PrintQueue(Q);
    printf("队列元素个数：%d\n\n", QueueLength(Q));

    return 0;
}