/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
struct STextEncoding;

struct STextReader {
    const char *m_text;
    int m_code;
    int m_expansion;
};

int getCharacterLength(const char *text) __asm__("FUN_08e7e2a4");
int getCodeLength(int code) __asm__("FUN_08e7e4ac");
void initReader(struct STextReader *reader, const char *text, int expansion) __asm__("FUN_08e7e8c0");
int readNextCode(struct STextReader *reader) __asm__("FUN_08e7e8d8");
int foldCode(int code) __asm__("FUN_08e803d8");
int compareCodes(int left, int right) __asm__("FUN_08e802fc");
void *memcpy(void *target, const void *source, unsigned length) __asm__("FUN_08049910");

int readCharacter(const char *text, int *length) __asm__("FUN_08e7e500");
int writeCharacter(int code, char *text, int *length) __asm__("FUN_08e7e5c4");
int writeCodes(const int *codes, char *text, int size) __asm__("FUN_08e7e708");
int utf8CompareLength(const struct STextEncoding *encoding, const char *left, const char *right, int length, int isFolded, int *position) __asm__("FUN_08e7e93c");
const char *utf8FindText(const struct STextEncoding *encoding, const char *text, const char *wanted) __asm__("FUN_08e7ebd8");
char *utf8CopyCharacters(const struct STextEncoding *encoding, char *buffer, int size, const char *text, int amount) __asm__("FUN_08e7ed2c");
int convertText(const char *text, char *buffer, int size, int (*convert)(int code)) __asm__("FUN_08e7eebc");

int writeCharacter(int code, char *text, int *length)
{
    int amount;
    int rest;
    if (code < 0 || !text) {
        if (length)
            *length = 0;
        return -1;
    }
    amount = getCodeLength(code);
    if (amount <= 0) {
        if (length)
            *length = 0;
        return -1;
    }
    if (length)
        *length = amount;
    if (amount == 1) {
        *text = code;
        return code;
    }
    *text = 0xfc << (6 - amount);
    rest = code;
    while (--amount) {
        text[amount] = (rest & 0x3f) | 0x80;
        rest >>= 6;
    }
    *text |= rest;
    return code;
}

int writeCodes(const int *codes, char *text, int size)
{
    char buffer[8];
    int length;
    int used;
    int i;
    if (!text || !codes)
        return -1;
    used = 0;
    i = 0;
    while (used < size - 6) {
        int code = writeCharacter(codes[i++], text + used, &length);
        if (code == -1)
            return -1;
        used += length;
        if (!code)
            return used;
    }
    while (used < size) {
        int code = writeCharacter(codes[i++], buffer, &length);
        if (code == -1)
            return -1;
        if (used + length > size)
            return -1;
        memcpy(text + used, buffer, length);
        used += length;
        if (!code)
            return used;
    }
    return -1;
}

int utf8CompareLength(const struct STextEncoding *encoding, const char *left, const char *right, int length, int isFolded, int *position)
{
    struct STextReader leftReader;
    struct STextReader rightReader;
    if (position)
        *position = 0;
    if (!left || !right)
        return 0;
    if (length <= 0)
        return 0;
    initReader(&leftReader, left, 1);
    initReader(&rightReader, right, 1);
    for (;;) {
        int leftCode = readNextCode(&leftReader);
        int rightCode = readNextCode(&rightReader);
        int difference;
        if (leftCode == -1 || rightCode == -1)
            return 0;
        if (isFolded) {
            leftCode = foldCode(leftCode);
            rightCode = foldCode(rightCode);
        }
        difference = compareCodes(leftCode, rightCode);
        if (difference != 0 || leftCode == 0)
            return difference;
        if (--length == 0)
            return difference;
        if (position)
            ++*position;
    }
}

const char *utf8FindText(const struct STextEncoding *encoding, const char *text, const char *wanted)
{
    const char *cursor;
    if (!text || !wanted)
        return 0;
    if (!*wanted)
        return text;
    cursor = text;
    while (*cursor) {
        const char *left = cursor;
        const char *right = wanted;
        int leftLength;
        int rightLength;
        while (*left && *right && readCharacter(left, &leftLength) == readCharacter(right, &rightLength)) {
            left += leftLength;
            right += rightLength;
        }
        if (!*right)
            return cursor;
        cursor += getCharacterLength(cursor);
    }
    return 0;
}

char *utf8CopyCharacters(const struct STextEncoding *encoding, char *buffer, int size, const char *text, int amount)
{
    if (buffer == 0 || text == 0)
        return 0;
    if (size < 0 || amount < 0)
        return 0;
    if (size > 0) {
        char *end = buffer;
        while (--size && amount > 0 && *text) {
            if ((*text & 0xc0) != 0x80)
                amount--;
            *end++ = *text++;
        }
        while (--size && *text && (*text & 0xc0) == 0x80)
            *end++ = *text++;
        if ((*text & 0xc0) == 0x80) {
            end--;
            while (end > buffer && (*end & 0xc0) != 0xc0)
                end--;
            amount++;
        }
        *end = 0;
    }
    if (size == 0 && amount > 0 && *text)
        return 0;
    return buffer;
}

int convertText(const char *text, char *buffer, int size, int (*convert)(int code))
{
    struct STextReader reader;
    char character[8];
    int length;
    char *start;
    if (!text || !buffer || size <= 0 || !convert)
        return 0;
    start = buffer;
    initReader(&reader, text, 2);
    for (;;) {
        int code = readNextCode(&reader);
        if (code == -1)
            return 0;
        if (code == 0)
            break;
        code = convert(code);
        code = writeCharacter(code, size <= 6 ? character : buffer, &length);
        if (code == -1)
            return 0;
        if (size <= 6) {
            if (size <= length) {
                *buffer++ = 0;
                return start - buffer;
            }
            memcpy(buffer, character, length);
        }
        size -= length;
        buffer += length;
    }
    *buffer++ = 0;
    return buffer - start;
}
