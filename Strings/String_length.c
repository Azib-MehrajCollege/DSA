#include <stdio.h>
int strLen(char str[]) {
    int len=0;
    while (str[len]!='\0') {
        len++;
    }
    return --len;
}
int ptrLen(char* str) {
    int len=0;
    while (*str!='\0') {
        len++;
        str++;
    }
    return --len;
}
int main() {
    char str[100];
    fgets(str,100,stdin);
    // printf("Length of string : %d", strLen(str));
    printf("Length of string : %d", ptrLen(str));
    return 0;
}