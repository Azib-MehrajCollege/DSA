#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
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
    newNode->prev = NULL;
    return newNode;
}
void traversalFwd(List* list) {
    Node* p = list->head;
    printf("NULL<->");
    while (p != NULL) {
        printf("%d<->", p->data);
        p = p->next;
    }
    printf("NULL\n");
}
void traversalBkwd(List* list) {
    Node* p = list->head;
    while(p->next!=NULL) {
        p=p->next;
    }
    printf("NULL<->");
    while (p != NULL) {
        printf("%d<->", p->data);
        p = p->prev;
    }
    printf("NULL\n");
}
void push_front(List* list,int val) {
    Node* node = newNode(val);
    list->size ++;
    if(list->head == NULL) {
        list->head = node;
        return;
    }
    node->next = list->head;
    list->head->prev =  node;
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
    node->prev=p;
}
void pop_front(List* list) {
    if (!list->head) {
        printf("Empty list.\n");
        return;
    }
    Node* dummy = list->head;
    list->head = list->head->next;
    list->head->prev = NULL;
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
    while (p->next != NULL) {
        p = p->next;
    }
    p->prev->next = NULL;
    free(p);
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
    node->prev = p;
    p->next->prev = node;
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
    if (pos == list->size - 1) {
        pop_back(list);
        return;
    }
    Node* p = list->head;
    for (int i = 0; i < pos; i++) {
        p = p->next;
    }
    p->prev->next = p->next;
    p->next->prev = p->prev;
    free(p);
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
    traversalFwd(&ll);
    traversalBkwd(&ll);
    return 0;
}