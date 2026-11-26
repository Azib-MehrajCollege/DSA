#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int data;
    struct Node* next;
}Node;
typedef struct List {
    Node* head;
    int size;
}List;
void newList(List* list) {
    list->head = NULL;
    list->size = 0;
}
Node* newNode(int val) {
    Node* newNode = malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Out of memory!\n");
        exit(1);
    }
    newNode->data = val;
    newNode->next = NULL;
    return newNode;
}
void traversal(List* list) {
    Node* p = list->head;
    while (p != NULL) {
        printf("%d->", p->data);
        p = p->next;
    }
    printf("NULL");
}
void push_front(List* list,int val) {
    Node* node = newNode(val);
    list->size ++;
    if(list->head == NULL) {
        list->head = node;
        return;
    }
    node->next = list->head;
    list->head = node;
}
void push_back(List* list,int val) {
    Node* node = newNode(val);
    list->size++;   
    if(list->head == NULL) {
        list->head = node;
        return;
    }
    Node* p = list->head;
    while (p->next!=NULL) {
        p = p->next;
    }
    p->next = node;
}
void pop_front(List* list) {
    if (!list->head) {
        printf("Empty list.\n");
        return;
    }
    Node* dummy = list->head;
    list->head = list->head->next;
    free(dummy);
    list->size--;
}
void pop_back(List* list) {
    if (!list->head) {
        printf("Empty list.\n");
        return;
    }
    if(list->head->next==NULL) {
        free(list->head);
        list->head = NULL; 
        list->size--;
        return;
    }
    Node* p = list->head;
    while (p->next->next!=NULL) {
        p = p->next;
    }
    free(p->next);
    p->next = NULL;
    list->size--;
}
void insert_at(List* list, int val, int pos) {
    if (pos < 0 || pos > list->size) {
        printf("Invalid position.\n");
        return;
    }
    if (pos==0) {
        push_front(list, val);
        return;
    }
    if (pos==list->size) {
        push_back(list, val);
        return;
    }
    Node* node = newNode(val);
    Node* p = list->head;
    for (int i = 0; i < pos - 1; i++) {
        p = p->next;
    }
    node->next = p->next;
    p->next = node;
    list->size++;
}
void delete_at(List* list, int pos) {
    if (!list->head) {
        printf("Empty list.\n");
        return;
    }
    if (pos < 0 || pos >= list->size) {
        printf("Invalid position.\n");
        return;
    }
    if (pos == 0) {
        pop_front(list);
        return;
    }
    Node* p = list->head;
    for (int i = 0; i < pos - 1; i++) {
        p = p->next;
    }
    Node* dummy = p->next;
    p->next = dummy->next;
    free(dummy);
    list->size--;
}
int main() {
    List ll;
    newList(&ll);
    push_front(&ll, 10);
    push_front(&ll, 20);
    push_front(&ll, 30);
    push_back(&ll, 40);
    insert_at(&ll,25,2);
    delete_at(&ll,2);
    traversal(&ll);
    return 0;
}