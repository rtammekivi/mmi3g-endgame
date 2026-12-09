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

extern const unsigned char pes_sub_ids[4] __asm__("d_082ad4ac");
extern const unsigned char pes_sub_skips[4] __asm__("d_082ad4b0");
static inline unsigned char pes_sub_id(const int &t) { return pes_sub_ids[t]; }
static inline unsigned char pes_sub_skip(const int &t) { return pes_sub_skips[t]; }

int pes_parse_sub(void *self, const unsigned char *buf, unsigned int *len, unsigned int *pos, int *valid, unsigned int *pts, int type) __asm__("FUN_080dcb00");
int pes_parse_sub(void *self, const unsigned char *buf, unsigned int *len, unsigned int *pos, int *valid, unsigned int *pts, int type)
{
    char id = 0;
    (void)&id;
    for (*pos = 0; __builtin_expect(*pos + 6 < *len, 1);) {
        const char *h = (const char *)buf + *pos;
        if (h[0] != 0 || h[1] != 0 || h[2] != 1)
            break;
        id = h[3];
        switch ((unsigned char)id) {
        case 0xba:
            *pos += 14;
            break;
        case 0xbb:
        case 0xbe:
            *pos += buf[*pos + 4] << 8 | buf[*pos + 5];
            break;
        case 0xbd: {
            unsigned int l = buf[*pos + 4] << 8 | buf[*pos + 5];
            if (l + 6 < *len)
                *len = l + *pos + 6;
            const unsigned char *e = buf + *pos + 6;
            const unsigned char *b = e + 1;
            *valid = (unsigned char)(*b++ >> 6) != 0;
            unsigned int n = *b++ + 3;
            unsigned int t = (*b++ & 14) << 29;
            t |= *b++ << 22;
            t |= (*b++ >> 1) << 15;
            t |= *b++ << 7;
            t |= *b >> 1;
            *pts = t;
            unsigned char sid = pes_sub_id(type);
            if ((e[n] & 0xf8) != sid)
                break;
            *pos = *pos + pes_sub_skip(type) + n;
            return 0;
        }
        case 0xbf:
        default:
            return 0x8000000a;
        }
    }
    return 0x8000000a;
}
