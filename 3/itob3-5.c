#include <stdio.h>
#include <string.h>

void itob(int n, char s[], int b) {
    int i, sign;
    char x[strlen(s)];
    
    if ((sign = n) < 0) {
        n = -n;
    }
    i = 0;
    do {
        if (n % b < 10) {
            x[i++] = n % b + '0';
        } else {
            x[i++] = n % b + '7';
        }

    } while ((n /= b) > 0);
    if (sign < 0) {
        x[i++] = '-';
    }
    //reverse
    int a,z;
    z = i - 1;
    for (a = 0; a < i; a++) {
        s[a] = x[z];
        z--;
    }
    s[a] = '\0';
}

int main(void) {
    char string[256];
    itob(7562,string,10);
    printf("%s",string);
    return 0;
}