/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "response.h"

extern char s_08148db8[];

int SPMGetResultListPath(void *cdispatcher, const char *key, const char *name, const char *file,
                         char **path) __asm__("FUN_08078c64");

int SPMGetResultListPath(void *cdispatcher, const char *key, const char *name, const char *file, char **path)
{
    struct GCFFV *item;
    int ret = 1;
    struct GCFFV *config = 0;
    int found = 0;
    char *str = 0;

    if (cdispatcher == 0) {
        ret = 0;
    } else if (key == 0) {
        ret = 0;
    } else if (name == 0) {
        ret = 0;
    } else if (file == 0) {
        ret = 0;
    } else if (path == 0) {
        ret = 0;
    } else {
        *path = str;
        if (CDispatcher_GetSvcConfig(cdispatcher, s_08148db8, key, &config) != 0) {
            ret = 0;
        } else if (config == 0 || config->type != 5) {
            ret = 0;
        } else {
            config = config->value.list;
            while (config != 0 && found == 0 && ret == 1) {
                if (config->type != 5) {
                    ret = 0;
                } else {
                    if (config->value.list != 0 && config->value.list->type == 2 &&
                        StarRec_PAL_strcmp(config->value.list->value.str, name) == 0) {
                        item = config->value.list->next;
                        if (item->type == 2) {
                            config = item;
                            found = 1;
                        }
                    }
                    if (found != 1)
                        config = config->next;
                }
            }
            if (ret == 1) {
                if (config == 0 || config->value.str == 0) {
                    ret = 0;
                } else {
                    str = Files_MakeFileName(config->value.str, file);
                    *path = str;
                    if (str == 0)
                        ret = 0;
                }
            }
        }
    }
    return ret;
}
