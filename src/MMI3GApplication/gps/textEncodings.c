/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
char foldCharacter(unsigned char character) __asm__("FUN_08e7c9c8");
int toUnicode(unsigned char character) __asm__("FUN_08e7e660");
int fromUnicode(int code, unsigned char *character) __asm__("FUN_08e7e670");

int compareIgnoringCaseLength(const unsigned char *left, const unsigned char *right, int length) __asm__("FUN_08e7ca38");
int compareIgnoringCase(const unsigned char *left, const unsigned char *right) __asm__("FUN_08e7c9e4");

struct SCharacterClasses {
    unsigned char m_kinds[4];
};

extern const struct SCharacterClasses characterClasses[][5] __asm__("d_0986f930");

struct STextEncoding;

struct STextEncodingFunctions {
    void *m_slots0[8];
    int (*getCategory)(const struct STextEncoding *encoding, const char *text, int first, int second, int third);
    void *m_slots9[6];
    int (*convert)(const struct STextEncoding *encoding, const char *text, int first, int second, int third);
};

struct STextEncoding {
    const struct STextEncodingFunctions *m_functions;
    int m_language;
};

int latinCompare(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right) __asm__("FUN_08e7f15c");
int latinCompareLength(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, unsigned length) __asm__("FUN_08e7f196");
signed char latinToUpper(const struct STextEncoding *encoding, unsigned char character) __asm__("FUN_08e7f1da");
const char *latinFind(const struct STextEncoding *encoding, const char *text, int code) __asm__("FUN_08e7f450");
const char *latinFindLast(const struct STextEncoding *encoding, const char *text, int code) __asm__("FUN_08e7f4a4");
int latinConvertText(const struct STextEncoding *encoding, const char *text, int first, int second, int third) __asm__("FUN_08e7f614");
int latinIsSpace(const struct STextEncoding *encoding, const unsigned char *text) __asm__("FUN_08e7f630");
signed char latinToLower(const struct STextEncoding *encoding, unsigned char character) __asm__("FUN_08e7f68c");
int latinGetCode(const struct STextEncoding *encoding, const unsigned char *text, int *isValid) __asm__("FUN_08e7f998");
int latinSetCode(const struct STextEncoding *encoding, int code, unsigned char *text, int *isValid) __asm__("FUN_08e7f9cc");
int byteCompare(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right) __asm__("FUN_08e7fa6c");
int byteCompareLength(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, unsigned length) __asm__("FUN_08e7fab0");
const char *byteFind(const struct STextEncoding *encoding, const char *text, int character) __asm__("FUN_08e7fd94");
const char *byteFindLast(const struct STextEncoding *encoding, const char *text, int character) __asm__("FUN_08e7fdcc");
int byteConvertText(const struct STextEncoding *encoding, const char *text, int first, int second, int third) __asm__("FUN_08e7ff24");

int compareIgnoringCase(const unsigned char *left, const unsigned char *right)
{
    for (;;) {
        unsigned char rightCharacter = *right++;
        unsigned char leftCharacter = foldCharacter(*left++);
        int difference;
        rightCharacter = foldCharacter(rightCharacter);
        difference = leftCharacter - rightCharacter;
        if (difference != 0 || leftCharacter == 0)
            return difference;
    }
}

int latinCompare(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right)
{
    if (left == 0 || right == 0)
        return 0;
    int difference;
    unsigned char character;
    for (;;) {
        character = *left++;
        difference = character - *right++;
        if (difference != 0 || character == 0)
            break;
    }
    return difference;
}

int latinCompareLength(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, unsigned length)
{
    if (left == 0 || right == 0 || length == 0)
        return 0;
    int difference;
    unsigned char character;
    do {
        character = *left++;
        difference = character - *right++;
        if (difference != 0 || character == 0)
            break;
    } while (--length);
    return difference;
}

signed char latinToUpper(const struct STextEncoding *encoding, unsigned char character)
{
    if (character <= 96)
        return character;
    if (character <= 122)
        return character - 32;
    if (character <= 222)
        return character;
    if (character == 223)
        return 223;
    if (character == 247)
        return 247;
    if (character != 255)
        return character - 32;
    return 255;
}

const char *latinFind(const struct STextEncoding *encoding, const char *text, int code)
{
    if (!text)
        return 0;
    unsigned char character;
    if (fromUnicode(code, &character) != -1) {
        for (; *text; text++)
            if (*text == character)
                return text;
    }
    return 0;
}

const char *latinFindLast(const struct STextEncoding *encoding, const char *text, int code)
{
    if (!text)
        return 0;
    const char *last = 0;
    unsigned char character;
    if (fromUnicode(code, &character) != -1) {
        for (; *text; text++)
            if (*text == character)
                last = text;
    }
    return last;
}

int latinConvertText(const struct STextEncoding *encoding, const char *text, int first, int second, int third)
{
    return encoding->m_functions->convert(encoding, text, first, second, third);
}

int latinIsSpace(const struct STextEncoding *encoding, const unsigned char *text)
{
    unsigned char kind;
    if (!text)
        return 0;
    kind = characterClasses[*text][encoding->m_language].m_kinds[0];
    if (kind == 0 || kind == ' ')
        return 1;
    return 0;
}

signed char latinToLower(const struct STextEncoding *encoding, unsigned char character)
{
    if (character <= 64)
        return character;
    if (character <= 90)
        return character + 32;
    if (character <= 191)
        return character;
    if (character == 215)
        return 215;
    if (character <= 222)
        return character + 32;
    if (character == 223)
        return 223;
    return character;
}

int latinGetCode(const struct STextEncoding *encoding, const unsigned char *text, int *isValid)
{
    int code = -1;
    if (text)
        code = toUnicode(*text);
    if (isValid)
        *isValid = code != -1;
    return code;
}

int latinSetCode(const struct STextEncoding *encoding, int code, unsigned char *text, int *isValid)
{
    int result = fromUnicode(code, text);
    if (isValid)
        *isValid = result != -1;
    return result;
}

int byteCompare(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right)
{
    if (left == 0 || right == 0)
        return 0;
    int difference;
    unsigned char character;
    for (;;) {
        character = *left++;
        difference = character - *right++;
        if (difference != 0 || character == 0)
            break;
    }
    if (difference < 0)
        return -1;
    return difference > 0;
}

int byteCompareLength(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, unsigned length)
{
    if (left == 0 || right == 0)
        return 0;
    if (length == 0)
        return 0;
    int difference;
    unsigned char character;
    do {
        character = *left++;
        difference = character - *right++;
        if (difference != 0 || character == 0)
            break;
    } while (--length);
    if (difference < 0)
        return -1;
    return difference > 0;
}

const char *byteFind(const struct STextEncoding *encoding, const char *text, int character)
{
    char wanted;
    if (!text)
        return 0;
    wanted = character;
    for (; *text; text++)
        if (*text == wanted)
            return text;
    return 0;
}

const char *byteFindLast(const struct STextEncoding *encoding, const char *text, int character)
{
    const char *last = 0;
    if (text) {
        char wanted = character;
        for (; *text; text++)
            if (*text == wanted)
                last = text;
    }
    return last;
}

int byteConvertText(const struct STextEncoding *encoding, const char *text, int first, int second, int third)
{
    return encoding->m_functions->convert(encoding, text, first, second, third);
}

int compareIgnoringCaseLength(const unsigned char *left, const unsigned char *right, int length)
{
    int difference = 0;
    while (length) {
        unsigned char rightCharacter = *right++;
        unsigned char leftCharacter = foldCharacter(*left++);
        rightCharacter = foldCharacter(rightCharacter);
        difference = leftCharacter - rightCharacter;
        if (difference != 0 || leftCharacter == 0)
            break;
        length--;
    }
    return difference;
}
