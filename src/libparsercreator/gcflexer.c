#include "gcf.h"

int GCFLexer_Init(GCFLexer *lx)
{
    int ret = GCF_TOKEN_OK;

    if (lx == NULL) {
        ret = GCF_TOKEN_PARAM;
    } else {
        lx->type = GCF_TOKEN_OK;
        lx->text = NULL;
        lx->pos = 0;
        lx->pushback = 0;
        lx->token = NULL;
        lx->tokenLength = 0;
        lx->number = 0;
    }
    return ret;
}

int GCFLexer_PushBack(GCFLexer *lx)
{
    int ret = GCF_TOKEN_OK;

    if (lx == NULL)
        ret = GCF_TOKEN_PARAM;
    else
        lx->pushback = 1;
    return ret;
}

int GCFLexer_SetText(GCFLexer *lx, unsigned char *text)
{
    int ret = GCF_TOKEN_OK;

    if (lx == NULL) {
        ret = GCF_TOKEN_PARAM;
    } else if (text == NULL) {
        ret = GCF_TOKEN_PARAM;
    } else {
        lx->text = text;
        lx->pos = 0;
        lx->pushback = 0;
        lx->type = GCF_TOKEN_OK;
        lx->token = NULL;
        lx->tokenLength = 0;
        lx->number = 0;
    }
    return ret;
}

static __inline int skipComment(GCFLexer *lx)
{
    int ret = GCF_TOKEN_OK;
    unsigned char *text;
    unsigned int pos;

    if (lx == NULL) {
        ret = GCF_TOKEN_PARAM;
    } else {
        text = lx->text;
        pos = lx->pos;
        if (text[pos] == '/' && text[pos + 1] == '/') {
            while (text[pos] != '\n' && text[pos] != '\0')
                pos++;
            lx->pos = pos;
            ret = GCF_TOKEN_COMMENT;
        } else if (text[pos] == '/' && text[pos + 1] == '*') {
            while ((text[pos] != '*' || text[pos + 1] != '/') && text[pos] != '\0')
                pos++;
            if (text[pos] != '\0') {
                if (text[pos] == '*') {
                    pos += 2;
                    ret = GCF_TOKEN_COMMENT;
                }
            } else {
                ret = GCF_TOKEN_OPENCOMMENT;
            }
            lx->pos = pos;
        } else {
            ret = GCF_TOKEN_UNKNOWN;
        }
    }
    return ret;
}

static __inline int skipSpace(GCFLexer *lx)
{
    int more = 1;
    unsigned char *text = lx->text;
    unsigned int pos = lx->pos;
    int type;

    lx->token = NULL;
    lx->tokenLength = 0;
    type = GCF_TOKEN_OK;
    do {
        switch (text[pos]) {
        case '\0':
            type = GCF_TOKEN_EOF;
            more = 0;
            break;
        case '/':
            if (text[pos + 1] == '*' || text[pos + 1] == '/') {
                lx->pos = pos;
                type = skipComment(lx);
                pos = lx->pos;
                if (type != GCF_TOKEN_COMMENT)
                    more = 0;
            } else {
                type = GCF_TOKEN_TEXT;
                more = 0;
            }
            break;
        case '\t':
        case '\n':
        case '\r':
        case ' ':
            pos++;
            break;
        default:
            type = GCF_TOKEN_TEXT;
            more = 0;
        }
    } while (more);
    lx->pos = pos;
    return type;
}

static __inline int scanString(GCFLexer *lx)
{
    unsigned char *text = lx->text;
    unsigned int pos = lx->pos;
    int type;
    int escape = 0;
    int i;
    char c;

    pos++;
    lx->token = text + pos;
    lx->tokenLength = 0;
    type = GCF_TOKEN_STRING;
    while ((text[pos] != '\'' || escape) && type == GCF_TOKEN_STRING) {
        switch (text[pos]) {
        case '\0':
        case '\n':
            type = GCF_TOKEN_OPENSTRING;
            break;
        case '\\':
            escape ^= 1;
            break;
        case '\'':
        case 'a':
        case 'b':
        case 'f':
        case 'n':
        case 'r':
        case 't':
        case 'v':
            if (escape)
                escape = 0;
            break;
        case 'x':
            if (escape) {
                for (i = 0; i < 2; i++) {
                    pos++;
                    lx->tokenLength++;
                    c = text[pos];
                    if ((unsigned char)(c - '0') > 9 && (unsigned char)(c - 'a') > 5
                        && (unsigned char)(c - 'A') > 5)
                        type = GCF_TOKEN_BADESCAPE;
                    asm ("" : : "r" (c));
                }
                escape = 0;
            }
            break;
        default:
            if (escape)
                type = GCF_TOKEN_BADESCAPE;
            else if (text[pos] < ' ')
                type = GCF_TOKEN_CONTROL;
        }
        pos++;
        lx->tokenLength++;
    }
    lx->pos = pos + 1;
    return type;
}

static __inline int isAlpha(char c)
{
    return (unsigned char)(c - 'a') <= 'z' - 'a' || (unsigned char)(c - 'A') <= 'Z' - 'A';
}

static __inline int isDigit(char c)
{
    if ((unsigned char)(c - '0') > 9)
        return 0;
    return 1;
}

static __inline int scanIdentifier(GCFLexer *lx)
{
    char *text = (char *)lx->text;
    int type = GCF_TOKEN_IDENTIFIER;
    unsigned int pos = lx->pos;

    lx->token = (unsigned char *)text + pos;
    lx->tokenLength = 0;
    while (isAlpha(text[pos]) || isDigit(text[pos]) || text[pos] == '_') {
        lx->tokenLength++;
        pos++;
    }
    lx->pos = pos;
    return type;
}

static __inline int scanNumber(GCFLexer *lx)
{
    unsigned char *text = lx->text;
    unsigned int pos = lx->pos;
    int number = 0;
    int type = GCF_TOKEN_NUMBER;
    unsigned char limit = '7';
    int sign = 1;

    lx->token = text + pos;
    lx->tokenLength = 0;
    if (text[pos] == '-') {
        pos++;
        lx->tokenLength = 1;
        limit = '8';
        sign = -1;
    }
    while ((unsigned char)(text[pos] - '0') <= 9) {
        if (number >= 0x7fffffff / 10 && text[pos] > limit)
            number = 0x7fffffff;
        else
            number = number * 10 + text[pos] - '0';
        pos++;
        lx->tokenLength++;
    }
    if (number == 0x7fffffff && sign == -1)
        lx->number = 0x80000000;
    else
        lx->number = number * sign;
    lx->pos = pos;
    return type;
}

int GCFLexer_NextToken(GCFLexer *lx)
{
    int ret = GCF_TOKEN_PARAM;
    unsigned char c;
    int type;

    if (lx != NULL) {
        ret = GCF_TOKEN_EOF;
        if (lx->text != NULL) {
            if (lx->pushback != 0) {
                lx->pushback = 0;
            } else {
                lx->type = skipSpace(lx);
                if (lx->type == GCF_TOKEN_TEXT) {
                c = lx->text[lx->pos];
                if (c == '\'') {
                    lx->type = scanString(lx);
                } else if ((unsigned char)(c - 'a') <= 'z' - 'a' || (unsigned char)(c - 'A') <= 'Z' - 'A' || c == '_') {
                    lx->type = scanIdentifier(lx);
                } else if ((unsigned char)(c - '0') <= 9
                           || (c == '-' && lx->text[lx->pos + 1] >= '0' && lx->text[lx->pos + 1] <= '9')) {
                    lx->type = scanNumber(lx);
                } else {
                    switch (c) {
                    case '{': lx->type = GCF_TOKEN_LBRACE; break;
                    case '}': lx->type = GCF_TOKEN_RBRACE; break;
                    case '[': lx->type = GCF_TOKEN_LBRACKET; break;
                    case ']': lx->type = GCF_TOKEN_RBRACKET; break;
                    case '(': lx->type = GCF_TOKEN_LPAREN; break;
                    case ')': lx->type = GCF_TOKEN_RPAREN; break;
                    case '=': lx->type = GCF_TOKEN_EQUALS; break;
                    case '<': lx->type = GCF_TOKEN_LESS; break;
                    case '>': lx->type = GCF_TOKEN_GREATER; break;
                    case '+': lx->type = GCF_TOKEN_PLUS; break;
                    case '-': lx->type = GCF_TOKEN_MINUS; break;
                    case '*': lx->type = GCF_TOKEN_STAR; break;
                    case ';': lx->type = GCF_TOKEN_SEMICOLON; break;
                    case ',': lx->type = GCF_TOKEN_COMMA; break;
                    case '/': lx->type = GCF_TOKEN_SLASH; break;
                    case '|': lx->type = GCF_TOKEN_BAR; break;
                    case '#': lx->type = GCF_TOKEN_HASH; break;
                    case ':': lx->type = GCF_TOKEN_COLON; break;
                    case '.': lx->type = GCF_TOKEN_DOT; break;
                    default: lx->type = GCF_TOKEN_UNKNOWN; break;
                    }
                    lx->pos++;
                }
                }
            }
            ret = lx->type;
        }
    }
    return ret;
}
