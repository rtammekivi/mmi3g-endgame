/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

static inline int Lex_Hash(const char *s)
{
    int hash = 0;
    int i;

    for (i = 0; *s != 0; i++)
        hash += (unsigned char)*s++ * (i + 435);
    return hash;
}

static inline void Lex_InitCrypto(void)
{
    if (crypto_ready == 0) {
        CRYPTO_InitData();
        crypto_ready = 1;
    }
}

static inline int Lex_Compare(const unsigned char *a, const unsigned char *b)
{
    while (*a == *b && *a != 0) {
        a++;
        b++;
    }
    return *a - *b;
}

int LexFind_GetText(struct LexFind *find, const char *text, int *found, unsigned short *left, unsigned short *right, int *partial, unsigned short *extra)
{
    int skipped = 0;
    unsigned short extraBits = 0;
    unsigned short bits;
    const unsigned char *pos;
    unsigned short leftBits = 0;
    unsigned short rightBits = 0;
    int i;

    if (find == 0 || text == 0 || found == 0 || left == 0 || right == 0 || partial == 0 || extra == 0)
        return 0x5101;
    find->f360 = 0;
    find->f216 = StarRec_PAL_strlen(text) + 1;
    find->left = 0;
    if (find->f148 == 0 || find->f160 < find->f216) {
        void *p = internStarRec_PAL_realloc(find->f148, find->f216);

        if (p == 0)
            return 0x5110;
        find->f148 = p;
        find->f160 = find->f216;
    }
    find->hash = Lex_Hash(text);
    Lex_InitCrypto();
    CRYPTO_DeCodeString(text, find->f148);
    for (i = 0; i < find->f4; i++) {
        struct LexTab *tab;
        int offset;

        if (find->left != 0 && find->layers[i].f12 != find->layers[i - 1].f12)
            break;
        tab = &find->layers[i].file->tab;
        offset = LexTab_ReadOffset(tab->f36, find->hash % tab->f0[8]);
        if (offset != -1) {
            const unsigned char *p = (unsigned char *)tab->f40 + offset;

            for (;;) {
                const unsigned char *q = p;
                int len = *q++ << 8;
                int diff;
                int last;

                len += *q;
                diff = Lex_Compare(p + 2, find->f148);
                last = len > 0x7fff;
                len &= 0x7fff;
                if (diff == 0) {
                    pos = p + find->f216 + 2;
                    find->f220 = (int)pos;
                    LexFind_ReadBits(find, &pos, i, 0);
                    if (find->len == 0 || find->leftBits != 0) {
                        leftBits |= find->leftBits;
                        rightBits |= find->rightBits;
                        if (p + len == pos) {
                            extraBits |= find->leftBits;
                        } else if (*pos == 1 && tab->f0[2] > 3) {
                            pos++;
                            Lex_ReadBits(&pos, &bits, find->layers[i].left);
                            extraBits |= bits;
                        } else {
                            skipped++;
                        }
                        if (++find->left == 1) {
                            find->span.firstLayer = find->span.layer = i;
                            find->first = find->pos = (unsigned char *)pos;
                            find->span.firstEnd = find->span.end = (unsigned char *)p + len;
                        }
                    }
                    break;
                }
                if (diff > 0)
                    break;
                if (last)
                    break;
                p += len;
            }
        }
    }
    find->count = find->left;
    find->leftMask = 0xffff;
    find->rightMask = 0xffff;
    if (skipped != 0 && skipped != find->left)
        return 0x518a;
    *found = find->left != 0;
    *partial = skipped != 0;
    *left = leftBits & find->defaultLeft;
    *right = rightBits;
    *extra = extraBits;
    if (*found != 0 && skipped == 0 && extraBits == 0 && find->len != 0)
        return 0x518c;
    return 0;
}
