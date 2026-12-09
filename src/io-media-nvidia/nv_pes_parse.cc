/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool pes_is_audio(const char &c)
{
    return (c & 0xf8) == 0xd0 || (c & 0xf8) == 0xc0;
}

int pes_parse(void *self, const unsigned char *buf, unsigned int len, unsigned int *pos, int *valid, unsigned int *pts) __asm__("FUN_080dc9a0");
int pes_parse(void *self, const unsigned char *buf, unsigned int len, unsigned int *pos, int *valid, unsigned int *pts)
{
    register char z __asm__("r0") = 0;
    char id = z;
    for (*pos = 0; *pos + 6 < len;) {
        const char *h = (const char *)buf + *pos;
        if (h[0] != 0 || h[1] != 0 || h[2] != 1)
            break;
        int c = h[3];
        id = c;
        if (pes_is_audio(id)) {
            register int t __asm__("r0");
            t = c & -8;
            c = t;
            id = t;
        }
        switch ((unsigned char)c) {
        case 0xba:
            *pos += 14;
            break;
        case 0xbb:
        case 0xbe:
            *pos += buf[*pos + 4] << 8 | buf[*pos + 5];
            break;
        case 0xc0:
        case 0xd0: {
            const unsigned char *b = buf + *pos + 7;
            *valid = (unsigned char)(*b++ >> 6) != 0;
            unsigned int n = *b++;
            unsigned int t = (*b++ & 14) << 29;
            t |= *b++ << 22;
            t |= (*b++ >> 1) << 15;
            t |= *b++ << 7;
            t |= *b >> 1;
            *pts = t;
            *pos = n + *pos + 9;
            return 0;
        }
        default:
            return 0x8000000a;
        }
    }
    return 0x8000000a;
}
