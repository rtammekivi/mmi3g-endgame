/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081650c4[];

int STTS_AppendSlash(struct DynString *path)
{
    int ret = 0;
    int len = StarRec_PAL_strlen(path->text);

    if (len > 0 && StarRec_PAL_strcmp(path->text + len - 1, s_081650c4) != 0 && dynstring_append(path, s_081650c4) != 0)
        ret = 1;
    return ret;
}

