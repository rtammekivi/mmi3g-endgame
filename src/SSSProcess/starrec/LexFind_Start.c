/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexFind_Start(struct LexFind *find, unsigned short left, unsigned short right)
{
    if (find == 0)
        return 20737;
    find->left = find->count;
    find->pos = find->first;
    find->leftMask = left;
    find->rightMask = right;
    find->span.end = find->span.firstEnd;
    find->span.layer = find->span.firstLayer;
    LexFind_SkipToMatch(find);
    return 0;
}
