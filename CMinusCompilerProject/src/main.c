#include "globals.h"
#include "scan.h"
#include "util.h"

FILE* source;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.cm>\n", argv[0]);
        exit(1);
    }

    source = fopen(argv[1], "r");
    if (source == NULL) {
        fprintf(stderr, "File %s not found\n", argv[1]);
        exit(1);
    }

    TokenType tok;
    do {
        tok = getToken();
        printToken(tok, tokenString);
    } while (tok != ENDFILE);

    fclose(source);
    return 0;
}
