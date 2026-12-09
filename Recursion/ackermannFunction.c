#include <stdio.h>
#include <string.h> //using memo to reduce recursive calls
// Cache table to store already-computed results
int memo[5][10000];
int ackermannMemo(int m, int n) {
    // 1. Check if we already solved this exact (m, n) pair
    if (n < 10000 && memo[m][n] != -1) {
        return memo[m][n]; 
    }
    int result;
    if (m == 0) result = n + 1;
    else if (n == 0) result = ackermannMemo(m - 1, 1);
    else result = ackermannMemo(m - 1, ackermannMemo(m, n - 1));
    // 2. Save the answer in the table before returning
    if (n < 10000) {
        memo[m][n] = result;
    }
    return result;
}

int main(void) {
    // Fill the entire memo table with -1
    memset(memo, -1, sizeof(memo));
    printf("Ackermann(3, 10) = %d\n", ackermannMemo(3, 10));
    return 0;
}