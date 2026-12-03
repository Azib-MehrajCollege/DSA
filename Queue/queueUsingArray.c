#include <stdio.h>
#include <stdbool.h>
#define MAX_SIZE 5
typedef struct Queue {
    int arr[MAX_SIZE];
    int front;
    int rear;
    int size;
} Queue;
void createQueue(Queue* q) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}
bool isEmpty(const Queue* q) {
    return q->size == 0;
}
bool isFull(const Queue* q) {
    return q->size == MAX_SIZE;
}
void enqueue(Queue* q, int val) {
    if (isFull(q)) {
        printf("Queue Overflow! Queue is full.\n");
        return;
    }
    q->rear = (q->rear + 1) % MAX_SIZE; // Wrap around to 0 when reaching MAX_SIZE
    q->arr[q->rear] = val;
    q->size++;
}

void dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue Underflow! Queue is empty.\n");
        return;
    }
    q->front = (q->front + 1) % MAX_SIZE; // Wrap around to 0 when reaching MAX_SIZE
    q->size--;
}

void peek(const Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("front -> %d\n", q->arr[q->front]);
}

void traverse(const Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty.\n");
        return;
    }
    for (int i = 0; i < q->size; i++) {
        int index = (q->front + i) % MAX_SIZE;
        printf("%d ", q->arr[index]);
    }
    printf("\n");
}

int main() {
    Queue q;
    createQueue(&q);
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    traverse(&q); 
    dequeue(&q);  
    traverse(&q); 
    peek(&q);     
    // Demonstrate circular wrap-around
    enqueue(&q, 40);
    enqueue(&q, 50);
    enqueue(&q, 60); // Wraps around into index 0
    traverse(&q);    // 20 30 40 50 60
    return 0;
}
