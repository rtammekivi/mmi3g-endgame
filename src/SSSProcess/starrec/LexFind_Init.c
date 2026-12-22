/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void LexFind_Init(struct LexFind *find)
{
    int i;

    if (find != 0) {
        find->f148 = 0;
        find->f160 = 0;
        find->f152 = 0;
        find->f164 = 0;
        find->f156 = 0;
        find->f168 = 0;
        find->f136 = 0;
        find->f4 = 0;
        find->f224 = 0;
        find->f236 = 0;
        find->f228 = 0;
        find->f240 = 0;
        find->f232 = 0;
        find->f244 = 0;
        find->layers = 0;
        find->f360 = 0;
        for (i = 0; i < 32; i++)
            find->slots[i] = 0;
    }
}
