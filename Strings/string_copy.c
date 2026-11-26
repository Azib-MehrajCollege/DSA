#include <stdio.h>
void strCpy(char str[], char cpyStr[]) {
    int i=0;
    while (str[i]!='\0') {
        cpyStr[i]=str[i];
        i++;
    }
}
void ptrCpy(char* str, char* cpyStr) {
    while (*str != '\0') {
        *cpyStr = *str;
        str++;
        cpyStr++;
    }
}
int main() {
    char str[100];
    fgets(str,100,stdin);
    char cpyStr[100];
    // strCpy(str,cpyStr);
    printf("this is a copy string: ");
    // puts(cpyStr);
    ptrCpy(str, cpyStr);
    puts(cpyStr);
    return 0;
}