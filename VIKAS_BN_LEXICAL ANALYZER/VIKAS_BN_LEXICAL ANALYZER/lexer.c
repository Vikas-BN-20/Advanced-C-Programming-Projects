/* ---------------------------------------------------------
   lexer.c  - the scanner: reads characters and finds tokens
   --------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

/* list of C keywords */
static const char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while", NULL
};

/* two-character operators */
static const char *two_ops[] = {
    "==", "!=", "<=", ">=", "&&", "||", "++", "--", "+=", "-=",
    "*=", "/=", "%=", "->", "<<", ">>", NULL
};

static int line = 1;                       /* current line number */
static int n_keyword, n_ident, n_number, n_string, n_char;
static int n_operator, n_separator, n_preproc, n_error;

static char stack[MAX];                    /* for checking brackets ( ) { } [ ] */
static int  stack_line[MAX];
static int  top = -1;

/* ---------- small helper functions ---------- */

static int get_char(FILE *fp)              /* read a char and count lines */
{
    int c = fgetc(fp);
    if (c == '\n')
        line++;
    return c;
}

static void put_back(int c, FILE *fp)      /* give a char back */
{
    if (c == EOF)
        return;
    if (c == '\n')
        line--;
    ungetc(c, fp);
}

static int is_keyword(const char *word)
{
    int i;
    for (i = 0; keywords[i] != NULL; i++)
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    return 0;
}

static void show(const char *type, const char *text)
{
    printf("Line %-3d | %-13s | %s\n", line, type, text);
}

static void error(const char *msg, const char *text)
{
    printf("Line %-3d | ERROR         | %s  <-- %s\n", line, text, msg);
    n_error++;
}

/* checks numbers like 10, 3.14, 0x1F, 2.5e-3, 10L, 3.5f */
static int valid_number(const char *s)
{
    int i = 0, digits = 0, dots = 0;

    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {      /* hex */
        for (i = 2; isxdigit((unsigned char)s[i]); i++)
            digits++;
        if (digits == 0)
            return 0;
        if (s[i] != '\0' && strchr("uUlL", s[i]) && s[i + 1] == '\0')
            i++;
        return s[i] == '\0';
    }

    while (isdigit((unsigned char)s[i]) || s[i] == '.') {
        if (s[i] == '.') dots++;
        else             digits++;
        i++;
    }
    if (digits == 0 || dots > 1)
        return 0;

    if (s[i] == 'e' || s[i] == 'E') {                       /* exponent */
        int exp_digits = 0;
        i++;
        if (s[i] == '+' || s[i] == '-')
            i++;
        while (isdigit((unsigned char)s[i])) {
            i++;
            exp_digits++;
        }
        if (exp_digits == 0)
            return 0;
    }
    if (s[i] != '\0' && strchr("fFuUlL", s[i]) && s[i + 1] == '\0')
        i++;                                                /* suffix */
    return s[i] == '\0';
}

/* ---------- functions used by main.c ---------- */

void lexer_run(FILE *fp)
{
    char buf[MAX];
    int c, next, i;

    /* read the file character by character */
    while ((c = get_char(fp)) != EOF) {

        /* skip spaces, tabs, new lines */
        if (isspace(c))
            continue;

        /* preprocessor line:  #include, #define ... */
        if (c == '#') {
            i = 0;
            buf[i++] = '#';
            while ((c = get_char(fp)) != EOF && c != '\n' && i < MAX - 1)
                if (c != '\r')
                    buf[i++] = (char)c;
            buf[i] = '\0';
            put_back(c, fp);
            show("PREPROCESSOR", buf);
            n_preproc++;
            continue;
        }

        /* comments:  // ...   and   / * ... * /  */
        if (c == '/') {
            next = get_char(fp);
            if (next == '/') {                       /* single line */
                while ((c = get_char(fp)) != EOF && c != '\n')
                    ;
                put_back(c, fp);
                continue;
            }
            if (next == '*') {                       /* multi line */
                int start = line, closed = 0, prev = 0;
                while ((c = get_char(fp)) != EOF) {
                    if (prev == '*' && c == '/') {
                        closed = 1;
                        break;
                    }
                    prev = c;
                }
                if (!closed) {
                    int now = line;
                    line = start;
                    error("comment is never closed", "/*");
                    line = now;
                }
                continue;
            }
            /* not a comment: it is the operator / or /= */
            if (next == '=')
                show("OPERATOR", "/=");
            else {
                show("OPERATOR", "/");
                put_back(next, fp);
            }
            n_operator++;
            continue;
        }

        /* keyword or identifier */
        if (isalpha(c) || c == '_') {
            i = 0;
            buf[i++] = (char)c;
            while ((c = get_char(fp)) != EOF && (isalnum(c) || c == '_')
                   && i < MAX - 1)
                buf[i++] = (char)c;
            buf[i] = '\0';
            put_back(c, fp);
            if (is_keyword(buf)) {
                show("KEYWORD", buf);
                n_keyword++;
            } else {
                show("IDENTIFIER", buf);
                n_ident++;
            }
            continue;
        }

        /* number (digits, letters, dot are read together, then checked) */
        if (isdigit(c)) {
            i = 0;
            buf[i++] = (char)c;
            while ((c = get_char(fp)) != EOF && i < MAX - 1) {
                int last = buf[i - 1];
                if (isalnum(c) || c == '.')
                    buf[i++] = (char)c;
                else if ((c == '+' || c == '-') && (last == 'e' || last == 'E')
                         && !(buf[1] == 'x' || buf[1] == 'X'))
                    buf[i++] = (char)c;
                else
                    break;
            }
            buf[i] = '\0';
            put_back(c, fp);
            if (valid_number(buf)) {
                show("NUMBER", buf);
                n_number++;
            } else
                error("invalid number", buf);
            continue;
        }

        /* string "...." */
        if (c == '"') {
            int closed = 0;
            i = 0;
            buf[i++] = '"';
            while ((c = get_char(fp)) != EOF && c != '\n') {
                if (i < MAX - 2)
                    buf[i++] = (char)c;
                if (c == '\\') {                     /* skip escaped char */
                    c = get_char(fp);
                    if (c == EOF || c == '\n')
                        break;
                    if (i < MAX - 2)
                        buf[i++] = (char)c;
                } else if (c == '"') {
                    closed = 1;
                    break;
                }
            }
            buf[i] = '\0';
            if (!closed) {
                put_back(c, fp);
                error("string is never closed", buf);
            } else {
                show("STRING", buf);
                n_string++;
            }
            continue;
        }

        /* character 'a' */
        if (c == '\'') {
            int closed = 0, count = 0;
            i = 0;
            buf[i++] = '\'';
            while ((c = get_char(fp)) != EOF && c != '\n') {
                if (i < MAX - 2)
                    buf[i++] = (char)c;
                if (c == '\'') {
                    closed = 1;
                    break;
                }
                if (c == '\\') {
                    c = get_char(fp);
                    if (c == EOF || c == '\n')
                        break;
                    if (i < MAX - 2)
                        buf[i++] = (char)c;
                }
                count++;
            }
            buf[i] = '\0';
            if (!closed) {
                put_back(c, fp);
                error("character is never closed", buf);
            } else if (count == 0)
                error("empty character constant", buf);
            else if (count > 1)
                error("too many characters in character constant", buf);
            else {
                show("CHARACTER", buf);
                n_char++;
            }
            continue;
        }

        /* brackets: ( { [  are pushed,  ) } ]  are matched */
        if (c == '(' || c == '{' || c == '[') {
            if (top < MAX - 1) {
                top++;
                stack[top] = (char)c;
                stack_line[top] = line;
            }
            buf[0] = (char)c;
            buf[1] = '\0';
            show("SEPARATOR", buf);
            n_separator++;
            continue;
        }
        if (c == ')' || c == '}' || c == ']') {
            char need = (c == ')') ? '(' : (c == '}') ? '{' : '[';
            buf[0] = (char)c;
            buf[1] = '\0';
            if (top < 0)
                error("closing bracket without opening bracket", buf);
            else if (stack[top] != need) {
                error("brackets do not match", buf);
                top--;
            } else {
                top--;
                show("SEPARATOR", buf);
                n_separator++;
            }
            continue;
        }

        /* other separators */
        if (c == ';' || c == ',') {
            buf[0] = (char)c;
            buf[1] = '\0';
            show("SEPARATOR", buf);
            n_separator++;
            continue;
        }

        /* operators (try two characters first, like == or ++) */
        if (strchr("+-*%=<>!&|^~?:.", c)) {
            buf[0] = (char)c;
            next = get_char(fp);
            buf[1] = (char)next;
            buf[2] = '\0';
            for (i = 0; two_ops[i] != NULL; i++)
                if (next != EOF && strcmp(buf, two_ops[i]) == 0)
                    break;
            if (two_ops[i] == NULL) {                /* single character */
                put_back(next, fp);
                buf[1] = '\0';
            }
            show("OPERATOR", buf);
            n_operator++;
            continue;
        }

        /* anything else is not allowed in C */
        buf[0] = (char)c;
        buf[1] = '\0';
        error("invalid character", buf);
    }

    /* brackets that were never closed */
    while (top >= 0) {
        int now = line;
        line = stack_line[top];
        buf[0] = stack[top];
        buf[1] = '\0';
        error("bracket is never closed", buf);
        line = now;
        top--;
    }

}

int lexer_error_count(void)
{
    return n_error;
}

void lexer_summary(void)
{
    printf("-----------------------------------------------------\n");
    printf("Keywords      : %d\n", n_keyword);
    printf("Identifiers   : %d\n", n_ident);
    printf("Numbers       : %d\n", n_number);
    printf("Strings       : %d\n", n_string);
    printf("Characters    : %d\n", n_char);
    printf("Operators     : %d\n", n_operator);
    printf("Separators    : %d\n", n_separator);
    printf("Preprocessor  : %d\n", n_preproc);
    printf("Errors        : %d\n", n_error);
    printf("-----------------------------------------------------\n");
    if (n_error == 0)
        printf("Result: no lexical errors found\n");
    else
        printf("Result: %d lexical error(s) found\n", n_error);

}
