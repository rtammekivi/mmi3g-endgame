/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <stddef.h>

static __inline__ int PDI_HexEncodeImpl(const unsigned char *src, char *dst, unsigned int *size)
{
    unsigned int pos = 0;

    if (src == NULL || size == NULL)
        return 3;
    if (dst == NULL)
        *size = 0;
    while (*src != 0) {
        if (dst == NULL) {
            *size += 2;
        } else {
            unsigned char c = *src++;
            unsigned char hi = (c & 0xf0) >> 4;
            unsigned char lo = c & 0x0f;
            if (hi <= 9)
                dst[pos++] = hi + 48;
            else
                dst[pos++] = hi + 55;
            if (lo <= 9)
                dst[pos++] = lo + 48;
            else
                dst[pos++] = lo + 55;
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

int CSet_UTF8_To_UTF8hex(const unsigned char *src, char *dst, unsigned int size)
{
    int err;

    if (src == NULL || dst == NULL)
        return 3;
    err = PDI_HexEncodeImpl(src, dst, &size);
    if (err != 0) {
        *dst = '\0';
        return err;
    }
    return 0;
}
