#include <stdio.h>
#include <stdlib.h> /* for atof() */
#include <math.h> /* fmod(),sin ,exp ,pow */
#define MAXOP 100 /* max size of operand or operator */
#define VNUM 26 /* max size of variables */
#define NUMBER '0' /* signal that a number was found */
#define VARIABLE 256 /* signal that a VARIABLE was found */
int getop(char []);
int new_getop(char []);
void push(double);
double pop(void);
double peek(void);
void duplicate(void);
void swap(void);
void clear(void);
int sp = 0; /* next free stack position */

/* reverse Polish calculator */
int main(void) {
    int type;
    double op2;
    char s[MAXOP];
    double v[VNUM];
    double ans = 0.0;
    char last_var = 'a';

    
    for (int i = 0; i < VNUM - 1; i++) {
        v[i] = 0;
    }

    while ((type = new_getop(s)) != EOF) {
        switch (type) {
        case NUMBER:
            push(atof(s));
            break;
        case '+':
            push(pop() + pop());
            break;
        case '*':
            push(pop() * pop());
            break;
        case '-':
            op2 = pop();
            push(pop() - op2);
            break;
        case '/':
            op2 = pop();
            if (op2 != 0.0)
                push(pop() / op2);
            else
                printf("error: zero divisor\n");
            break;
        case '%': //modulus 4-3
            op2 = pop();
            if (op2 != 0.0)
                push(fmod(pop(),op2));
            else
                printf("error: zero modulus\n");
            break;
        //4-4
        case 'P':
            printf("\t%.8g\n",peek());
            break;
        case 'D':
            duplicate();
            break;
        case 'T':
            swap();
            break;
        case 'C':
            clear();
            
            break;
        //4-5
        case 'S':
            push(sin(pop()));
            break;
        case 'E':
            push(exp(pop()));
            break;
        case '^':
            op2 = pop();
            push(pow(pop(),op2));
            break;
        //4-6
        case VARIABLE:
            push(v[s[0] - 'a']);
            last_var = s[0];
            break;
        case '=':
            pop();
            v[last_var - 'a'] = peek();
            break;
        case '$':
            push(ans);
            break;
        case '\n':
            if (sp > 0) {
                ans = peek();
                printf("\t%.8g\n",ans);
            }
            break;
        default:
            
            printf("error: unknown command %s\n", s);
            break;
        }
    }
}

#define MAXVAL 100 /* maximum depth of val stack */


double val[MAXVAL]; /* value stack */

/* push: push f onto value stack */
void push(double f) {
    if (sp < MAXVAL)
        val[sp++] = f;
    else
        printf("push error: stack full, can't push %g\n", f);
}

/* pop: pop and return top value from stack */
double pop(void) {
    if (sp > 0)
        return val[--sp];
    else {
        printf("pop error: stack empty\n");
        return 0.0;
    }
}

/*peek 4-4*/
double peek(void) {
    if (sp > 0) {
        return val[sp - 1];
    } else {
        printf("peek error: stack empty\n");
        return 0.0;
    }
}

/*duplicate 4-4*/
void duplicate(void) {
    if (sp > 0) {
        push(val[sp - 1]);
        printf("\tduplicated\n");
    } else {
        printf("duplicate error: stack empty\n");
    }
}

/*swap top two elements 4-4*/
void swap(void) {
    if (sp > 1) {
        double temp = val[sp - 1];
        val[sp - 1] = val[sp - 2];
        val[sp - 2] = temp;
        printf("\tswapped\n\t%.8g\n",val[sp - 2]);
    } else {
        printf("swap error: no two elements to swap\n");
    }
}

/*clear stack 4-4*/
void clear(void) {
    sp = 0;
    printf("\tclear\n");
}

#include <ctype.h>
int getch(void);
void ungetch(int);

/* getop: get next character or numeric operand */
int getop(char s[]) {
    int i, c;
    while ((s[0] = c = getch()) == ' ' || c == '\t');
    s[1] = '\0';
    if (!isdigit(c) && c != '.')
        return c; /* not a number */
    i = 0;
    if (isdigit(c)) /* collect integer part */
        while (isdigit(s[++i] = c = getch()))
        ;
    if (c == '.') /* collect fraction part */
        while (isdigit(s[++i] = c = getch()))
        ;
    s[i] = '\0';
    if (c != EOF)
        ungetch(c);
    return NUMBER;
}

int new_getop(char s[]) { // 4-3
    int i, c, n;
    while ((s[0] = c = getch()) == ' ' || c == '\t');
    
    s[1] = '\0';

    if (islower(c)) return VARIABLE;

    if (c != '-' && c != '.' && !isdigit(c))
        return c; /* operand */

    if (c == '-') {
        n = getch();
        if (!isdigit(n) && n != '.') {
            if (n != EOF) {
                ungetch(n);
            }
            return c; /* - operand*/
        }
        s[1] = n; /* - number*/
        c = n;
        i = 1;
    } else {
        i = 0; /* + number*/
    }

    if (isdigit(c)) /* collect integer part */
        while (isdigit(s[++i] = c = getch()))
        ;
    if (c == '.') /* collect fraction part */
        while (isdigit(s[++i] = c = getch()))
        ;
    s[i] = '\0';
    if (c != EOF)
        ungetch(c);
    return NUMBER;
}

#define BUFSIZE 100
char buf[BUFSIZE]; /* buffer for ungetch */
int bufp = 0; /* next free position in buf */
int getch(void) { /* get a (possibly pushed-back) character */
    return (bufp > 0) ? buf[--bufp] : getchar();
}

void ungetch(int c) { /* push character back on input */
    if (bufp >= BUFSIZE)
        printf("ungetch: too many characters\n");
    else
        buf[bufp++] = c;
}