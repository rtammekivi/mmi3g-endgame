/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

struct LexHash {
    int f0[8];
    int size;
    unsigned char *offsets;
    unsigned char *items;
};

static inline int Text_Compare(const unsigned char *a, const unsigned char *b)
{
    while (*a == *b && *a != 0) {
        a++;
        b++;
    }
    return *a - *b;
}

void LexFind_LoadNext(struct LexFind *find)
{
    struct LexHash *hash;
    unsigned char *item;
    unsigned char *pos;
    int offset;
    int size;
    int more;
    int diff;

    for (;;) {
        do {
            find->span.layer++;
            hash = (struct LexHash *)&find->layers[find->span.layer].file->tab;
            offset = LexTab_ReadOffset(hash->offsets, find->hash % hash->size);
        } while (offset == -1);
        item = hash->items + offset;
        do {
            size = (item[0] << 8) + item[1];
            diff = Text_Compare(item + 2, find->f148);
            more = size > 32767;
            size &= 32767;
            if (diff == 0) {
                pos = item + find->f216 + 2;
                LexFind_ReadBits(find, (const unsigned char **)&pos, find->span.layer, 0);
                if (find->len == 0 || (short)find->leftBits != 0) {
                    find->span.end = item + size;
                    find->pos = pos;
                    return;
                }
                break;
            }
            if (diff > 0)
                break;
            item += size;
        } while (!more);
    }
}
