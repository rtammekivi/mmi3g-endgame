/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int sdp_deLen(const unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
int sdp_deCheck(const unsigned char *p, unsigned short len, unsigned char depth) __asm__("FUN_081fa3d0");

int sdp_deCheck(const unsigned char *p, unsigned short len, unsigned char depth)
{
    unsigned short hl;
    unsigned int n;
    unsigned char t;

    if (depth == 0)
        return 0;
    n = sdp_deLen(p, &hl);
    if (n + hl > len)
        return 0;
    if (n == 0)
        return 0;
    t = *p;
    switch (t & 0xf8) {
    case 0x00:
    case 0x28:
        if ((*p & 7) != 0)
            return 0;
        break;
    case 0x08:
    case 0x10:
        if ((*p & 7) > 4)
            return 0;
        break;
    case 0x18:
        if ((t & 7) != 1 && (t & 7) != 2 && (t & 7) != 4)
            return 0;
        break;
    case 0x30:
    case 0x38:
        if ((*p & 7) <= 4)
            return 0;
        if (n == 0)
            break;
        {
            unsigned int i = 0;
            p += hl;
            do {
                if (!sdp_deCheck(p + i, n - i, depth - 1))
                    return 0;
                i += sdp_deLen(p + i, &hl);
                i += hl;
            } while (i < n);
        }
        break;
    case 0x20:
    case 0x40:
        if ((*p & 7) <= 4)
            return 0;
        break;
    }
    return 1;
}
