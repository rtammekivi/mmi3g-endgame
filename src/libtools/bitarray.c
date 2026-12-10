#include <stddef.h>

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *ptr);
void *StarRec_PAL_memset(void *ptr, int value, unsigned int size);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
int StarRec_PAL_memcmp(const void *a, const void *b, unsigned int size);

typedef struct BitArray {
    unsigned int bytes;
    unsigned int bits;
    unsigned char data[1];
} BitArray;

int bitarray_tst(BitArray *a, unsigned int i)
{
    unsigned char *p = a->data;

    return ((unsigned int)p[i >> 3] >> (i & 7)) & 1;
}

void bitarray_clr(BitArray *a, unsigned int i)
{
    unsigned char *p = a->data;

    p[i >> 3] &= ~(1 << (i & 7));
}

void bitarray_set(BitArray *a, unsigned int i)
{
    unsigned char *p = a->data;

    p[i >> 3] |= 1 << (i & 7);
}

BitArray *bitarray_new(unsigned int bits)
{
    unsigned int bytes = (bits + 7) >> 3;
    unsigned int size = bytes + 8;
    unsigned int pad;
    BitArray *a;

    if ((size & 7) != 0)
        pad = 8 - (size & 7);
    else
        pad = 0;
    a = internStarRec_PAL_calloc(1, size + pad);
    if (a != NULL) {
        a->bytes = (bits + 7) >> 3;
        a->bits = bits;
        StarRec_PAL_memset(a->data, 0, (bits + 7) >> 3);
    }
    return a;
}

void *bitarray_cpy(BitArray *dst, BitArray *src, unsigned int size)
{
    return StarRec_PAL_memcpy(dst->data, src->data, size);
}

int bitarray_cmp(BitArray *a, BitArray *b, unsigned int size)
{
    return StarRec_PAL_memcmp(a->data, b->data, size);
}

void *bitarray_clearall(BitArray *a)
{
    return StarRec_PAL_memset(a->data, 0, (a->bits + 7) >> 3);
}

void bitarray_free(BitArray *a)
{
    if (a != NULL)
        internStarRec_PAL_free(a);
}
