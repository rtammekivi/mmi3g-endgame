/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strlen=0x08045d20 */
#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])

struct text_enc {
    const char *name;
    char fcc[4];
};

extern const struct text_enc text_encs[] __asm__("d_082a2104");
extern int (*convert_to_utf8)(const void *src, char *dst, unsigned short len, unsigned short max, const char *enc) __asm__("d_0838098c");

unsigned strlen(const char *s);

int mm_text_convert(const void *src, char *dst, int len, int max, unsigned fcc) __asm__("FUN_080836a0");

int mm_text_convert(const void *src, char *dst, int len, int max, unsigned fcc)
{
    const struct text_enc *e;
    const char *enc;

    if (convert_to_utf8 == 0)
        return -1;
    for (e = text_encs; (enc = e->name); e++)
        if (FCC(e->fcc) == fcc)
            break;
    if (convert_to_utf8(src, dst, len, max, enc))
        return -1;
    return strlen(dst);
}
