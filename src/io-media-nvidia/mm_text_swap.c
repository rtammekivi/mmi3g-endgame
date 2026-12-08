/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memcpy=0x0804524c */
void *memcpy(void *d, const void *s, unsigned n);

void mm_text_swap(const unsigned char *src, void *dst, int len, unsigned fcc) __asm__("FUN_08081ae0");

#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])
#define LE16(p) ((p)[0] | (p)[1] << 8)
#define LE32(p) ((p)[0] | (p)[1] << 8 | (p)[2] << 16 | (p)[3] << 24)
#define SWAP16(x) ((x) >> 8 & 0xff | (x) << 8)
#define SWAP32(x) ((x) >> 24 & 0xff | (x) >> 8 & 0xff00 | ((x) & 0xff00) << 8 | (x) << 24)

void mm_text_swap(const unsigned char *src, void *dst, int len, unsigned fcc)
{
    register int keep __asm__("r13");
    int native = 1;
    unsigned char tmp[8];
    int i;
    int swap;

    __asm__ volatile ("" : "=r" (keep));
    if (fcc == FCC("TX2T") || fcc == FCC("TXT2") || fcc == FCC("2TXT")) {
        unsigned short *d = dst;
        const volatile unsigned char *p = src;

        if (fcc == 0x54585432)
            swap = 1;
        else if (fcc == 0x32545854)
            swap = 0;
        else {
            swap = 0;
            {
                if (src[0] == 0xfe && src[1] == 0xff) {
                    p += 2;
                    len -= 2;
                } else if (src[0] == 0xff && src[1] == 0xfe) {
                    swap = 1;
                    p += 2;
                    len -= 2;
                }
            }
        }
        if (swap != native)
            for (i = 0; i < len / 2; i++)
                d[i] = SWAP16(LE16(p + 2 * i));
        else
            memcpy(dst, src, len);
    } else if (fcc == FCC("TX4T") || fcc == FCC("TXT4") || fcc == FCC("4TXT")) {
        unsigned *d = dst;
        const volatile unsigned char *p = src;

        if (fcc == 0x54585434)
            swap = 1;
        else if (fcc == 0x34545854)
            swap = 0;
        else {
            swap = 0;
            {
                if (src[0] == 0 && src[1] == 0 && src[2] == 0xfe && src[3] == 0xff) {
                    p += 4;
                    len -= 4;
                } else if (src[0] == 0xff && src[1] == 0xfe && src[2] == 0 && src[3] == 0) {
                    swap = 1;
                    p += 4;
                    len -= 4;
                }
            }
        }
        if (swap != native)
            for (i = 0; i < len / 4; i++)
                d[i] = SWAP32(LE32(p + 4 * i));
        else
            memcpy(dst, src, len);
    } else
        memcpy(dst, src, len);
    __asm__ ("" : : "r" (keep));
}
