/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SSpeechItem {
    int m_id;
    unsigned int m_flags;
};

extern char spellBuffer[] __asm__("d_09cb7b04");
extern const short *characterTypes __asm__("d_09a610f0");
extern const short *lowerCase __asm__("d_09a610ec");

const char *spellableText(const char *item) __asm__("FUN_082abf08");

static inline int isDigit(unsigned char c)
{
    return characterTypes[c] & 32;
}

static inline int isSeparator(unsigned char c)
{
    return characterTypes[c] & 0x144;
}

const char *spellableText(const char *item)
{
    int isUsable = 0;
    if (item) {
        const unsigned char *text = (const unsigned char *)item + 7;
        char *target = spellBuffer;
        while (*text && isSeparator(*text))
            text++;
        int isForced = ((const SSpeechItem *)item)->m_flags & 0x100000;
        if (isForced)
            isUsable = 1;
        *target = 0;
        while (*text && !isDigit(*text) && !isSeparator(*text)) {
            char *last = target++;
            *last = lowerCase[*text++];
            isUsable = 1;
            *target = 0;
            if (target - spellBuffer > 8)
                goto end;
        }
        if (isUsable) {
        end:
            return spellBuffer;
        }
    }
    return 0;
}
