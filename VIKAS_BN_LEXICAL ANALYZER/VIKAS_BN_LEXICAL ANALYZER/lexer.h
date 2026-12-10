/* ---------------------------------------------------------
   lexer.h  - declarations of the lexer functions
   --------------------------------------------------------- */
#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

#define MAX 256

void lexer_run(FILE *fp);        /* scan the file and print the tokens   */
void lexer_summary(void);        /* print token counts and result        */
int  lexer_error_count(void);    /* how many errors were found           */

#endif
