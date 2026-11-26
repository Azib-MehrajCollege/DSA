#include <stdio.h>
void strRev(char str[]) {
    int i=0,count=0;
    while(str[i]!='\n' && str[i] != '\0') {
        count++;
        i++;
    }
    count--;
    i=0;
    while (i<count) {
        char temp = str[i];
        str[i] = str[count];
        str[count] = temp;
        count--;
        i++;
    }
    
}
void ptrRev(char *p){
    char *q;
    char temp;
    q = p;
    while (*p != '\0' && *p != '\0'){
        p++;
    }
    p--;
    while (q < p){
        temp = *q;
        *q = *p;
        *p = temp;
        q++;
        p--;
    }
}
int main() {
    char str[100];
    printf("Enter a string to reverse: ");
    fgets(str,100,stdin);
    // strRev(str);
    // printf("Reversed string: ");
    // puts(str);
    ptrRev(str);
    printf("Reversed string: ");
    puts(str);
    return 0;
}