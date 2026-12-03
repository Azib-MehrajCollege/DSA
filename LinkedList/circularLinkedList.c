#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct clist {
    Node* head;
    int size;
} Clist;

void newclist(Clist* clist) {
    clist->head = NULL;
    clist->size = 0;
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

void traversal(Clist* clist) {
    if (clist->head == NULL) {
        printf("NULL\n");
        return;
    }
    Node* p = clist->head;
    do {
        printf("%d->", p->data);
        p = p->next;
    } while (p != clist->head);
    printf("(head: %d)\n", clist->head->data);
}

void push_front(Clist* clist, int val) {
    Node* node = newNode(val);
    clist->size++;
    if (clist->head == NULL) {
        clist->head = node;
        node->next = clist->head; 
        return;
    }
    Node* p = clist->head;
    while (p->next != clist->head) {
        p = p->next;
    }
    node->next = clist->head;
    p->next = node;
    clist->head = node;
}

void push_back(Clist* clist, int val) {
    Node* node = newNode(val);
    clist->size++;
    if (clist->head == NULL) {
        clist->head = node;
        node->next = clist->head; 
        return;
    }
    Node* p = clist->head;
    while (p->next != clist->head) {
        p = p->next;
    }
    p->next = node;
    node->next = clist->head;
}

void pop_front(Clist* clist) {
    if (!clist->head) {
        printf("Empty clist.\n");
        return;
    }
    // Single node case
    if (clist->head->next == clist->head) {
        free(clist->head);
        clist->head = NULL;
        clist->size--;
        return;
    }
    Node* last = clist->head;
    while (last->next != clist->head) {
        last = last->next;
    }
    Node* dummy = clist->head;
    clist->head = clist->head->next;
    last->next = clist->head;
    free(dummy);
    clist->size--;
}

void pop_back(Clist* clist) {
    if (!clist->head) {
        printf("Empty clist.\n");
        return;
    }
    // Single node case
    if (clist->head->next == clist->head) {
        free(clist->head);
        clist->head = NULL;
        clist->size--;
        return;
    }
    Node* p = clist->head;
    while (p->next->next != clist->head) {
        p = p->next;
    }
    free(p->next);
    p->next = clist->head;
    clist->size--;
}

void insert_at(Clist* clist, int val, int pos) {
    if (pos < 0 || pos > clist->size) {
        printf("Invalid position.\n");
        return;
    }
    if (pos == 0) {
        push_front(clist, val);
        return;
    }
    if (pos == clist->size) {
        push_back(clist, val);
        return;
    }
    Node* node = newNode(val);
    Node* p = clist->head;
    for (int i = 0; i < pos - 1; i++) {
        p = p->next;
    }
    node->next = p->next;
    p->next = node;
    clist->size++;
}

void delete_at(Clist* clist, int pos) {
    if (!clist->head) {
        printf("Empty clist.\n");
        return;
    }
    if (pos < 0 || pos >= clist->size) {
        printf("Invalid position.\n");
        return;
    }
    if (pos == 0) {
        pop_front(clist);
        return;
    }
    if (pos == clist->size - 1) {
        pop_back(clist);
        return;
    }
    Node* p = clist->head;
    for (int i = 0; i < pos - 1; i++) {
        p = p->next;
    }
    Node* dummy = p->next;
    p->next = dummy->next;
    free(dummy);
    clist->size--;
}

void freeclist(Clist* clist) {
    while (clist->head != NULL) {
        pop_front(clist);
    }
}

int main() {
    Clist cll;
    newclist(&cll);
    push_front(&cll, 10);
    push_front(&cll, 20);
    push_front(&cll, 30);
    push_back(&cll, 40);
    insert_at(&cll, 25, 2);
    delete_at(&cll, 2);
    traversal(&cll);
    freeclist(&cll);
    return 0;
}
