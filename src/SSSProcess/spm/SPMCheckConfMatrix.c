/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPMGetPath(void *cdispatcher, const char *key, const char *name, char **path) __asm__("FUN_08078a0c");
int SPMCheckConfMatrix(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078a8c");

extern char s_08148dcc[], s_08148de4[], s_08148e14[];

int SPMCheckConfMatrix(void *cdispatcher, const char *name, char **path)
{
    void *file = 0;

    if (path == 0)
        return 0;
    if (cdispatcher == 0 || name == 0) {
        *path = 0;
        return 0;
    }
    if (SPMGetPath(cdispatcher, s_08148dcc, name, path) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_08148de4);
        *path = 0;
        return 0;
    }
    file = StarRec_PAL_fopen(*path, s_08148e14);
    if (file == 0)
        return 0;
    if (StarRec_PAL_fclose(file) == -1)
        return 0;
    return 1;
}
