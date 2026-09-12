#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 链栈结点定义
typedef struct LinkNode {
    int data;
    struct LinkNode *next;
} LinkNode, *LinkStack;

// ========== 初始化（带头结点） ==========
bool InitStack(LinkStack *S) {
    *S = (LinkNode*)malloc(sizeof(LinkNode));
    if (*S == NULL) return false;
    (*S)->next = NULL;
    return true;
}

// 判空
bool StackEmpty(LinkStack S) {
    return S->next == NULL;
}

// 判满（链栈一般不会满，除非内存不足）
bool StackFull(LinkStack S) {
    return false;  // 链栈一般不会满
}

// ========== 进栈（头插法） ==========头插法就是反复调用后插操作，在头结点之后不断插入新结点
bool Push(LinkStack S, int x) {
    LinkNode *s = (LinkNode*)malloc(sizeof(LinkNode));
    if (s == NULL) return false;  // 内存分配失败

    s->data = x;
    s->next = S->next;  // 新结点指向原第一个结点
    S->next = s;        // 头结点指向新结点
    return true;
}

// ========== 出栈（删除第一个结点） ==========
bool Pop(LinkStack S, int *x) {
    if (S->next == NULL) {  // 栈空
        printf("栈空，无法出栈\n");
        return false;
    }

    LinkNode *q = S->next;  // q指向要删除的结点
    *x = q->data;
    S->next = q->next;      // 头结点指向第二个结点
    free(q);
    return true;
}

// ========== 获取栈顶元素 ==========
bool GetTop(LinkStack S, int *x) {
    if (S->next == NULL) {
        printf("栈空\n");
        return false;
    }
    *x = S->next->data;
    return true;
}

// ========== 遍历（从栈顶到栈底） ==========
void PrintStack(LinkStack S) {
    if (S->next == NULL) {
        printf("空栈\n");
        return;
    }

    LinkNode *p = S->next;
    printf("栈顶->栈底：");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// ========== 销毁栈 ==========
void DestroyStack(LinkStack *S) {
    LinkNode *p = (*S)->next;
    while (p != NULL) {
        LinkNode *q = p->next;
        free(p);
        p = q;
    }
    free(*S);
    *S = NULL;
}

// ========== 主函数测试 ==========
int main() {
    LinkStack S;
    InitStack(&S);

    printf("=== 带头结点链栈测试 ===\n\n");

    printf("入栈：10, 20, 30, 40, 50\n");
    Push(S, 10);
    Push(S, 20);
    Push(S, 30);
    Push(S, 40);
    Push(S, 50);
    PrintStack(S);  // 栈顶->栈底：50 40 30 20 10

    int e;
    GetTop(S, &e);
    printf("栈顶元素：%d\n\n", e);

    printf("出栈\n");
    Pop(S, &e);
    printf("出栈元素：%d\n", e);
    PrintStack(S);  // 栈顶->栈底：40 30 20 10

    printf("\n继续出栈\n");
    Pop(S, &e);
    printf("出栈元素：%d\n", e);
    PrintStack(S);  // 栈顶->栈底：30 20 10

    DestroyStack(&S);
    return 0;
}