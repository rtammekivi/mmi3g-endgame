/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
char Base64_EncodeChar(int c) __asm__("FUN_08104f7c");
int Base64_Encode(const unsigned char *src, unsigned int len, char *dst, unsigned int *dstLen) __asm__("FUN_08104fc4");

int Base64_Encode(const unsigned char *src, unsigned int len, char *dst, unsigned int *dstLen)
{
    unsigned int rem = 0;
    unsigned int i;
    unsigned int out = 0;
    unsigned int k = 0;
    unsigned int n = 0;

    if (dst == 0)
        *dstLen = 0;
    for (i = 0; i < len; ) {
        switch (k) {
        case 0:
            out = *src >> 2;
            rem = (*src & 3) << 4;
            src++;
            k++;
            i++;
            break;
        case 1:
            out = (*src >> 4) | rem;
            rem = (*src & 15) << 2;
            src++;
            k++;
            i++;
            break;
        case 2:
            out = (((*src & 0xc0) >> 6) & 0x03) | rem;
            rem = *src & 63;
            src++;
            k++;
            i++;
            break;
        case 3:
            out = rem;
            k = 0;
            break;
        }
        if (dst == 0)
            (*dstLen)++;
        else {
            if (n < *dstLen) {
                char *q = dst++;
                *q = Base64_EncodeChar(out);
                n++;
            } else
                return 4;
        }
    }
    if (k != 0) {
        if (dst == 0)
            (*dstLen)++;
        else {
            if (n >= *dstLen)
                return 4;
            {
                char *q = dst++;
                *q = Base64_EncodeChar(rem);
            }
            n++;
        }
        for (; k <= 2; k++) {
            if (dst == 0)
                (*dstLen)++;
            else {
                if (n < *dstLen) {
                    *dst++ = '=';
                    n++;
                } else
                    return 4;
            }
        }
    }
    if (dst == 0)
        (*dstLen)++;
    else {
        if (n >= *dstLen)
            return 4;
        *dst = 0;
    }
    return 0;
}
