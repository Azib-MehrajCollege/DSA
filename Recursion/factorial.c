#include <stdio.h>
unsigned long long memo[21] = {0};

unsigned long long factorial(int n) {
    if (n <= 1) return 1;
    // if already calculated return it
    if (memo[n] != 0) return memo[n];
    // else 
    memo[n] = n * factorial(n - 1);
    return memo[n];
}

int main() {
    int n;
    printf("Enter a number (0-20): ");
    scanf("%d", &n); 
    if (n > 20) 
        printf("Number too large (overflows at 21!).\n");
    else if (n < 0) 
       printf("Number can't be negetive.\n");
    else
        printf("%d! = %llu\n", n, factorial(n));
    return 0;
}
