#include <stdio.h>
#define MaxSize 10

// 顺序表结构体定义（静态分配）
typedef struct {
    int data[MaxSize];    // 静态数组存储数据
    int length;           // 当前长度
} SqList;

// 初始化顺序表
void InitList(SqList *L) {
    L->length = 0;    // 置为空表
}

// 按位查找（时间复杂度O(1)）
int GetElem(SqList *L, int i) {
    // 边界检查（位序从1开始）
    if (i < 1 || i > L->length) {
        printf("位置非法\n");
        return -1;
    }
    return L->data[i - 1];    // 下标从0开始
}

int main() {
    SqList L;
    InitList(&L);

    // 插入测试数据
    L.data[0] = 10;
    L.data[1] = 20;
    L.data[2] = 30;
    L.length = 3;

    printf("第2个元素：%d\n", GetElem(&L, 2));    // 输出20

    return 0;
}