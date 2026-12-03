#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int data;
    struct Node* next;
}Node;
typedef struct Stack {
    Node* top;
    int size;
}Stack;
void newStack(Stack* s) {
    s->top = NULL;
    s->size = 0;
}
Node* newNode(int val) {
    Node* newNode = malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Stack Overflow. Out of memory!\n");
        exit(1);
    }
    newNode->data = val;
    newNode->next = NULL;
    return newNode;
}
void push(Stack* s, int val) {
    Node* node = newNode(val);
    s->size++;
    if(s->top == NULL) {
        s->top = node;
        return;
    }
    node->next = s->top;
    s->top = node;
}
void pop(Stack* s) {
    if(!s->top) {
        printf("Stack Underflow! Stack is empty.\n");
        return;
    }
    Node* dummy  = s->top;
    s->top = s->top->next;
    free(dummy);
    s->size--;
}
void isEmpty(Stack* s) {
    if (!s->size) printf("Empty.\n");
    else printf("Not empty.\n");
}
void peek(const Stack* s) {
    if (!s->top) { // check for empty
        printf("Stack is empty.\n");
        return;
    }
    printf("top -> %d\n", s->top->data);
}
void traversal(Stack* s) {
    Node* p = s->top;
    while (p != NULL) {
        printf("%d->", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

int main() {
    Stack s;
    newStack(&s);
    push(&s, 2);
    push(&s, 3);
    push(&s, 4);
    isEmpty(&s);
    traversal(&s);
    pop(&s);
    traversal(&s);
    peek(&s);
    return 0;
}