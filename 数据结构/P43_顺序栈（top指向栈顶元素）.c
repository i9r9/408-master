#include <stdio.h>
#include <stdbool.h>

#define MaxSize 10  // 定义栈中元素的最大个数

// 顺序栈定义
typedef struct {
    int data[MaxSize];  // 静态数组存放栈中元素
    int top;            // 栈顶指针
} SqStack;

// ========== 初始化 ==========
void InitStack(SqStack *S) {
    S->top = -1;  // 初始化栈顶指针，-1表示栈空(栈顶指针要指向栈顶元素一开始栈里面是没有元素的所以不能把栈顶索引赋值为0)
}

// 判断栈空
bool StackEmpty(SqStack S) {
    return S.top == -1;
}

// 判断栈满
bool StackFull(SqStack S) {
    return S.top == MaxSize - 1;
}

// ========== 进栈（入栈） ==========
bool Push(SqStack *S, int x) {
    if (S->top == MaxSize - 1) {  // 栈满，报错
        printf("栈满，无法入栈\n");
        return false;
    }
    S->data[++S->top] = x;      // 新元素入栈
    //等价于下面S->top = S->top + 1;
    //S->data[S.top] = x;
    return true;
}

// ========== 出栈 ==========
bool Pop(SqStack *S, int *x) {
    if (S->top == -1) {  // 栈空，报错
        printf("栈空，无法出栈\n");
        return false;
    }
    *x = S->data[S->top--];  // 栈顶元素先出栈
    //等价于*x=S->data[S->top];  //栈顶元素先出栈
    //S->top = S->top -1;       //指针再减1
    return true;
}

// ========== 读栈顶元素 ==========
bool GetTop(SqStack S, int *x) {
    if (S.top == -1) {  // 栈空，报错
        printf("栈空\n");
        return false;
    }
    *x = S.data[S.top];  // x记录栈顶元素
    return true;
}

// ========== 遍历（从栈顶到栈底） ==========
void PrintStack(SqStack S) {
    if (S.top == -1) {
        printf("空栈\n");
        return;
    }
    printf("栈顶->栈底：");
    for (int i = S.top; i >= 0; i--) {
        printf("%d ", S.data[i]);
    }
    printf("\n");
}

// ========== 获取栈的大小 ==========
int StackSize(SqStack S) {
    return S.top + 1;
}

// ========== 清空栈 ==========
void ClearStack(SqStack *S) {
    S->top = -1;
}

// ========== 主函数测试 ==========
int main() {
    SqStack S;
    InitStack(&S);

    printf("=== 顺序栈测试 ===\n\n");

    // 入栈
    printf("入栈：10, 20, 30, 40, 50\n");
    Push(&S, 10);
    Push(&S, 20);
    Push(&S, 30);
    Push(&S, 40);
    Push(&S, 50);
    PrintStack(S);  // 栈顶->栈底：50 40 30 20 10
    printf("栈中元素个数：%d\n", StackSize(S));

    // 读栈顶
    int topElem;
    GetTop(S, &topElem);
    printf("栈顶元素：%d\n\n", topElem);

    // 出栈
    printf("出栈\n");
    int e;
    Pop(&S, &e);
    printf("出栈元素：%d\n", e);
    PrintStack(S);  // 栈顶->栈底：40 30 20 10
    printf("栈中元素个数：%d\n\n", StackSize(S));

    // 继续出栈
    printf("继续出栈：\n");
    Pop(&S, &e);
    printf("出栈元素：%d\n", e);
    PrintStack(S);  // 栈顶->栈底：30 20 10

    return 0;
}