#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 链栈结点定义
typedef struct LinkNode {
    int data;
    struct LinkNode *next;
} LinkNode, *LinkStack;

// ========== 初始化（不带头结点） ==========
bool InitStack(LinkStack *S) {
    *S = NULL;  // 直接置空
    return true;
}

// 判空
bool StackEmpty(LinkStack S) {
    return S == NULL;
}

// 判满（链栈一般不会满）
bool StackFull(LinkStack S) {
    return false;
}

// ========== 进栈（头插法，需要修改头指针） ==========
bool Push(LinkStack *S, int x) {
    LinkNode *s = (LinkNode*)malloc(sizeof(LinkNode));
    if (s == NULL) return false;
    
    s->data = x;
    s->next = *S;  // 新结点指向原栈顶
    *S = s;        // 栈顶指向新结点
    return true;
}

// ========== 出栈（删除栈顶结点，需要修改头指针） ==========
bool Pop(LinkStack *S, int *x) {
    if (*S == NULL) {  // 栈空
        printf("栈空，无法出栈\n");
        return false;
    }
    
    LinkNode *q = *S;  // q指向栈顶结点
    *x = q->data;
    *S = q->next;      // 栈顶指向第二个结点
    free(q);
    return true;
}

// ========== 获取栈顶元素 ==========
bool GetTop(LinkStack S, int *x) {
    if (S == NULL) {
        printf("栈空\n");
        return false;
    }
    *x = S->data;
    return true;
}

// ========== 遍历（从栈顶到栈底） ==========
void PrintStack(LinkStack S) {
    if (S == NULL) {
        printf("空栈\n");
        return;
    }
    
    LinkNode *p = S;
    printf("栈顶->栈底：");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// ========== 销毁栈 ==========
void DestroyStack(LinkStack *S) {
    LinkNode *p = *S;
    while (p != NULL) {
        LinkNode *q = p->next;
        free(p);
        p = q;
    }
    *S = NULL;
}

// ========== 主函数测试 ==========
int main() {
    LinkStack S;
    InitStack(&S);
    
    printf("=== 不带头结点链栈测试（推荐） ===\n\n");
    
    printf("入栈：10, 20, 30, 40, 50\n");
    Push(&S, 10);
    Push(&S, 20);
    Push(&S, 30);
    Push(&S, 40);
    Push(&S, 50);
    PrintStack(S);  // 栈顶->栈底：50 40 30 20 10
    
    int e;
    GetTop(S, &e);
    printf("栈顶元素：%d\n\n", e);
    
    printf("出栈\n");
    Pop(&S, &e);
    printf("出栈元素：%d\n", e);
    PrintStack(S);  // 栈顶->栈底：40 30 20 10
    
    printf("\n继续出栈\n");
    Pop(&S, &e);
    printf("出栈元素：%d\n", e);
    PrintStack(S);  // 栈顶->栈底：30 20 10
    
    DestroyStack(&S);
    return 0;
}