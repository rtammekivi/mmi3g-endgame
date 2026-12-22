/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

int SSVERulePatternList_RequireVEPrompt(struct VERulePatternList *handle, const char *name, int *require)
{
    struct VERulePatternList *list;
    int ret = 0;

    if (handle == 0) {
        ret = 1;
    } else if ((list = handle)->requireMutex == 0) {
        ret = 1;
    } else if (name == 0) {
        ret = 1;
    } else if (require == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(list->requireMutex) != 0) {
        ret = 1;
    } else {
        if (list->requiredPrompt != 0) {
            if (StarRec_PAL_strcmp(list->requiredPrompt, name) == 0 && *require == 0) {
                list->requiredPrompt = 0;
                *require = 0;
            } else {
                ret = 1;
            }
        } else if (*require == 1) {
            list->requiredPrompt = name;
            *require = 0;
        } else {
            ret = 1;
        }
        if (StarRec_PAL_MutexSignal(list->requireMutex) != 0)
            ret = 1;
    }
    return ret;
}
