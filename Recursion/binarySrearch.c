#include <stdio.h>
int binarySearch(int arr[], int low, int high, int target) {
    // Base cases
    if (low > high) return -1; // target not found
    int mid = low + (high - low) / 2; // target found at mid
    if (arr[mid] == target) return mid;
    if (target < arr[mid]) return binarySearch(arr, low, mid - 1, target);
    return binarySearch(arr, mid + 1, high, target);
}

int main() {
    int arr[] = {2, 5, 8, 12, 16, 23, 38, 56};
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = 23;
    int result = binarySearch(arr, 0, size - 1, target);
    if (result != -1)  printf("Found %d at index %d\n", target, result);
    else  printf("Element not found\n");
    return 0;
}
