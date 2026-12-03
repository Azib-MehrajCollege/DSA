#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct Dlist {
    Node* head;
    int size;
} Dlist;

void newdlist(Dlist* dlist) {
    dlist->head = NULL;
    dlist->size = 0;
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

void traversalFwd(Dlist* dlist) {
    Node* p = dlist->head;
    printf("NULL<->");
    while (p != NULL) {
        printf("%d<->", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

void traversalBkwd(Dlist* dlist) {
    if (dlist->head == NULL) {
        printf("NULL\n");
        return;
    }
    Node* p = dlist->head;
    while (p->next != NULL) {
        p = p->next;
    }
    printf("NULL<->");
    while (p != NULL) {
        printf("%d<->", p->data);
        p = p->prev;
    }
    printf("NULL\n");
}

void push_front(Dlist* dlist, int val) {
    Node* node = newNode(val);
    dlist->size++;
    if (dlist->head == NULL) {
        dlist->head = node;
        return;
    }
    node->next = dlist->head;
    dlist->head->prev = node;
    dlist->head = node;
}

void push_back(Dlist* dlist, int val) {
    Node* node = newNode(val);
    dlist->size++;
    if (dlist->head == NULL) {
        dlist->head = node;
        return;
    }
    Node* p = dlist->head;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = node;
    node->prev = p;
}

void pop_front(Dlist* dlist) {
    if (!dlist->head) {
        printf("Empty dlist.\n");
        return;
    }
    Node* dummy = dlist->head;
    dlist->head = dlist->head->next;
    if (dlist->head != NULL) {
        dlist->head->prev = NULL;
    }
    free(dummy);
    dlist->size--;
}

void pop_back(Dlist* dlist) {
    if (!dlist->head) {
        printf("Empty dlist.\n");
        return;
    }
    if (dlist->head->next == NULL) {
        free(dlist->head);
        dlist->head = NULL;
        dlist->size--;
        return;
    }
    Node* p = dlist->head;
    while (p->next != NULL) {
        p = p->next;
    }
    p->prev->next = NULL;
    free(p);
    dlist->size--;
}

void insert_at(Dlist* dlist, int val, int pos) {
    if (pos < 0 || pos > dlist->size) {
        printf("Invalid position.\n");
        return;
    }
    if (pos == 0) {
        push_front(dlist, val);
        return;
    }
    if (pos == dlist->size) {
        push_back(dlist, val);
        return;
    }
    Node* node = newNode(val);
    Node* p = dlist->head;
    for (int i = 0; i < pos - 1; i++) {
        p = p->next;
    }
    node->next = p->next;
    node->prev = p;
    p->next->prev = node;
    p->next = node;
    dlist->size++;
}

void delete_at(Dlist* dlist, int pos) {
    if (!dlist->head) {
        printf("Empty dlist.\n");
        return;
    }
    if (pos < 0 || pos >= dlist->size) {
        printf("Invalid position.\n");
        return;
    }
    if (pos == 0) {
        pop_front(dlist);
        return;
    }
    if (pos == dlist->size - 1) {
        pop_back(dlist);
        return;
    }
    Node* p = dlist->head;
    for (int i = 0; i < pos; i++) {
        p = p->next;
    }
    p->prev->next = p->next;
    p->next->prev = p->prev;
    free(p);
    dlist->size--;
}

// Helper to free allocated nodes before exit
void freedlist(Dlist* dlist) {
    while (dlist->head != NULL) {
        pop_front(dlist);
    }
}

int main() {
    Dlist ll;
    newdlist(&ll);
    push_front(&ll, 10);
    push_front(&ll, 20);
    push_front(&ll, 30);
    push_back(&ll, 40);
    insert_at(&ll, 25, 2);
    delete_at(&ll, 2);
    traversalFwd(&ll);
    traversalBkwd(&ll);
    freedlist(&ll);
return 0;
}