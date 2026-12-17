#include <stdio.h>

void itoa(char string[], int *string_pointer, int n) {
    if (n < 0) {
        string[(*string_pointer)++] = '-';
        n = -n;
    }
    if (n / 10)
        itoa(string, string_pointer, n / 10);
    string[(*string_pointer)++] = n % 10 + '0';
    string[*string_pointer] = '\0';
}

int main() {
    char string[127];
    int string_pointer = 0;
    itoa(string, &string_pointer, 522); 
    printf("%s", string);
    return 0;
}