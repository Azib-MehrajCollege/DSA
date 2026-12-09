#include <stdio.h>
int sumOfDigits(int n) {
    if (n == 0) return 0;
    int ldigit = n % 10;
    int rmdr = n / 10;
    return ldigit + sumOfDigits(rmdr);
}

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);
    printf("Sum of digits = %d\n", sumOfDigits(n));
    return 0;
}