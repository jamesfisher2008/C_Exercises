    #include <stdio.h>
    #include <string.h>

    void itoa(int n, char s[], int m) {
        int sign;
        char x[256];
        //flip and save sign
        if ((sign = n) < 0) {
            n = -n;
        }
        int i = 0;
        //add digits
        do {
            x[i++] = n % 10 + '0';

        } while ((n /= 10) > 0);
        //add sign
        if (sign < 0) {
            x[i++] = '-';
        }
        //pad
        while ((i < m) && (i < 255)) {
            x[i++] = ' ';
        }
        //reverse
        int a,z;
        z = i - 1;
        for (a = 0; a < i; a++) {
            s[a] = x[z];
            z--;
        }
        //terminate
        s[a] = '\0';
    }

    int main(void) {
        char string[256];
        itoa(-255,string,52);
        printf("%s",string);
        return 0;
    }