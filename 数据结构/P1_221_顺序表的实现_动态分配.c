#include <stdio.h>
#include <stdlib.h>
#define InitSize 10    // 顺序表初始容量

// 顺序表结构体
typedef struct {
    int *data;      // 指向动态分配的数组
    int MaxSize;    // 最大容量
    int length;     // 当前长度
} SeqList;

// 初始化一个动态分配的顺序表
void InitList(SeqList *L)
{
    //用malloc函数申请一片连续的存储空间
    L->data = (int *)malloc(InitSize * sizeof(int));
    if (L->data == NULL)
    {
        printf("内存分配失败！\n");
        exit(1);
    }
    L->length = 0;
    L->MaxSize = InitSize;
}

// 增加动态数组的长度（malloc和free包含在了stdlib.h这个头文件中）
void IncreaseSize(SeqList *L, int len)
{
    int *p = L->data;   // 保存原数组地址
    L->data = (int *)malloc((L->MaxSize + len) * sizeof(int));
    if (L->data == NULL)
    {
        printf("内存分配失败！\n");
        exit(1);
    }

    // 拷贝原数据
    for (int i = 0; i < L->length; i++)
    {
        L->data[i] = p[i];       //将数据复制到新的区域
    }
    L->MaxSize += len;           //顺序表最大长度增加len
    free(p);                     //释放原来的内存空间
}

int main()
{
    SeqList L;   //声明一个顺序表
    // 初始化
    InitList(&L);

    printf("初始化成功！\n");
    printf("长度：%d\n", L.length);
    printf("容量：%d\n", L.MaxSize);

    // 扩容5个元素
    IncreaseSize(&L, 5);

    printf("扩容后容量：%d\n", L.MaxSize);

    // 使用结束后释放内存
    free(L.data);

    return 0;
}