#include <stdio.h>
void selectionSort(int arr[], int n) {
    for(int i=0; i<n-1; i++) {
       int min_idx = i;
       for (int j=i+1; j<n; j++) {
            if(arr[j]<arr[min_idx]) {
                min_idx = j;
            }
       }
       int temp = arr[i];
       arr[i] = arr[min_idx];
       arr[min_idx] = temp;
    }
}
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {-1, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    selectionSort(arr, n);
    printf("Sorted array: ");
    printArray(arr, n);
    return 0;
}