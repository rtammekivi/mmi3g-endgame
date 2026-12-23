/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
enum { MaxNumber = 1000, NoDigit = 100 };

extern const unsigned char g_characterTypes[] __asm__("d_098758f5");

int toUpper(int character) __asm__("FUN_08e855f8");

int scanWidth(const char **text, int *length) __asm__("FUN_08e87080");
int skipSpaces(const char **text) __asm__("FUN_08e870e8");
int getDigit(int character, int base) __asm__("FUN_08e87128");
int scanSign(const char **text, char *isNegative, int *length) __asm__("FUN_08e8717c");
double getPowerOfTen(unsigned exponent) __asm__("FUN_08e871c8");

static inline int isDigit(unsigned char character) { return (g_characterTypes[character] >> 2) & 1; }

static inline int isSpace(unsigned char character) { return (g_characterTypes[character] >> 3) & 1; }

int scanWidth(const char **text, int *length)
{
    int value = 0;
    while (isDigit(**text) && *length) {
        value = value * 10 + *(*text)++ - '0';
        if (value > MaxNumber)
            value = MaxNumber;
        (*length)--;
    }
    return value;
}

int skipSpaces(const char **text)
{
    char character = **text;
    while (isSpace(character)) {
        (*text)++;
        character = **text;
    }
    return character;
}

int getDigit(int character, int base)
{
    char digit = toUpper(character);
    if (digit >= 'A' && digit <= 'Z')
        digit = digit - 'A' + 10;
    else if (isDigit(digit))
        digit -= '0';
    else
        return NoDigit;
    if (digit >= base)
        return NoDigit;
    return digit;
}

int scanSign(const char **text, char *isNegative, int *length)
{
    int character = skipSpaces(text);
    switch (character) {
    case '+':
    case '-':
        if (*length) {
            (*length)--;
            if (character == '-')
                *isNegative = 1;
            (*text)++;
            character = **text;
        }
    }
    return character;
}

double getPowerOfTen(unsigned exponent)
{
    double factor = 10;
    double result = 1;
    while (exponent) {
        if (exponent & 1)
            result *= factor;
        exponent >>= 1;
        if (!exponent)
            break;
        factor *= factor;
    }
    return result;
}
