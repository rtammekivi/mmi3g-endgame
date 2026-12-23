/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc */
#include "xacDatabase.h"

struct SXacVariable {
    char m_name;
    int m_value;
    int (*m_print)(const void *context, int value, char *buffer, unsigned int size, unsigned short *depth);
};

struct SXacTerm {
    int m_type;
    int m_value;
};

enum EXacTerm {
    TERM_VALUE,
    TERM_END,
    TERM_AND,
    TERM_OR,
    TERM_LESS,
    TERM_LESS_EQUAL,
    TERM_GREATER,
    TERM_GREATER_EQUAL,
    TERM_EQUAL,
    TERM_NOT_EQUAL
};

enum { MAX_TERMS = 10, LETTERS = 26, DIGIT = 2, NULL_LINE = 643 };

extern "C" void *memset(void *target, int value, unsigned int size);
int formatXacText(const char *text, char *buffer, unsigned int size, unsigned short *depth, const SXacVariable *variables,
    unsigned int count, const void *context) __asm__("FUN_08ea2e98");

extern const unsigned char characterTypes[] __asm__("d_098758f5");
extern const char termRanks[] __asm__("d_0987f708");

extern const char getVarStringVariablesTxtText[] __asm__("s_0987f5cc");

#define isDigit(character) ((*(characterTypes + (unsigned char)(character)) >> DIGIT) & 1)

int formatXacText(const char *text, char *buffer, unsigned int size, unsigned short *depth, const SXacVariable *variables,
    unsigned int count, const void *context)
{
    short indexes[LETTERS];
    SXacTerm terms[MAX_TERMS];
    if (__builtin_expect(!variables || !text, 0) || !buffer) {
        navTrace(xacTraceChannel, getVarStringVariablesTxtText, -1, NULL_LINE);
        return -1;
    }
    memset(indexes, 0, sizeof(indexes));
    unsigned int index;
    for (index = 0; index < count; index++) {
        if (variables[index].m_name >= 'A' && variables[index].m_name <= 'Z')
            indexes[variables[index].m_name - 'A'] = index + 1;
    }
    short length = 0;
    while (*text) {
        if ((unsigned char)*text == '@') {
            text++;
            unsigned int used = 0;
            while (*text) {
                if (used >= MAX_TERMS)
                    return -1;
                bool isNegative;
                unsigned char character = *text;
                switch (character) {
                case 'A' ... 'Z': {
                    index = indexes[character - 'A'];
                    text++;
                    terms[used].m_type = TERM_VALUE;
                    terms[used++].m_value = index ? variables[index - 1].m_value : 0;
                    break;
                }
                case '-':
                    isNegative = true;
                    text++;
                    goto NUMBER;
                case '0' ... '9':
                    isNegative = false;
NUMBER:
                    terms[used].m_type = TERM_VALUE;
                    terms[used].m_value = 0;
                    while (isDigit(*text)) {
                        terms[used].m_value = terms[used].m_value * 10 + (unsigned char)*text - '0';
                        text++;
                    }
                    if (isNegative)
                        terms[used].m_value = -terms[used].m_value;
                    used++;
                    break;
                case '~':
                    terms[used].m_type = TERM_VALUE;
                    terms[used].m_value = length == 0;
                    used++;
                    text++;
                    break;
                case '&':
                    terms[used].m_type = TERM_AND;
                    terms[used].m_value = 0;
                    used++;
                    text++;
                    if (*text == '&')
                        text++;
                    break;
                case '|':
                    terms[used].m_type = TERM_OR;
                    terms[used].m_value = 0;
                    used++;
                    text++;
                    if (*text == '|')
                        text++;
                    break;
                case '<':
                    text++;
                    if (*text == '=') {
                        terms[used].m_type = TERM_LESS_EQUAL;
                        terms[used].m_value = 0;
                        used++;
                        text++;
                    } else {
                        terms[used].m_type = TERM_LESS;
                        terms[used].m_value = 0;
                        used++;
                    }
                    break;
                case '>':
                    text++;
                    if (*text == '=') {
                        terms[used].m_type = TERM_GREATER_EQUAL;
                        terms[used].m_value = 0;
                        used++;
                        text++;
                    } else {
                        terms[used].m_type = TERM_GREATER;
                        terms[used].m_value = 0;
                        used++;
                    }
                    break;
                case '!':
                    terms[used].m_type = TERM_NOT_EQUAL;
                    terms[used].m_value = 0;
                    used++;
                    text++;
                    if (*text == '=')
                        text++;
                    break;
                case '=':
                    terms[used].m_type = TERM_EQUAL;
                    terms[used].m_value = 0;
                    used++;
                    text++;
                    if (*text == '=')
                        text++;
                    break;
                case '#':
                    terms[used].m_type = TERM_END;
                    terms[used].m_value = 0;
                    used++;
                    text++;
                    break;
                case ' ':
                    used++;
                    text++;
                    break;
                default:
                    return -1;
                }
                for (;;) {
                    if (used > 3 && !terms[used - 2].m_type && !terms[used - 4].m_type
                        && termRanks[terms[used - 1].m_type] <= termRanks[terms[used - 3].m_type]) {
                        int left = terms[used - 4].m_value;
                        int right = terms[used - 2].m_value;
                        int result;
                        switch (terms[used - 3].m_type) {
                        default:
                            return -1;
                        case TERM_AND:
                            result = left && right;
                            break;
                        case TERM_OR:
                            result = left || right;
                            break;
                        case TERM_LESS:
                            result = left < right;
                            break;
                        case TERM_LESS_EQUAL:
                            result = left <= right;
                            break;
                        case TERM_GREATER:
                            result = left > right;
                            break;
                        case TERM_GREATER_EQUAL:
                            result = left >= right;
                            break;
                        case TERM_EQUAL:
                            result = left == right;
                            break;
                        case TERM_NOT_EQUAL:
                            result = left != right;
                            break;
                        }
                        terms[used - 4].m_value = result;
                        terms[used - 3] = terms[used - 1];
                        used -= 2;
                        continue;
                    }
                    break;
                }
                if (used && terms[used - 1].m_type == TERM_END) {
                    used--;
                    break;
                }
            }
            if (used != 1 || terms[0].m_type)
                return -1;
            if (terms[0].m_value) {
                bool isDone = false;
                do {
                    switch ((unsigned char)*text) {
                    case '#':
                        text++;
                    case 0:
                        isDone = true;
                        break;
                    case '[': {
                        text++;
                        char character = *text;
                        if (character >= 'A' && character <= 'Z') {
                            int index = indexes[(unsigned char)character - 'A'] - 1;
                            const SXacVariable *variable = &variables[index];
                            text++;
                            if (variable->m_print) {
                                int printed = variable->m_print(context, variable->m_value, buffer, size, depth);
                                if (printed < 0)
                                    return printed;
                                buffer += printed;
                                size -= printed;
                                length += printed;
                            }
                            if (*text++ != ']')
                                return -1;
                            continue;
                        }
                        if ((unsigned char)character != '[')
                            return -1;
                    }
                    default:
                        length++;
                        if (size <= 1) {
                            *buffer = 0;
                            return length;
                        }
                        *buffer++ = *text++;
                        size--;
                    }
                } while (!isDone);
                *buffer = 0;
            } else {
                while (*text) {
                    if ((unsigned char)*text++ == '#')
                        break;
                }
            }
        } else {
            length++;
            if (size <= 1)
                return length;
            *buffer++ = *text++;
            *buffer = 0;
            size--;
        }
    }
    length++;
    return length;
}
