/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "response.h"

extern char s_08148db8[];

int SPMGetPath(void *cdispatcher, const char *key, const char *name, char **path) __asm__("FUN_08078a0c");

int SPMGetPath(void *cdispatcher, const char *key, const char *name, char **path)
{
    struct GCFFV *config = 0;
    char *file = 0;
    int ret;

    if (cdispatcher == 0)
        return 0;
    if (key == 0)
        return 0;
    if (name == 0)
        return 0;
    if (path == 0)
        return 0;
    *path = 0;
    if (CDispatcher_GetSvcConfig(cdispatcher, s_08148db8, key, &config) != 0 || config == 0 || config->type != 2) {
        ret = 0;
    } else {
        file = Files_MakeFileName(config->value.str, name);
        ret = 1;
        if (file == 0)
            ret = 0;
    }
    *path = file;
    return ret;
}
