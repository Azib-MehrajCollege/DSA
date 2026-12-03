#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int data;
    struct Node* next;
} Node;
typedef struct Queue {
    Node* front;
    Node* rear;
    int size;
} Queue;

void createQueue(Queue* q) {
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}
Node* newNode(int val) {
    Node* node = malloc(sizeof(Node));
    if (node == NULL) {
        printf("Queue Overflow. Out of memory!\n");
        exit(1);
    }
    node->data = val;
    node->next = NULL;
    return node;
}
void enqueue(Queue* q, int val) {
    Node* node = newNode(val);
    q->size++;
    if (q->rear == NULL) { // Queue empty:both front & rear point to new node
        q->front = node;
        q->rear = node;
        return;
    }
    q->rear->next = node; // Link old rear to new node
    q->rear = node;       // Update rear to the new node
}

void dequeue(Queue* q) {
    if (q->front == NULL) {
        printf("Queue Underflow! Queue is empty.\n");
        return;
    }
    Node* dummy = q->front;
    q->front = q->front->next;
    
    if (q->front == NULL) { // Queue became empty: reset rear to NULL
        q->rear = NULL;
    }
    
    free(dummy);
    q->size--;
}
void isEmpty(const Queue* q) {
    if (q->front == NULL) printf("Empty.\n");
    else printf("Not empty.\n");
}
void peek(const Queue* q) {
    if (q->front == NULL) {
        printf("Queue is empty.\n");
        return;
    }
    printf("front -> %d\n", q->front->data);
}
void traverse(const Queue* q) {
    Node* p = q->front;
    while (p != NULL) {
        printf("%d->", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

int main() {
    Queue q;
    createQueue(&q);
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    isEmpty(&q);
    traverse(&q); 
    dequeue(&q); 
    traverse(&q);
    peek(&q);     
    return 0;
}
