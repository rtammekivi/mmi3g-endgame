/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "msg.h"

int SPMMsgAddStringParam(struct SPMMsg *msg, const char *name, const char *str) __asm__("FUN_080812a0");

int SPMMsgAddStringParam(struct SPMMsg *msg, const char *name, const char *str)
{
    int ret;
    struct SPMMsgParam *first;
    struct SPMMsgParam *param;

    if (msg == 0 || name == 0 || str == 0) {
        ret = 0;
    } else if ((param = SPMMsg_NewParam()) == 0) {
        ret = 0;
    } else if ((param->name = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1)) == 0) {
        ret = 0;
    } else if (StarRec_PAL_strcpy(param->name, name) == 0) {
        ret = 0;
    } else if ((param->str = internStarRec_PAL_calloc(StarRec_PAL_strlen(str) + 1, 1)) == 0) {
        ret = 0;
    } else if (StarRec_PAL_memcpy(param->str, str, StarRec_PAL_strlen(str)) == 0) {
        ret = 0;
    } else {
        if ((first = msg->first) == 0) {
            msg->first = param;
            msg->count++;
        } else {
            while (msg->first->next != 0)
                msg->first = msg->first->next;
            msg->first->next = param;
            msg->count++;
            msg->first = first;
        }
        ret = 1;
    }
    return ret;
}
