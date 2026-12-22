/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Player_Find(void *list, const char *file, const char *voice, struct PlayItem **found)
{
    int ret = 0;
    int size = 0;
    struct PlayItem *item = 0;
    int err;

    if (list == 0 || file == 0) {
        ret = 1;
    } else if (voice == 0 || found == 0) {
        ret = 1;
    } else {
        *found = 0;
        if (StarRec_LL_size(list, &size) != 0) {
            ret = 1;
        } else if (size != 0) {
            if (StarRec_LL_getFirst(list, &item) != 0)
                ret = 1;
            while (*found == 0 && (item != 0) & !ret) {
                if (StarRec_PAL_strcmp(file, item->file) == 0 && StarRec_PAL_strcmp(voice, item->voice) == 0)
                    *found = item;
                if (*found == 0) {
                    err = StarRec_LL_getNext(list, &item);
                    if (err != 0) {
                        if (err == 3)
                            item = 0;
                        else
                            ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}

