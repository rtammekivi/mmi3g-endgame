/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

static inline int Int_Pow2(int n)
{
    int x = 1;

    while (n-- != 0)
        x *= 2;
    return x;
}

void LexFile_BuildMasks(unsigned short *masks, int useNames, int bits, char **names, char *base, int step,
                        const char *text, int count) __asm__("FUN_08105f20");
void LexFile_BuildMasks(unsigned short *masks, int useNames, int bits, char **names, char *base, int step,
                        const char *text, int count)
{
    int k;
    int j;
    int i;
    unsigned short *row;

    for (i = 0; i < (count + 6) / 7; i++) {
        row = masks + i * 128;
        row[0] = 0;
        for (j = 1; j < 128; j *= 2)
            row[j] = 0;
    }
    for (i = 0; i < count; i++) {
        int named = i > 1 || useNames != 0;
        int block = i / 7;
        int bit = Int_Pow2(i % 7);
        int pos = block * 128 + bit;

        for (j = 0; j < bits; j++) {
            const char *name;

            if (useNames != 0)
                name = names[j];
            else if (j <= bits - 3)
                name = base + j * step;
            else
                name = 0;
            if ((!named && i == j + 2 - bits) ||
                (named && name != 0 && Lex_SameLanguage((const unsigned char *)name, (const unsigned char *)text)))
                masks[pos] |= 1 << j;
        }
        if (named)
            text += StarRec_PAL_strlen(text) + 1;
    }
    for (i = 0; i < (count + 6) / 7; i++) {
        row = masks + i * 128;
        k = 2;
        for (j = 3; j < 128; j++) {
            if (j == k * 2)
                k = j;
            else
                row[j] = row[k] | row[j - k];
        }
    }
}
