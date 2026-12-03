#include <stdio.h>
#define MAX_SIZE 100
typedef struct Stack {
    int arr[MAX_SIZE];
    int top;
} Stack;

void push(Stack* s, int val) {
    if (s->top >= MAX_SIZE) {
        printf("Stack Overflow!\n");
        return;
    }
    s->arr[s->top++] = val;
}
void pop(Stack* s) {
    if (s->top == 0) { 
        printf("Stack Underflow! Stack is empty.\n");
        return;
    }
    s->top--; 
}
void isEmpty(const Stack* s) { 
    if (s->top == 0) printf("Empty.\n");
    else printf("Not empty.\n");
}
void isFull(const Stack* s) {
    if (s->top == MAX_SIZE) printf("Full.\n");
    else printf("Not full.\n");
}
void peek(const Stack* s) {
    if (s->top == 0) { // check for empty
        printf("Stack is empty.\n");
        return;
    }
    printf("top -> %d\n", s->arr[s->top - 1]);
}
void traverse(const Stack* s) {
    for (int i = 0; i < s->top; i++) {
        printf("%d ", s->arr[i]);
    }
    printf("\n");
}

int main() {
    Stack s;
    s.top = 0;
    push(&s, 2);
    push(&s, 3);
    push(&s, 4);
    isEmpty(&s);
    traverse(&s);
    pop(&s);
    traverse(&s);
    isFull(&s);
    peek(&s);
    return 0;
}