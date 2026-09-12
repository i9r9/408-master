#include <stdio.h>
#include <stdbool.h>  // C99标准

#define MaxSize 10                // 定义栈中元素的最大个数

typedef struct {
    char data[MaxSize];           // 静态数组存放栈中元素
    int top;                      // 栈顶指针
} SqStack;

// 初始化栈
void InitStack(SqStack *S) {
    S->top = -1;                  // 初始化栈顶指针
}

// 判断栈是否为空
bool StackEmpty(SqStack S) {
    return S.top == -1;           // 栈空返回true
}

// 新元素入栈
bool Push(SqStack *S, char x) {
    if (S->top == MaxSize - 1)    // 栈满判断
        return false;
    S->data[++(S->top)] = x;      // 指针先加1，再入栈
    return true;
}

// 栈顶元素出栈，用x返回
bool Pop(SqStack *S, char *x) {
    if (S->top == -1)             // 栈空判断
        return false;
    *x = S->data[(S->top)--];     // 先出栈，指针再减1
    return true;
}

// 括号匹配算法
bool bracketCheck(char str[], int length) {
    SqStack S;                    // 声明一个栈
    InitStack(&S);                // 初始化一个栈
    
    for (int i = 0; i < length; i++) {
        // 扫描到左括号，入栈
        if (str[i] == '(' || str[i] == '[' || str[i] == '{') {
            Push(&S, str[i]);     // 左括号入栈
        }
        // 扫描到右括号
        else if (str[i] == ')' || str[i] == ']' || str[i] == '}') {
            // 扫描到右括号，且当前栈空 → 匹配失败
            if (StackEmpty(S))
                return false;
            
            char topElem;
            Pop(&S, &topElem);    // 栈顶元素出栈，用topElem返回
            
            // 检查括号是否匹配
            if (str[i] == ')' && topElem != '(')
                return false;
            if (str[i] == ']' && topElem != '[')
                return false;
            if (str[i] == '}' && topElem != '{')
                return false;
        }
        // 其他字符（非括号）忽略
    }
    
    // 检索完所有括号后，栈空说明匹配成功
    return StackEmpty(S);
}

// 测试
int main() {
    char test1[] = "({[]})";      // 匹配成功
    char test2[] = "({[}])";      // 匹配失败（括号类型不匹配）
    char test3[] = "((()))";      // 匹配成功
    char test4[] = "(()";         // 匹配失败（左括号多余）
    char test5[] = "())";         // 匹配失败（右括号多余）
    
    printf("test1: %d\n", bracketCheck(test1, 6));
    printf("test2: %d\n", bracketCheck(test2, 6));
    printf("test3: %d\n", bracketCheck(test3, 6));
    printf("test4: %d\n", bracketCheck(test4, 3));
    printf("test5: %d\n", bracketCheck(test5, 3));
    
    return 0;
}