#include <stdio.h>
#include <stdlib.h>

#define InitSize 10

// 顺序表结构体定义（动态分配）
typedef struct {
    int *data;         // 指向动态数组的指针
    int MaxSize;       // 最大容量
    int length;        // 当前长度
} SeqList;

// 初始化（在堆区分配内存）
void InitList(SeqList *L) {
    L->data = (int*)malloc(InitSize * sizeof(int));
    if (L->data == NULL) {    // 检查分配是否成功
        printf("内存分配失败\n");
        exit(1);
    }
    L->length = 0;
    L->MaxSize = InitSize;
}

// 按位查找（时间复杂度O(1)）
int GetElem(SeqList *L, int i) {
    if (i < 1 || i > L->length) {    // 边界检查
        printf("位置非法\n");
        return -1;
    }
    return L->data[i - 1];    // 注意下标从0开始
}

int main() {
    SeqList L;
    InitList(&L);

    // 插入测试数据
    L.data[0] = 100;
    L.data[1] = 200;
    L.data[2] = 300;
    L.length = 3;

    printf("第2个元素：%d\n", GetElem(&L, 2));    // 输出200

    free(L.data);    // 释放内存
    return 0;
}