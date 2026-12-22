/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPMGetPath(void *cdispatcher, const char *key, const char *name, char **path) __asm__("FUN_08078a0c");
int SPMCheckSCL(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078bb4");

extern char s_08148e14[], s_08148e50[], s_08148e64[];

int SPMCheckSCL(void *cdispatcher, const char *name, char **path)
{
    int ret = 1;
    void *file = 0;
    char *end;

    if (path == 0) {
        ret = 0;
    } else if (cdispatcher == 0 || name == 0) {
        *path = 0;
        ret = 0;
    } else if (SPMGetPath(cdispatcher, s_08148e50, name, path) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_08148e64);
        *path = 0;
        ret = 0;
    } else {
        end = StarRec_PAL_strchr(*path, '<');
        if (end != 0)
            *end = 0;
        file = StarRec_PAL_fopen(*path, s_08148e14);
        if (file != 0) {
            if (StarRec_PAL_fclose(file) == -1)
                ret = 0;
        } else {
            StarRec_PAL_remove(*path);
            ret = 0;
        }
    }
    return ret;
}
