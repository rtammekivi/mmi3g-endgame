/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
int getCharacterLength(const char *text) __asm__("FUN_08e7e2a4");
int readCharacter(const char *text, int *length) __asm__("FUN_08e7e500");

int getLengthOf(const char *text, int amount) __asm__("FUN_08e7e3d4");
int getLength(const char *text) __asm__("FUN_08e7e42c");
int getAmount(const char *text) __asm__("FUN_08e7e46c");

struct STextEncoding;

const char *utf8Find(const struct STextEncoding *encoding, const char *text, int code) __asm__("FUN_08e7eb38");
const char *utf8FindLast(const struct STextEncoding *encoding, const char *text, int code) __asm__("FUN_08e7eb84");
int utf8IsSpace(const struct STextEncoding *encoding, const char *text) __asm__("FUN_08e7ee14");


int getLengthOf(const char *text, int amount)
{
    if (!text)
        return -3;
    if (amount < 0)
        return -3;
    int total = 0;
    while (--amount >= 0 && *text) {
        int length = getCharacterLength(text);
        if (length <= 0)
            return length;
        total += length;
        text += length;
    }
    return total;
}

int getLength(const char *text)
{
    if (!text)
        return -3;
    int total = 0;
    for (;;) {
        int length = getCharacterLength(text);
        if (length <= 0)
            return length;
        total += length;
        if (!*text)
            return total;
        text += length;
    }
}

int getAmount(const char *text)
{
    if (!text)
        return -3;
    int amount = 0;
    for (;;) {
        int length = getCharacterLength(text);
        if (length <= 0)
            return length;
        amount++;
        if (!*text)
            return amount;
        text += length;
    }
}

const char *utf8Find(const struct STextEncoding *encoding, const char *text, int code)
{
    if (!text)
        return 0;
    while (*text) {
        if (readCharacter(text, 0) == code)
            return text;
        text += getCharacterLength(text);
    }
    return 0;
}

const char *utf8FindLast(const struct STextEncoding *encoding, const char *text, int code)
{
    if (!text)
        return 0;
    const char *last = 0;
    while (*text) {
        if (readCharacter(text, 0) == code)
            last = text;
        text += getCharacterLength(text);
    }
    return last;
}

int utf8IsSpace(const struct STextEncoding *encoding, const char *text)
{
    int code = readCharacter(text, 0);
    if (code == -1)
        return 0;
    if (code <= ' ')
        return 1;
    return 0;
}
