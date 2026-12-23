/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

char *Files_MakeFileName(const char *dir, const char *name);
int SttsConfig_FindBinFile(struct SttsConfig *config, int *found) __asm__("FUN_080df7a4");

extern char s_081650f8[];

int SttsConfig_FindBinFile(struct SttsConfig *config, int *found)
{
    int ret = 0;
    int elem = 0;
    int done = 0;
    struct DynString *dir = 0;
    char *path = 0;
    struct DynString *name = 0;
    void *file;

    if (config == 0 || found == 0 || dynstring_init(&dir) != 0 || dynstring_init(&name) != 0 ||
        SttsConfig_GetBinFile(config, name, 0) != 0) {
        ret = 1;
    } else {
        *found = 0;
        do {
            if (SttsConfig_GetSvoxDir(config, dir, elem) != 0) {
                ret = 1;
            } else if (*dir->text != 0) {
                elem++;
                path = Files_MakeFileName(dir->text, name->text);
                if (path == 0) {
                    ret = 1;
                } else {
                    file = StarRec_PAL_fopen(path, s_081650f8);
                    if (file != 0) {
                        *found = 1;
                        done = 1;
                        if (StarRec_PAL_fclose(file) != 0)
                            ret = 1;
                    }
                }
            } else {
                done = 1;
            }
        } while ((!done & (*found == 0)) && ret == 0);
    }
    if (dir != 0 && dynstring_deInit(&dir) != 0)
        ret = 1;
    if (name != 0 && dynstring_deInit(&name) != 0)
        ret = 1;
    if (path != 0)
        internStarRec_PAL_free(path);
    return ret;
}
