#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAXTOKENLEN 40
extern char tokenString[MAXTOKENLEN+1];

typedef enum {
    ENDFILE, ERROR,
    IF, ELSE, INT, RETURN, VOID, WHILE,
    PLUS, MINUS, TIMES, OVER,
    LT, LTE, GT, GTE, EQ, NEQ, ASSIGN,
    SEMI, COMMA, LPAREN, RPAREN, LBRACE, RBRACE, LBRACKET, RBRACKET,
    ID, NUM
} TokenType;

extern FILE* source;

#endif
