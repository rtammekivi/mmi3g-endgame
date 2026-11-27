/* asmtree-cflags: -gcc=2.95 -O1 */
void mm_text_swap(const void *src, void *dst, int len, unsigned fcc) __asm__("FUN_08081ae0");
int mm_text_to_int(const void *s, int len, unsigned fcc, int *out) __asm__("FUN_08081de0");

int mm_value_convert(unsigned sfcc, const void *src, int len, unsigned dfcc, void *out) __asm__("FUN_080822a0");

#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])
#define IS_TEXT(f) ((f) == FCC("TXT1") || (f) == FCC("UTF8") || (f) == FCC("TXT0") || \
                    (f) == FCC("TX2T") || (f) == FCC("TXT2") || (f) == FCC("2TXT") || \
                    (f) == FCC("TX4T") || (f) == FCC("TXT4") || (f) == FCC("4TXT"))

int mm_value_convert(unsigned sfcc, const void *src, int len, unsigned dfcc, void *out)
{
    unsigned char buf[256];
    unsigned v;
    int r = 0;

    if (dfcc == FCC("BOOL")) {
        if (sfcc != dfcc)
            r = 22;
        else
            *(int *)out = *(const int *)src;
    } else if (dfcc == 0x4e554d32) {
        if (IS_TEXT(sfcc)) {
            mm_text_swap(src, buf, len, sfcc);
            mm_text_to_int(buf, len, sfcc, (int *)&v);
            *(short *)out = v;
        } else if (sfcc == 0x4e554d32)
            *(short *)out = *(const short *)src;
        else if (sfcc == 0x4e554d34)
            *(short *)out = *(const short *)src;
        else if (sfcc == 0x4e554d38)
            *(short *)out = *(const short *)src;
        else
            *(short *)out = 0;
    } else if (dfcc == 0x4e554d34) {
        if (IS_TEXT(sfcc)) {
            mm_text_swap(src, buf, len, sfcc);
            mm_text_to_int(buf, len, sfcc, (int *)&v);
            *(int *)out = v;
        } else if (sfcc == 0x4e554d32)
            *(int *)out = *(const short *)src;
        else if (sfcc == 0x4e554d34)
            *(int *)out = *(const int *)src;
        else if (sfcc == 0x4e554d38)
            *(int *)out = *(const int *)src;
        else
            *(int *)out = 0;
    } else if (dfcc == 0x4e554d38) {
        if (IS_TEXT(sfcc)) {
            mm_text_swap(src, buf, len, sfcc);
            mm_text_to_int(buf, len, sfcc, (int *)&v);
            *(long long *)out = v;
        } else if (sfcc == 0x4e554d32)
            *(long long *)out = *(const short *)src;
        else if (sfcc == 0x4e554d34)
            *(long long *)out = *(const int *)src;
        else if (sfcc == 0x4e554d38)
            *(long long *)out = *(const long long *)src;
        else
            *(long long *)out = 0;
    } else
        r = 22;
    return r;
}
