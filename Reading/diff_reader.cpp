#include "Diff_reader.h"

type_t GetG(const char* str) {
    my_assert(str, -1);

    s = str;
    p = 0;
    type_t val = GetE();
    if (s[p] != '$')
        SyntaxError();
    p++;
    return val;
}

type_t GetE() {
    type_t val = GetT();
    while (s[p] == '+' || s[p] == '-') {
        type_t op = s[p];
        p++;
        type_t val2 = GetT();
        if (op == '+')
            val += val2;
        else
            val -= val2;
    }
    return val;
}

type_t GetT() {
    type_t val = GetP();
    while (s[p] == '*' || s[p] == '/') {
        type_t op = s[p];
        p++;
        type_t val2 = GetP();
        if (op == '*')
            val *= val2;
        else {
            if (val2 == 0) {
                printf(RED "division by 0\n" RESET);
                return val2;
            }
            val /= val2; 
        }
           
    }
    return val;
}

type_t GetP() {
    if (s[p] == '(') {
        p++;
        type_t val = GetE();
        if (s[p] != ')') {
            SyntaxError();
            exit(-1);
        }
        p++;
        return val;
    }
    return GetN();
}

type_t GetN() {
    type_t val = 0;
    
    while ('0' <= s[p] && s[p] <= '9') {
        val = val*10  + s[p] - '0';
        p++;
    }
    //sdvig obrabotat
    return val;
}

void SyntaxError() {
    printf("ERR\n");
}