/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
typedef unsigned short wide;

enum { HALF_KATAKANA_FIRST = 0xff61, HALF_KATAKANA_WRAP = 0x10000 - HALF_KATAKANA_FIRST, HALF_KATAKANA_COUNT = 63, HALF_SYMBOL_FIRST = 0xffe8, HALF_SYMBOL_COUNT = 7 };

wide widthKey(wide c) __asm__("FUN_085c9bb0");
int compareIgnoringWidth(void *context, const wide *a, unsigned aLength, const wide *b, unsigned bLength) __asm__("FUN_085c9c10");

extern const wide katakanaKeys[HALF_KATAKANA_COUNT] __asm__("d_09a37bca");
extern const wide symbolKeys[HALF_SYMBOL_COUNT] __asm__("d_09a37bbc");

wide widthKey(wide c)
{
    if ((wide)(c + HALF_KATAKANA_WRAP) < HALF_KATAKANA_COUNT)
        return katakanaKeys[c - HALF_KATAKANA_FIRST];
    if ((wide)(c - HALF_SYMBOL_FIRST) < HALF_SYMBOL_COUNT)
        return symbolKeys[c - HALF_SYMBOL_FIRST];
    if (c)
        return c + 70;
    return 0;
}

static inline int isInside(unsigned i, unsigned aLength, unsigned bLength)
{
    return i < aLength && i < bLength;
}

int compareIgnoringWidth(void *, const wide *a, unsigned aLength, const wide *b, unsigned bLength)
{
    for (unsigned i = 0; isInside(i, aLength, bLength); i++) {
        wide aKey = widthKey(a[i]);
        wide bKey = widthKey(b[i]);
        if (aKey > bKey)
            return 1;
        if (aKey < bKey)
            return -1;
    }
    if (aLength > bLength)
        return bLength == 0 ? -1 : 1;
    if (aLength < bLength)
        return aLength == 0 ? 1 : -1;
    return 0;
}
