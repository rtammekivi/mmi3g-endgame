/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memcpy=0x0804524c */
void *memcpy(void *d, const void *s, unsigned n);
int mm_text_convert(const void *src, char *dst, int len, int max, unsigned fcc) __asm__("FUN_080836a0");
void mm_text_swap(const void *src, void *dst, int len, unsigned fcc) __asm__("FUN_08081ae0");
void u16_to_u32(const unsigned short *src, unsigned *dst, int n) __asm__("FUN_08081960");
int cp1252_to_utf8(const char *src, char *dst, int *len, int max) __asm__("FUN_080819a0");

int mm_text_normalize(char *dst, const void *src, int len, unsigned *fcc) __asm__("FUN_08082060");

#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])

int mm_text_normalize(char *dst, const void *src, int len, unsigned *fcc)
{
    unsigned char buf[256];
    int n;
    int max;
    int i;

    n = mm_text_convert(src, dst, len, sizeof(buf), *fcc);
    if (n >= 0) {
        *fcc = FCC("UTF8");
        return n;
    }
    n = len;
    if (*fcc == FCC("TX2T") || *fcc == FCC("TXT2") || *fcc == FCC("2TXT"))
        max = 126;
    else if (*fcc == FCC("TXT1") || *fcc == FCC("UTF8") || *fcc == FCC("TXT0") ||
             *fcc == FCC("TX4T") || *fcc == FCC("TXT4") || *fcc == FCC("4TXT"))
        max = 252;
    else
        goto bad;
    if (n > max)
        n = max;
    if (0) {
bad:
        return -1;
    }
    mm_text_swap(src, dst, n, *fcc);
    if (*fcc == FCC("TX2T") || *fcc == FCC("TXT2") || *fcc == FCC("2TXT")) {
        u16_to_u32((unsigned short *)dst, (unsigned *)buf, n / 2);
        n *= 2;
        memcpy(dst, buf, n);
        *fcc = 0x54583454;
    } else if (*fcc == FCC("TXT1") || *fcc == FCC("TXT0")) {
        cp1252_to_utf8(src, dst, &len, 252);
        n = len;
        *fcc = 0x55544638;
    }
    for (i = 0; i < 4; i++)
        dst[n + i] = 0;
    return n;
}
