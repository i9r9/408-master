#include <stdio.h>
#include <stdbool.h>

#define MaxSize 10    // 定义最大长度

typedef struct {
    int data[MaxSize]; // 用静态的"数组"存放数据元素
    int length;        // 顺序表的当前长度
} SqList;              // 顺序表的类型定义

// 初始化顺序表
void InitList(SqList *L) {
    L->length = 0;  // 初始长度为0
}

// 插入操作 —— 第二版（带健壮性检查）
bool ListInsert(SqList *L, int i, int e) {
    if (i < 1 || i > L->length + 1)    // 判断i的范围是否有效
        return false;
    if (L->length >= MaxSize)           // 当前存储空间已满，不能插入
        return false;
    for (int j = L->length; j >= i; j--) // 将第i个元素及之后的元素后移
        L->data[j] = L->data[j - 1];
    L->data[i - 1] = e;                 // 在位置i处放入e
    L->length++;                        // 长度加1
    return true;
}

// 打印顺序表
void PrintList(SqList L) {
    printf("当前顺序表：");
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("(长度=%d)\n", L.length);
}

int main() {
    SqList L;         // 声明一个顺序表
    InitList(&L);     // 初始化顺序表

    // 先插入几个元素
    printf("===== 依次插入 1, 2, 4, 5 =====\n");
    ListInsert(&L, 1, 1);  // 在位置1插入1
    ListInsert(&L, 2, 2);  // 在位置2插入2
    ListInsert(&L, 3, 4);  // 在位置3插入4
    ListInsert(&L, 4, 5);  // 在位置4插入5
    PrintList(L);

    // 测试在中间位置插入
    printf("\n===== 在位置3插入3 =====\n");
    if (ListInsert(&L, 3, 3)) {
        printf("插入成功！\n");
        PrintList(L);
    } else {
        printf("插入失败！\n");
    }

    // 测试在表头插入
    printf("\n===== 在位置1插入0 =====\n");
    if (ListInsert(&L, 1, 0)) {
        printf("插入成功！\n");
        PrintList(L);
    } else {
        printf("插入失败！\n");
    }

    // 测试在表尾插入
    printf("\n===== 在位置7插入6 =====\n");
    if (ListInsert(&L, 7, 6)) {
        printf("插入成功！\n");
        PrintList(L);
    } else {
        printf("插入失败！\n");
    }

    // 测试非法插入（位置超出范围）
    printf("\n===== 测试非法插入：在位置0插入99 =====\n");
    if (ListInsert(&L, 0, 99)) {
        printf("插入成功！\n");
        PrintList(L);
    } else {
        printf("插入失败！位置i无效\n");
    }

    // 测试空间已满的情况
    printf("\n===== 测试空间已满：继续插入 =====\n");
    // 先填满顺序表
    for (int i = 8; i <= 10; i++) {
        ListInsert(&L, i, i);
    }
    PrintList(L);
    printf("再尝试插入一个元素...\n");
    if (ListInsert(&L, 11, 99)) {
        printf("插入成功！\n");
        PrintList(L);
    } else {
        printf("插入失败！存储空间已满\n");
    }

    return 0;
}