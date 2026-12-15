#include <stdio.h>
// helper
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
//make max heap
void heapify(int arr[], int n, int i) {
    int largest = i;          //assume root is largest
    int left = 2 * i + 1;     //left child index
    int right = 2 * i + 2;    //right child index

    //check left child 
    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }
    //check right child
    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }
    // if a child was larger than the root, swap them and keep sinking down
    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}
// main recursive function
void heapSort(int arr[], int n) {
    //build Max-Heap (start from the last non-leaf parent and go up to 0)
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
    for (int i = n - 1; i > 0; i--) {
        //move current root (largest number) to the end
        swap(&arr[0], &arr[i]);
        //correct the heap exclude the last leaf
        heapify(arr, i, 0);
    }
}
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    heapSort(arr,n);
    printf("Sorted array: ");
    printArray(arr, n);
    return 0;
}
