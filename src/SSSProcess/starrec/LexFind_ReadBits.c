/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void LexFind_ReadBits(struct LexFind *find, const unsigned char **pos, int layer, int extra)
{
    struct LexTab *tab = &find->layers[layer].file->tab;

    if (tab->f48 != 0) {
        Lex_ReadBits(pos, &find->leftBits, find->layers[layer].left);
    } else {
        find->leftBits = find->defaultLeft | (extra ? find->extraLeft : 0);
    }
    if (tab->f60 != 0) {
        if (**pos == 0x80) {
            find->rightBits = find->defaultRight;
            (*pos)++;
        } else {
            Lex_ReadBits(pos, &find->rightBits, find->layers[layer].right);
        }
    } else {
        find->rightBits = find->defaultRight;
    }
}
