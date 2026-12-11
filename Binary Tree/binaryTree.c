#include <stdio.h>
#include <stdlib.h>
typedef struct Node {   
    int data;
    struct Node* left;
    struct Node* right;
} Node;
typedef struct binaryTree {
    Node* root;
    int size;
}binaryTree;
void btree(binaryTree* tree) {
    tree->root = NULL;
    tree->size = 0;
}
Node* createNode(int val) {
    Node* newNode = malloc(sizeof(Node));
    if(newNode==NULL) {
        printf("Memory allocation failed!");
        exit(1);
    }
    newNode->data = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}
void traverseNodes(Node* n) {
    if (!n) return;
    traverseNodes(n->left);
    printf("%d ", n->data);
    traverseNodes(n->right);
}

void traverse(binaryTree* bt) {
    traverseNodes(bt->root);
}

int main() {
    binaryTree bt;
    btree(&bt);
    bt.root = createNode(20);
    bt.root->left = createNode(30);
    bt.root->right = createNode(10);
    bt.size = 3;

    traverse(&bt); // Output: 30 20 10
    if (bt.root != NULL) {
        printf("Root is: %d\n", bt.root->data);
    }  
    return 0;
}