/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STextEncoding;

signed char latinToUpper(const struct STextEncoding *encoding, int character) __asm__("FUN_08e7f1da");
signed char latinToLower(const struct STextEncoding *encoding, int character) __asm__("FUN_08e7f68c");
signed char byteToLower(const struct STextEncoding *encoding, int character) __asm__("FUN_08e7fafc");
char foldByte(const struct STextEncoding *encoding, unsigned char character) __asm__("FUN_08e7fafc");

char *utf8Copy(const struct STextEncoding *encoding, char *buffer, int size, const char *text, int length) __asm__("FUN_08e7ecb4");
char *latinCopy(const struct STextEncoding *encoding, char *buffer, int size, const char *text, int length) __asm__("FUN_08e7f59c");
char *byteCopy(const struct STextEncoding *encoding, char *buffer, int size, const char *text, int length) __asm__("FUN_08e7feac");
const char *latinFindText(const struct STextEncoding *encoding, const char *text, const char *wanted) __asm__("FUN_08e7f4f8");
const char *byteFindText(const struct STextEncoding *encoding, const char *text, const char *wanted) __asm__("FUN_08e7fdf8");
int latinTextToUpper(const struct STextEncoding *encoding, const char *text, char *buffer, int size) __asm__("FUN_08e7f778");
int latinTextToLower(const struct STextEncoding *encoding, const char *text, char *buffer, int size) __asm__("FUN_08e7f7fc");
int byteTextToLower(const struct STextEncoding *encoding, const char *text, char *buffer, int size) __asm__("FUN_08e7fff0");
int byteCompareFolded(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right) __asm__("FUN_08e7fb18");
int byteCompareFoldedLength(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, int length) __asm__("FUN_08e7fb90");
int byteFindDifference(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, int length, int *position) __asm__("FUN_08e7fc58");
int byteFindFoldedDifference(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, int length, int *position) __asm__("FUN_08e7fccc");

#define DEFINE_COPY(name) \
    char *name(const struct STextEncoding *encoding, char *buffer, int size, const char *text, int length) \
    { \
        if (buffer == 0 || text == 0) \
            return 0; \
        if (size < 0 || length < 0) \
            return 0; \
        if (size > 0) { \
            char *end = buffer; \
            while (--size && length > 0 && *text) { \
                *end++ = *text++; \
                length--; \
            } \
            *end = 0; \
        } \
        if (size == 0 && length > 0 && *text) \
            return 0; \
        return buffer; \
    }

DEFINE_COPY(utf8Copy)
DEFINE_COPY(latinCopy)
DEFINE_COPY(byteCopy)

const char *latinFindText(const struct STextEncoding *encoding, const char *text, const char *wanted)
{
    const char *cursor;
    if (text == 0 || wanted == 0)
        return 0;
    if (*wanted == 0)
        return text;
    cursor = text;
    for (; *cursor; cursor++) {
        const char *left = cursor;
        const char *right = wanted;
        while (*left && *right && *left == *right) {
            left++;
            right++;
        }
        if (*right == 0)
            return cursor;
    }
    return 0;
}

const char *byteFindText(const struct STextEncoding *encoding, const char *text, const char *wanted)
{
    const char *cursor;
    if (text == 0 || wanted == 0)
        return 0;
    cursor = text;
    if (*wanted == 0)
        return cursor;
    for (; *cursor; cursor++) {
        const char *left = cursor;
        const char *right = wanted;
        while (*left && *right && *left == *right) {
            left++;
            right++;
        }
        if (*right == 0)
            return cursor;
    }
    return 0;
}

int latinTextToUpper(const struct STextEncoding *encoding, const char *text, char *buffer, int size)
{
    char *start;
    if (text == 0 || buffer == 0 || size <= 0)
        return 0;
    size--;
    start = buffer;
    while (size > 0 && *text) {
        size--;
        *buffer = latinToUpper(encoding, *text);
        text++;
        buffer++;
    }
    *buffer++ = 0;
    return *text ? start - buffer : buffer - start;
}

int latinTextToLower(const struct STextEncoding *encoding, const char *text, char *buffer, int size)
{
    char *start;
    if (text == 0 || buffer == 0 || size <= 0)
        return 0;
    size--;
    start = buffer;
    while (size > 0 && *text) {
        size--;
        *buffer = latinToLower(encoding, *text);
        text++;
        buffer++;
    }
    *buffer++ = 0;
    return *text ? start - buffer : buffer - start;
}

int byteTextToLower(const struct STextEncoding *encoding, const char *text, char *buffer, int size)
{
    char *start;
    if (text == 0 || buffer == 0 || size <= 0)
        return 0;
    size--;
    start = buffer;
    while (size > 0 && *text) {
        *buffer++ = byteToLower(encoding, *text++);
        size--;
    }
    *buffer++ = 0;
    return *text ? start - buffer : buffer - start;
}

static inline int getSign(int difference)
{
    if (difference < 0)
        return -1;
    return difference > 0;
}

int byteCompareFolded(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right)
{
    int difference;
    unsigned char leftCharacter;
    if (left == 0 || right == 0)
        return 0;
    for (;;) {
        unsigned char rightCharacter = *right++;
        leftCharacter = foldByte(encoding, *left++);
        rightCharacter = foldByte(encoding, rightCharacter);
        difference = leftCharacter - rightCharacter;
        if (difference != 0 || leftCharacter == 0)
            break;
    }
    return getSign(difference);
}

int byteCompareFoldedLength(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, int length)
{
    int difference;
    unsigned char leftCharacter;
    if (left == 0 || right == 0)
        return 0;
    if (length == 0)
        return 0;
    do {
        unsigned char rightCharacter = *right++;
        leftCharacter = foldByte(encoding, *left++);
        rightCharacter = foldByte(encoding, rightCharacter);
        difference = leftCharacter - rightCharacter;
        if (difference != 0 || leftCharacter == 0)
            break;
    } while (--length);
    return getSign(difference);
}

int byteFindDifference(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, int length, int *position)
{
    int i;
    if (left == 0 || right == 0) {
        if (position)
            *position = 0;
        return 0;
    }
    for (i = 0; i < length; i++) {
        unsigned char character = *left++;
        int difference = character - *right++;
        if (difference != 0 || character == 0) {
            if (position)
                *position = i;
            if (difference < 0)
                return -1;
            return difference > 0;
        }
    }
    if (position)
        *position = length;
    return 0;
}

int byteFindFoldedDifference(const struct STextEncoding *encoding, const unsigned char *left, const unsigned char *right, int length, int *position)
{
    int i;
    if (left == 0 || right == 0) {
        if (position)
            *position = 0;
        return 0;
    }
    for (i = 0; i < length; i++) {
        unsigned char rightCharacter = *right++;
        unsigned char leftCharacter = foldByte(encoding, *left++);
        int difference;
        rightCharacter = foldByte(encoding, rightCharacter);
        difference = leftCharacter - rightCharacter;
        if (difference != 0 || leftCharacter == 0) {
            if (position)
                *position = i;
            return getSign(difference);
        }
    }
    if (position)
        *position = length;
    return 0;
}
