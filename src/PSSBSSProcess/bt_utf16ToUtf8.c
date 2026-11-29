/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CSet_UTF8_Encode(int c, char *out) __asm__("CSet_UTF8_Encode");

int bt_utf16ToUtf8(const unsigned char *in, unsigned int inlen, char *out, unsigned int *len) __asm__("FUN_082128f8");

int bt_utf16ToUtf8(const unsigned char *in, unsigned int inlen, char *out, unsigned int *len)
{
    unsigned int o = 0;
    unsigned int i;
    unsigned int cp;
    signed char c;
    char buf[8];
    char *q;

    if (out == 0)
        *len = 0;
    if (inlen & 1)
        return 1;
    for (i = 0; i < inlen; i += 2) {
        c = *in;
        if ((c & 0xfc) != 0xd8) {
            cp = ((unsigned char)c << 8) + (unsigned char)in[1];
            in += 2;
        } else {
            i += 2;
            if (i >= inlen)
                goto err;
            {
                register unsigned int t __asm__ ("r0");
                register unsigned int a __asm__ ("r0");
                signed char b;
                cp = (((c << 2 & 0xc) | ((signed char)in[1] >> 6 & 3)) + 1) << 16 | (in[1] & 0x3f) << 10;
                a = (in[2] & 3) << 8;
                b = in[3];
                cp |= a;
                t = (unsigned char)b;
                cp |= t;
            }
            in += 4;
        }
        if (CSet_UTF8_Encode(cp, buf) != 0)
            return 1;
        q = buf;
        while (*q != 0) {
            if (out == 0) {
                q++;
                (*len)++;
            } else {
                if (o >= *len)
                    goto err;
                out[o++] = *q++;
            }
            continue;
err:
            return 4;
        }
    }
    if (out == 0)
        (*len)++;
    else if (o < *len)
        out[o] = 0;
    else
        return 4;
    return 0;
}
