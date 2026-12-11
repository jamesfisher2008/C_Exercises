#include <stdio.h>
#include <ctype.h>
#include <math.h>

double new_atof(char s[]) {
    double val, power;
    int i, sign, E_val, E_sign;
    for (i = 0; isspace(s[i]); i++){ /* skip white space */
    }; 
    sign = (s[i] == '-') ? -1 : 1;
    if (s[i] == '+' || s[i] == '-') {
        i++;
    };
    for (val = 0.0; isdigit(s[i]); i++) {
        val = 10.0 * val + (s[i] - '0');
    } 
    if (s[i] == '.') {
        i++;
    };
    for (power = 1.0; isdigit(s[i]); i++) {
        val = 10.0 * val + (s[i] - '0');
        power *= 10;
    }
    if (toupper(s[i]) == 'E') { //E notation extension
        i++;
        E_sign = (s[i] == '-') ? -1 : 1;
        if (s[i] == '+' || s[i] == '-') {
            i++;
        };
        for ( E_val = 0; isdigit(s[i]); i++) {
            E_val = 10 * E_val + (s[i] - '0');
        }
        return (sign * val / power) * pow(10,E_val * E_sign);
    }
    return (sign * val / power);
}

int main(void) {
    printf("%f",new_atof("123.45e-6"));
    return 0;
}