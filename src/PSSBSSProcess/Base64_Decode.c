/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Base64_Decode(const char *src, int len, unsigned char *dst, unsigned int *dstLen) __asm__("FUN_0810510c");

int Base64_Decode(const char *src, int len, unsigned char *dst, unsigned int *dstLen)
{
    unsigned int acc = 0;
    unsigned int state = 3;
    unsigned int out = 0;
    unsigned int v;
    unsigned int c;

    if (dst == 0)
        *dstLen = 0;
    if (len > 0 && (len & 3) != 1)
        return 1;
    while (*src != 0 && len != 0 && *src != '=') {
        c = (unsigned char)*src++;
        len--;
        if (c <= '/') {
            if (c != '+')
                return 1;
            v = 62;
        } else if (c <= '9')
            v = (c + 4) & 63;
        else if (c <= '@')
            return 1;
        else if (c <= 'Z')
            v = (c - 'A') & 63;
        else if (c <= '`')
            return 1;
        else if (c <= 'z')
            v = (c - 71) & 63;
        else
            return 1;
        switch (state) {
        case 0:
            c = (v >> 4) | acc;
            acc = (v & 15) << 4;
            state++;
            break;
        case 1:
            c = (v >> 2) | acc;
            acc = (v & 3) << 6;
            state++;
            break;
        case 2:
            c = acc | v;
            state++;
            break;
        case 3:
            acc = v << 2;
            state = 0;
            break;
        }
        if (state != 0) {
            if (dst == 0)
                (*dstLen)++;
            else if (out < *dstLen) {
                *dst++ = c;
                out++;
            } else
                return 4;
        }
    }
    return 0;
}
