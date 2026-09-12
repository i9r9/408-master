#include <stdio.h>
#include <stdbool.h>

#define MaxSize 10

typedef struct {
    int data[MaxSize];
    int front;  // 队头指针，指向队头元素
    int rear;   // 队尾指针，指向队尾元素
} SqQueue;

// ========== 初始化 ==========
void InitQueue(SqQueue *Q) {
    Q->front = 0;
    Q->rear = MaxSize - 1;  // 初始时 rear 指向 n-1，方便入队时先+1再存
}

// 判断队列是否为空
bool QueueEmpty(SqQueue Q) {
    return (Q.rear + 1) % MaxSize == Q.front;
}

// 判断队列是否已满
bool QueueFull(SqQueue Q) {
    return (Q.rear + 2) % MaxSize == Q.front;  // 牺牲一个存储单元
}

//牺牲一个存储单元来判断队满还是队空（还可以使用size和tag标志）
/*rear 指向队尾元素时：
- 队满时，rear 的下一个位置再下一个位置（跳过一个空位）等于 front

举例：MaxSize = 10
队满状态：
数组：[a][b][c][d][e][f][g][h][ ][i]
      ↑                      ↑  ↑
    front                   rear 空位

rear = 7, front = 0
(rear + 2) % 10 = (7 + 2) % 10 = 9
9 != 0，所以没满？

实际上队满应该是这样：
数组：[a][b][c][d][e][f][g][h][i][ ]
      ↑                      ↑
    front                   rear

rear = 8, front = 0
(rear + 2) % 10 = (8 + 2) % 10 = 0 == front ✅ 队满！*/
// ========== 入队 ==========
bool EnQueue(SqQueue *Q, int x) {
    if ((Q->rear + 2) % MaxSize == Q->front) {  // 队满
        printf("队列已满，无法入队\n");
        return false;
    }
    Q->rear = (Q->rear + 1) % MaxSize;  // 先移动指针
    Q->data[Q->rear] = x;               // 再存数据
    return true;
}

// ========== 出队 ==========
bool DeQueue(SqQueue *Q, int *x) {
    if ((Q->rear + 1) % MaxSize == Q->front) {  // 队空
        printf("队列为空，无法出队\n");
        return false;
    }
    *x = Q->data[Q->front];                    // 取队头元素
    Q->front = (Q->front + 1) % MaxSize;       // 队头指针后移
    return true;
}

// ========== 获取队头元素 ==========
bool GetHead(SqQueue Q, int *x) {
    if ((Q.rear + 1) % MaxSize == Q.front) {
        printf("队列为空\n");
        return false;
    }
    *x = Q.data[Q.front];
    return true;
}

// ========== 获取队列元素个数 ==========
int QueueLength(SqQueue Q) {
    return (Q.rear - Q.front + MaxSize) % MaxSize + 1;
}

// ========== 遍历 ==========
void PrintQueue(SqQueue Q) {
    if ((Q.rear + 1) % MaxSize == Q.front) {
        printf("空队列\n");
        return;
    }
    printf("队头->队尾：");
    int i = Q.front;
    while (i != Q.rear) {
        printf("%d ", Q.data[i]);
        i = (i + 1) % MaxSize;
    }
    printf("%d ", Q.data[Q.rear]);  // 打印队尾元素
    printf("\n");
}

// ========== 主函数测试 ==========
int main() {
    SqQueue Q;
    InitQueue(&Q);
    
    printf("=== rear指向队尾元素的循环队列 ===\n\n");
    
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