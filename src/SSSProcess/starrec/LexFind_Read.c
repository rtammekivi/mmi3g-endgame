/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

static inline void Lex_InitCrypto(void)
{
    if (crypto_ready == 0) {
        CRYPTO_InitData();
        crypto_ready = 1;
    }
}

int LexFind_Read(struct LexFind *find, void **a, void **out, unsigned short *b, unsigned short *c)
{
    int ret = 0;
    int len = StarRec_PAL_strlen(find->pos) + 1;
    int size = find->prefixLen + len;

    if (out != 0 && (find->leftBits & find->extraLeft) != 0) {
        if (size > find->f168) {
            void *p = internStarRec_PAL_realloc(find->f156, size);

            if (p == 0) {
                ret = 0x5110;
            } else {
                find->f156 = p;
                find->f168 = size;
            }
        }
        if (ret == 0) {
            char *to = find->f156;
            int i;

            if (find->layers[find->span.layer].file->tab.f0[2] <= 3) {
                for (i = 0; i < find->prefixLen; i++)
                    *to++ = find->prefix[i];
            }
            Lex_InitCrypto();
            CRYPTO_EnCodeString(find->pos, to);
        }
    }
    unsigned short bits = find->leftBits & find->f250;

    if (bits != 0) {
        find->pos += len;
        LexFind_ReadBits(find, (const unsigned char **)&find->pos, find->span.layer, 1);
        len = StarRec_PAL_strlen(find->pos) + 1;
        size = len;
    }
    if (ret == 0) {
        if (size > find->f164) {
            void *p = internStarRec_PAL_realloc(find->f152, size);

            if (p == 0) {
                ret = 0x5110;
            } else {
                find->f152 = p;
                find->f164 = size;
            }
        }
        if (ret == 0) {
            if (out != 0)
                *out = find->f156;
            char *to = find->f152;
            int i;

            if (find->layers[find->span.layer].file->tab.f0[2] <= 3) {
                for (i = 0; i < find->prefixLen; i++)
                    *to++ = find->prefix[i];
            }
            Lex_InitCrypto();
            CRYPTO_EnCodeString(find->pos, to);
            *a = find->f152;
            *b = find->leftBits & find->defaultLeft;
            *c = find->rightBits;
        }
    }
    find->pos += len;
    if (find->pos == find->span.end && find->left-- > 1)
        LexFind_LoadNext(find);
    return ret;
}
