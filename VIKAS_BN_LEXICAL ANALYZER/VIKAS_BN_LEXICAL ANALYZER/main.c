


/* 

NAME : VIKAS B N 

DATE : 10/06/2024

DESCRIPTION : This is a lexical analyzer for C programs. 
             It reads a C source file, tokenizes it, and counts the occurrences of different types of tokens such as keywords, identifiers, numbers, strings, characters, operators, separators, and preprocessor directives. It also detects lexical errors in the source code.

*/


/* ---------------------------------------------------------
   main.c  - LEXICAL ANALYZER: takes the file name, checks it,
             then calls the lexer
   Build:  gcc main.c lexer.c -o lexer
   Run  :  ./lexer input.c
   --------------------------------------------------------- */
#include <stdio.h>
#include <string.h>
#include "lexer.h"

int main(int argc, char *argv[])
{
    char filename[MAX];
    FILE *fp;
    int c, len;

    /* 1. get the file name */
    if (argc >= 2) {
        strncpy(filename, argv[1], MAX - 1);
        filename[MAX - 1] = '\0';
    } else {
        printf("Enter C file name (example: input.c): ");
        if (scanf("%255s", filename) != 1) {
            printf("Error: no file name given\n");
            return 1;
        }
    }

    /* 2. validate the file */
    len = (int)strlen(filename);
    if (len < 3 || (strcmp(filename + len - 2, ".c") != 0 &&
                    strcmp(filename + len - 2, ".h") != 0)) {
        printf("Error: '%s' is not a .c or .h file\n", filename);
        return 1;
    }
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: cannot open file '%s'\n", filename);
        return 1;
    }
    c = fgetc(fp);
    if (c == EOF) {
        printf("Error: file '%s' is empty\n", filename);
        fclose(fp);
        return 1;
    }
    ungetc(c, fp);

    /* 3. run the lexer and show the result */
    printf("\nAnalyzing: %s\n", filename);
    printf("-----------------------------------------------------\n");
    lexer_run(fp);
    fclose(fp);
    lexer_summary();

    return lexer_error_count() ? 1 : 0;
}
