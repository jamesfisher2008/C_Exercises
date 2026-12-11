#include <stdio.h>

int strindex(char s[], char t[]) {
    int position = -1;
    for (int outer = 0; s[outer] != '\0'; outer++) {
        int inner;
        for (inner = 0; s[outer+inner] == t[inner] && t[inner] != '\0'; inner++) {
        }
        if (t[inner] == '\0') {
            position = outer;
        }
    }
    return position;
}

int main(void) {
    printf("%i",strindex("A sentence is a group of words that expresses a complete thought, usually containing a subject and a verb. In writing, it typically starts with a capital letter and ends with a full stop (period), question mark, or exclamation mark.","mark"));
    return 0;
}