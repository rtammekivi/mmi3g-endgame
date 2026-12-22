/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: strchr=0x0804ce00 */
extern "C" char *strchr(const char *text, int character);

enum { WHITESPACE = 324, DIGIT = 32, UPPER = 2 };
enum { KEY_DIGITS = 6, INVALID_NUMBER = 0xfffffff };

unsigned hashNumber(const char *number) __asm__("FUN_085caabc");

extern const short *characterClasses __asm__("d_09a610f0");
extern const signed char letterKeys[] __asm__("d_09a37c58");

static inline int isClass(char character, int classes)
{
    return characterClasses[character] & classes;
}

static inline int isDialed(char character)
{
    int international = character != '+';
    int pause = character != 'p';
    return international & pause;
}

unsigned hashNumber(const char *number)
{
    unsigned key = 0;
    if (number) {
        while (characterClasses[*number] & WHITESPACE)
            number++;
        if (*number == '*' && !strchr(number + 1, '#'))
            number++;
        int star = *number == '*';
        int hash = *number == '#';
        if (star | hash) {
            const char *p = number + 1;
            if (*p != '3')
                return INVALID_NUMBER;
            p++;
            if (*p != '1')
                return INVALID_NUMBER;
            number += 3;
            if (*number++ != '#')
                return INVALID_NUMBER;
        }
        number += *number == '+';
        const char *end = number;
        while (isDialed(*end) && *end != 'w' && *end)
            end++;
        int digits = 0;
        while ((end > number) & (digits <= KEY_DIGITS)) {
            char c = *--end;
            if (isClass(c, UPPER))
                key += letterKeys[c - 'A'] << 4 * digits++;
            else if (isClass(c, DIGIT))
                key += (c - '0') << 4 * digits++;
        }
        while (digits <= KEY_DIGITS)
            key += 15 << 4 * digits++;
    }
    return key;
}
