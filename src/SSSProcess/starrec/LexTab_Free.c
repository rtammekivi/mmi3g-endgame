/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void LexTab_Free(struct LexTab *tab)
{
    LEX_FREE(tab->f56);
    LEX_FREE(tab->f68);
    LEX_FREE(tab->f36);
    LEX_FREE(tab->f40);
}
