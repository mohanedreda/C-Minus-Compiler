#include "globals.h"
#include "scan.h"
#include "util.h"

char tokenString[MAXTOKENLEN+1];
FILE* source;

static int getNextChar(void) {
    return getc(source);
}

TokenType getToken(void) {
    int c = getNextChar();
    while (isspace(c)) c = getNextChar();

    if (isalpha(c)) {
        int i = 0;
        do {
            tokenString[i++] = (char)c;
            c = getNextChar();
        } while (isalnum(c) && i < MAXTOKENLEN);
        ungetc(c, source);
        tokenString[i] = '\0';

        if (strcmp(tokenString, "if") == 0) return IF;
        if (strcmp(tokenString, "else") == 0) return ELSE;
        if (strcmp(tokenString, "int") == 0) return INT;
        if (strcmp(tokenString, "return") == 0) return RETURN;
        if (strcmp(tokenString, "void") == 0) return VOID;
        if (strcmp(tokenString, "while") == 0) return WHILE;

        return ID;
    } else if (isdigit(c)) {
        int i = 0;
        do {
            tokenString[i++] = (char)c;
            c = getNextChar();
        } while (isdigit(c) && i < MAXTOKENLEN);
        ungetc(c, source);
        tokenString[i] = '\0';
        return NUM;
    } else {
        tokenString[0] = (char)c;
        tokenString[1] = '\0';

        switch (c) {
            case '+': return PLUS;
            case '-': return MINUS;
            case '*': return TIMES;
            case '/': return OVER;
            case '<':
                if ((c = getNextChar()) == '=') { tokenString[1] = '='; tokenString[2] = '\0'; return LTE; }
                else { ungetc(c, source); return LT; }
            case '>':
                if ((c = getNextChar()) == '=') { tokenString[1] = '='; tokenString[2] = '\0'; return GTE; }
                else { ungetc(c, source); return GT; }
            case '=':
                if ((c = getNextChar()) == '=') { tokenString[1] = '='; tokenString[2] = '\0'; return EQ; }
                else { ungetc(c, source); return ASSIGN; }
            case '!':
                if ((c = getNextChar()) == '=') { tokenString[1] = '='; tokenString[2] = '\0'; return NEQ; }
                else return ERROR;
            case ';': return SEMI;
            case ',': return COMMA;
            case '(': return LPAREN;
            case ')': return RPAREN;
            case '{': return LBRACE;
            case '}': return RBRACE;
            case '[': return LBRACKET;
            case ']': return RBRACKET;
            case EOF: return ENDFILE;
            default: return ERROR;
        }
    }
}
