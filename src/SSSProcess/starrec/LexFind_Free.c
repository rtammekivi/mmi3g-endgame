/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexFind_Free(struct LexFind *find)
{
    int err;

    if (find == 0)
        return 20737;
    err = LexFind_Close(find);
    LEX_FREE(find->f148);
    LEX_FREE(find->f152);
    LEX_FREE(find->f156);
    find->f160 = 0;
    find->f164 = 0;
    LEX_FREE(find->layers);
    LEX_FREE(find->f136);
    LEX_FREE(find->f224);
    LEX_FREE(find->f228);
    LEX_FREE(find->f232);
    return err;
}
