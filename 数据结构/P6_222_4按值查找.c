#include <stdio.h>
#include <stdlib.h>
#define InitSize 10
/*// ===== 关于 == 比较的说明 =====
// 1. 基本类型（int、char、double、float）：可直接用 == 比较
// 2. 结构体类型：不能直接用 ==，需单独写比较函数（如下示例）

// 示例：结构体类型需要自定义比较
typedef struct {
    int id;
    char name[20];
} Student;

// 自定义比较函数
bool isEqual(Student a, Student b) {
    return a.id == b.id;    // 按需求比较成员
    // 或 strcmp(a.name, b.name) == 0;
}*/

typedef struct {
    int *data;        // 指向动态数组的指针
    int MaxSize;      // 最大容量
    int length;       // 当前长度
} SeqList;

// 初始化顺序表
void InitList(SeqList *L) {
    L->data = (int*)malloc(InitSize * sizeof(int));
    L->length = 0;
    L->MaxSize = InitSize;
}

// 按值查找：返回第一个值为e的元素的位序，没找到返回0
int LocateElem(SeqList L, int e) {
    for (int i = 0; i < L.length; i++) {    // 遍历
        if (L.data[i] == e)                 // 比较
            return i + 1;                   // 返回位序
    }
    return 0;                               // 查找失败
}

int main() {
    SeqList L;
    InitList(&L);

    L.data[0] = 6;      // 插入数据
    L.data[1] = 2;
    L.data[2] = 9;
    L.data[3] = 4;
    L.data[4] = 9;
    L.data[5] = 3;
    L.length = 6;

    int pos = LocateElem(L, 9);
    printf("元素9的位置：%d\n", pos);    // 输出3

    free(L.data);       // 释放内存
    return 0;
}