/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int SmsPdu_DecodeAddress(const unsigned char *addr, char *out, int arg) __asm__("FUN_0815a568");
int SmsPdu_Unpack7bit(const unsigned char *src, unsigned int srcLen, unsigned int skip, unsigned char *dst,
                      unsigned int dstLen) __asm__("FUN_0815a468");
int SmsPdu_SemiOctetToChar(unsigned int octet) __asm__("FUN_0815a520");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

extern const char str_reserved[] __asm__("s_08350900");

int SmsPdu_DecodeAddress(const unsigned char *addr, char *out, int arg)
{
    const unsigned char *p = addr + 2;
    unsigned int idx = 0;
    unsigned char nib[2];
    unsigned char i;
    struct { unsigned char v; } lo;
    unsigned char hi;
    int n;

    switch ((signed char)addr[1] & 0xf0) {
    case 0xf0:
        StarRec_PAL_strcpy(out, str_reserved);
        idx = StarRec_PAL_strlen(out);
        break;
    case 0xd0:
        n = (addr[0] + 1) >> 1;
        SmsPdu_Unpack7bit(p, n, 0, (unsigned char *)out, arg);
        idx = (unsigned int)(n * 8) / 7;
        break;
    case 0x90:
        out[0] = '+';
        idx = 1;
    case 0x80:
    case 0xa0:
    case 0xb0:
    case 0xc0:
    case 0xe0:
        i = 0;
        if (i < ((addr[0] + 1) >> 1)) {
            do {
                register unsigned char t __asm__ ("r1") = *p++;
                unsigned char b = t;
                lo.v = b & 0xf;
                hi = b >> 4;
                *(volatile unsigned char *)&nib[1] = hi;
                { char c = SmsPdu_SemiOctetToChar(lo.v); out[idx++] = c; }
                { char c = SmsPdu_SemiOctetToChar(hi); out[idx++] = c; }
                if (lo.v == 0xf)
                    break;
                if (hi == 0xf)
                    break;
                i++;
            } while (i < ((addr[0] + 1) >> 1));
            nib[0] = lo.v;
        }
        break;
    }
    out[idx] = 0;
    return 0;
}
