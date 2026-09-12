#include <stdio.h>
#include <stdbool.h>

#define MaxSize 10

typedef struct {
    int data[MaxSize];
    int front, rear;
    int size;  // 队列当前长度
} SqQueue;

// ========== 初始化 ==========
void InitQueue(SqQueue *Q) {
    Q->front = 0;
    Q->rear = 0;
    Q->size = 0;  // 初始长度为0
}

// 判断队列是否为空
bool QueueEmpty(SqQueue Q) {
    return Q.size == 0;
}

// 判断队列是否已满
bool QueueFull(SqQueue Q) {
    return Q.size == MaxSize;
}

// ========== 入队 ==========
bool EnQueue(SqQueue *Q, int x) {
    if (Q->size == MaxSize) {  // 队满
        printf("队列已满，无法入队\n");
        return false;
    }
    Q->data[Q->rear] = x;
    Q->rear = (Q->rear + 1) % MaxSize;
    Q->size++;  // 长度+1
    return true;
}

// ========== 出队 ==========
bool DeQueue(SqQueue *Q, int *x) {
    if (Q->size == 0) {  // 队空
        printf("队列为空，无法出队\n");
        return false;
    }
    *x = Q->data[Q->front];
    Q->front = (Q->front + 1) % MaxSize;
    Q->size--;  // 长度-1
    return true;
}

// ========== 获取队头元素 ==========
bool GetHead(SqQueue Q, int *x) {
    if (Q.size == 0) {
        printf("队列为空\n");
        return false;
    }
    *x = Q.data[Q.front];
    return true;
}

// ========== 获取队列元素个数 ==========
int QueueLength(SqQueue Q) {
    return Q.size;
}

// ========== 遍历 ==========
void PrintQueue(SqQueue Q) {
    if (Q.size == 0) {
        printf("空队列\n");
        return;
    }
    printf("队头->队尾：");
    int i = Q.front;
    int count = 0;
    while (count < Q.size) {
        printf("%d ", Q.data[i]);
        i = (i + 1) % MaxSize;
        count++;
    }
    printf("\n");
}

// ========== 主函数测试 ==========
int main() {
    SqQueue Q;
    InitQueue(&Q);

    printf("=== 循环队列测试（方案二：size） ===\n\n");

    printf("入队：10, 20, 30, 40, 50\n");
    EnQueue(&Q, 10);
    EnQueue(&Q, 20);
    EnQueue(&Q, 30);
    EnQueue(&Q, 40);
    EnQueue(&Q, 50);
    PrintQueue(Q);
    printf("队列元素个数：%d\n\n", QueueLength(Q));

    int e;
    printf("出队\n");
    DeQueue(&Q, &e);
    printf("出队元素：%d\n", e);
    PrintQueue(Q);
    printf("队列元素个数：%d\n\n", QueueLength(Q));

    return 0;
}