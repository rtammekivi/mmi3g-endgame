/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "msg.h"

int SPMMsg_AppendString(struct SPMMsgString *list, const char *str) __asm__("FUN_080817e0");

int SPMMsg_AppendString(struct SPMMsgString *list, const char *str)
{
    struct SPMMsgString *node;
    struct SPMMsgString *last;
    char *copy;
    int ret = 1;

    if (list == 0 || str == 0) {
        ret = 0;
    } else if ((copy = internStarRec_PAL_calloc(StarRec_PAL_strlen(str) + 1, 1)) == 0) {
        ret = 0;
    } else if (StarRec_PAL_memcpy(copy, str, StarRec_PAL_strlen(str)) == 0) {
        ret = 0;
    } else if (list->str == 0) {
        list->str = copy;
    } else if ((node = SPMMsg_NewString()) == 0) {
        ret = 0;
    } else {
        node->str = copy;
        last = list;
        while (last->next != 0)
            last = last->next;
        last->next = node;
    }
    return ret;
}
