/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void LexFind_SkipToMatch(struct LexFind *find)
{
    while (find->pos != find->span.end) {
        LexFind_ReadBits(find, (const unsigned char **)&find->pos, find->span.layer, 1);
        if ((find->leftMask & find->leftBits) != 0 && (find->rightMask & find->rightBits) != 0)
            break;
        find->pos += StarRec_PAL_strlen(find->pos) + 1;
        if (find->pos == find->span.end && find->left-- > 1)
            LexFind_LoadNext(find);
    }
}
