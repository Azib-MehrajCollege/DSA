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
//wrapper
void traverse(binaryTree* bt) {
    traverseNodes(bt->root);
    printf("\n");
}
//insert
Node* insertNode(Node* n, int val, int* inserted) {
    if (n==NULL) {
        *inserted = 1;
        return createNode(val);
    }
    if(val<n->data){
        n->left = insertNode(n->left, val, inserted);
    } else if(val>n->data) {
        n->right = insertNode(n->right, val, inserted);
    } // If val == n->data, we do nothing (btree doesnt have dup)
    return n;
}
//wrapper
void insert(binaryTree* bt, int val) {
    int inserted = 0;
    bt->root = insertNode(bt->root, val, &inserted);
    if (inserted) {
        bt->size++;
    }
}
//search
int searchNodes(Node* n, int val) {
    if (n == NULL) return 0;     // Not found
    if (val == n->data) return 1; // Found
    if (val < n->data) {
        return searchNodes(n->left, val);
    } else {
        return searchNodes(n->right, val);
    }
}
//wrapper
int search(binaryTree* bt, int val) {
    return searchNodes(bt->root, val);
}
//helper for delete
Node* findMin(Node* n) {
    while (n && n->left != NULL) {
        n = n->left;
    }
    return n;
}
//delete
Node* deleteNodes(Node* n, int val, int* deleted) {
    if (n == NULL) return NULL;

    if (val < n->data) {
        n->left = deleteNodes(n->left, val, deleted);
    } else if (val > n->data) {
        n->right = deleteNodes(n->right, val, deleted);
    } else {
        *deleted = 1; // Mark that a node was removed

        // Case 1 & 2: Zero or one child
        if (n->left == NULL) {
            Node* temp = n->right;
            free(n);
            return temp;
        } else if (n->right == NULL) {
            Node* temp = n->left;
            free(n);
            return temp;
        }

        // Case 3: Two children
        Node* successor = findMin(n->right);
        n->data = successor->data;
        int dummy = 0;
        n->right = deleteNodes(n->right, successor->data, &dummy);
    }
    return n;
}
//wrapper
void deleteVal(binaryTree* bt, int val) {
    int deleted = 0;
    bt->root = deleteNodes(bt->root, val, &deleted);
    if (deleted) {
        bt->size--;
    }
}

int main() {
    binaryTree bt;
    btree(&bt);
    insert(&bt, 20);
    insert(&bt, 10);
    insert(&bt, 30);
    insert(&bt, 25);
    insert(&bt, 35);

    traverse(&bt); 
    printf("size: %d\n", bt.size);
    printf("Found 25? %s\n", search(&bt, 25) ? "Yes" : "No"); 
    printf("Found 99? %s\n", search(&bt, 99) ? "Yes" : "No"); 

    deleteVal(&bt, 30); // Deletes node with two children (25 and 35)
    printf("After deleting 30: ");
    traverse(&bt);      // Output: 10 20 25 35
    printf("\nNew size: %d\n", bt.size); // Output: 4
    return 0;
}

