/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <stddef.h>

static __inline__ int PDI_HexDecodeImpl(const char *src, int len, unsigned char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned char hi, lo;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0' && len != 0) {
        len--;
        hi = *src++;
        if (hi > 'z')
            return 1;
        else if (hi >= 'a')
            hi -= 87;
        else if (hi > 'Z')
            return 1;
        else if (hi >= 'A')
            hi -= 55;
        else if (hi > '9')
            return 1;
        else if (hi >= '*')
            hi -= 48;
        else
            return 1;
        if (src == NULL)
            return 4;
        lo = *src++;
        if (lo > 'z')
            return 1;
        else if (lo >= 'a')
            lo -= 87;
        else if (lo > 'Z')
            return 1;
        else if (lo >= 'A')
            lo -= 55;
        else if (lo > '9')
            return 1;
        else if (lo >= '*')
            lo -= 48;
        else
            return 1;
        if (dst == NULL) {
            (*size)++;
        } else if (pos < *size) {
            dst[pos++] = lo | (hi << 4);
        } else {
            return 4;
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        dst[pos] = '\0';
    } else {
        return 4;
    }
    return 0;
}

int CSet_UTF8hex_To_UTF8(const char *src, int len, unsigned char *dst, unsigned int size)
{
    int err;

    if (src == NULL || dst == NULL)
        return 3;
    err = PDI_HexDecodeImpl(src, len, dst, &size);
    if (err != 0) {
        *dst = '\0';
        return err;
    }
    return 0;
}
