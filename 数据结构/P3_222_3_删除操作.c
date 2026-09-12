#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define InitSize 10
//顺序表结构体
typedef struct {
    int *data;
    int MaxSize;
    int length;
}SeqList;

//初始化顺序表
void InitList(SeqList *L) {
    //用malloc函数申请一片连续的储存空间
    L->data = (int*)malloc(InitSize * sizeof(int));
    if (L->data == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    L->length = 0;
    L->MaxSize = InitSize;
}
//赋值函数
void SetList(SeqList *L,int *a, int n) {
    for (int i=0; i<n; i++) {
        L->data[i]=a[i];
    }
    printf("赋值成功如下：\n");
    for (int j=0; j<n;j++) {
        printf("%d  ",L->data[j]);
    }
    L->length=n;
    //printf("%d",L->length);
}
//删除操作(要改变e的值传入的参数要是e的地址所以这里使用指针型变量来接受)
bool ListDelete(SeqList *L,int i, int* e) {
    if (i<1 || i>L->length) {
        return false;
    }
    //注意这里分配的是一片连续的int类型的空间所以要用数组下标的形式访问而且要注意数组的索引是从0开始的
    //我们的序号是从1开始的所以要减1
    *e = L->data[i-1];
    for (int j=i;j<L->length;j++) {
        L->data[j-1] = L->data[j];
    }
    L->length--;//删除了一个数据所以我们要把实际存储的数据个数减1
    return true;
}

int main(void) {
    SeqList T;
    int a[InitSize]={1,2,3,4,5,6,7,8,9};
    int e = -1;
    InitList(&T);
    SetList(&T,a,9);
    //printf("%d",T.length);
    bool b = ListDelete(&T,2, &e);
    if (b==true) {
        printf("\n删除成功");
        printf("\n删除后的数值：\n");
        for (int i=0;i<T.length ;i++) {
            printf("%d  ",T.data[i]);
        }
    }
    else
    {
        printf("\n插入失败");
    }
    // 使用结束后释放内存
    free(T.data);
    return 0;
}
