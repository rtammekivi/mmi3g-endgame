/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

int StarRec_PAL_remove(const char *path);

int SSVERulePatternList_RemoveVEPrompt(struct VERulePatternList *handle, const char *name)
{
    struct VERulePatternList *list;
    int ret = 0;
    int unused = 1;

    if (handle == 0) {
        ret = 1;
    } else if ((list = handle)->requireMutex == 0) {
        ret = 1;
    } else if (name == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(list->requireMutex) != 0) {
        ret = 1;
    } else {
        if (list->requiredPrompt != 0) {
            if (StarRec_PAL_strncmp(list->requiredPrompt, name, StarRec_PAL_strlen(list->requiredPrompt)) == 0) {
                unused = 0;
                ret = 1;
            }
        }
        if (unused == 1) {
            if (StarRec_PAL_remove(name) != 0)
                ret = 1;
        }
        if (StarRec_PAL_MutexSignal(list->requireMutex) != 0)
            ret = 1;
    }
    return ret;
}
