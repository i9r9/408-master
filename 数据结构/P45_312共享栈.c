#include <stdio.h>
#include <stdbool.h>

#define MaxSize 10  // 定义栈中元素的最大个数

// 共享栈定义
typedef struct {
    int data[MaxSize];  // 静态数组存放栈中元素
    int top0;           // 0号栈栈顶指针
    int top1;           // 1号栈栈顶指针
} ShStack;

// ========== 初始化 ==========
void InitStack(ShStack *S) {
    S->top0 = -1;        // 0号栈栈顶指针，-1表示栈空（从底向上）
    S->top1 = MaxSize;   // 1号栈栈顶指针，MaxSize表示栈空（从顶向下）
}

// ========== 0号栈操作 ==========

// 判断0号栈是否为空
bool Stack0Empty(ShStack S) {
    return S.top0 == -1;
}

// 判断0号栈是否满
bool Stack0Full(ShStack S) {
    return S.top0 + 1 == S.top1;  // 两个栈顶指针相邻
}

// 0号栈入栈
bool Push0(ShStack *S, int x) {
    if (S->top0 + 1 == S->top1) {  // 栈满
        printf("共享栈已满，0号栈无法入栈\n");
        return false;
    }
    S->data[++S->top0] = x;  // 先移动指针，再存数据
    return true;
}

// 0号栈出栈
bool Pop0(ShStack *S, int *x) {
    if (S->top0 == -1) {  // 栈空
        printf("0号栈空，无法出栈\n");
        return false;
    }
    *x = S->data[S->top0--];  // 先取数据，再移动指针
    return true;
}

// 读取0号栈栈顶元素
bool GetTop0(ShStack S, int *x) {
    if (S.top0 == -1) {
        printf("0号栈空\n");
        return false;
    }
    *x = S.data[S.top0];
    return true;
}

// ========== 1号栈操作 ==========

// 判断1号栈是否为空
bool Stack1Empty(ShStack S) {
    return S.top1 == MaxSize;
}

// 判断1号栈是否满
bool Stack1Full(ShStack S) {
    return S.top0 + 1 == S.top1;
}

// 1号栈入栈
bool Push1(ShStack *S, int x) {
    if (S->top0 + 1 == S->top1) {  // 栈满
        printf("共享栈已满，1号栈无法入栈\n");
        return false;
    }
    S->data[--S->top1] = x;  // 先移动指针，再存数据
    return true;
}

// 1号栈出栈
bool Pop1(ShStack *S, int *x) {
    if (S->top1 == MaxSize) {  // 栈空
        printf("1号栈空，无法出栈\n");
        return false;
    }
    *x = S->data[S->top1++];  // 先取数据，再移动指针
    return true;
}

// 读取1号栈栈顶元素
bool GetTop1(ShStack S, int *x) {
    if (S.top1 == MaxSize) {
        printf("1号栈空\n");
        return false;
    }
    *x = S.data[S.top1];
    return true;
}

// ========== 遍历 ==========

// 打印共享栈状态
void PrintStack(ShStack S) {
    printf("共享栈状态：\n");
    printf("0号栈（从底到顶）：");
    if (S.top0 == -1) {
        printf("空");
    } else {
        for (int i = 0; i <= S.top0; i++) {
            printf("%d ", S.data[i]);
        }
    }
    printf("\n");
    
    printf("1号栈（从顶到底）：");
    if (S.top1 == MaxSize) {
        printf("空");
    } else {
        for (int i = MaxSize - 1; i >= S.top1; i--) {
            printf("%d ", S.data[i]);
        }
    }
    printf("\n");
    
    printf("top0=%d, top1=%d\n\n", S.top0, S.top1);
}

// 打印整个数组（查看存储位置）
void PrintArray(ShStack S) {
    printf("数组布局（从低地址到高地址）：\n");
    for (int i = 0; i < MaxSize; i++) {
        printf("data[%d]=%d", i, S.data[i]);
        if (i == S.top0 && S.top0 != -1) printf(" ← 0号栈顶");
        if (i == S.top1 && S.top1 != MaxSize) printf(" ← 1号栈顶");
        printf("\n");
    }
    printf("top0=%d, top1=%d\n\n", S.top0, S.top1);
}

// ========== 主函数测试 ==========
int main() {
    ShStack S;
    InitStack(&S);
    
    printf("=== 共享栈测试 ===\n\n");
    
    // 0号栈入栈
    printf("0号栈入栈：10, 20, 30\n");
    Push0(&S, 10);
    Push0(&S, 20);
    Push0(&S, 30);
    PrintStack(S);
    PrintArray(S);
    
    // 1号栈入栈
    printf("1号栈入栈：100, 200, 300\n");
    Push1(&S, 100);
    Push1(&S, 200);
    Push1(&S, 300);
    PrintStack(S);
    PrintArray(S);
    
    // 读取栈顶
    int e;
    GetTop0(S, &e);
    printf("0号栈栈顶元素：%d\n", e);
    GetTop1(S, &e);
    printf("1号栈栈顶元素：%d\n\n", e);
    
    // 0号栈出栈
    printf("0号栈出栈\n");
    Pop0(&S, &e);
    printf("出栈元素：%d\n", e);
    PrintStack(S);
    
    // 1号栈出栈
    printf("1号栈出栈\n");
    Pop1(&S, &e);
    printf("出栈元素：%d\n", e);
    PrintStack(S);
    
    // 继续入栈测试（演示共享空间）
    printf("继续入栈测试（演示共享空间）：\n");
    printf("0号栈入栈：40, 50\n");
    Push0(&S, 40);
    Push0(&S, 50);
    PrintStack(S);
    
    printf("1号栈入栈：400, 500\n");
    Push1(&S, 400);
    Push1(&S, 500);
    PrintStack(S);
    
    // 测试栈满
    printf("尝试再入栈（应该失败）：\n");
    Push0(&S, 999);  // 栈满，会报错
    
    return 0;
}