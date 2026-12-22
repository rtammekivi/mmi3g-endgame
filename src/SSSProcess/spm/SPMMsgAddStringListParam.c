/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "msg.h"

int SPMMsgAddStringListParam(struct SPMMsg *msg, const char *name,
                             struct SPMMsgString *strings) __asm__("FUN_0808140c");

int SPMMsgAddStringListParam(struct SPMMsg *msg, const char *name, struct SPMMsgString *strings)
{
    struct SPMMsgParam *param;
    struct SPMMsgParam *first;
    int ret = 1;

    if (msg == 0 || name == 0 || strings == 0) {
        ret = 0;
    } else if ((param = SPMMsg_NewParam()) == 0) {
        ret = 0;
    } else if ((param->name = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1)) == 0) {
        ret = 0;
    } else if (StarRec_PAL_strcpy(param->name, name) == 0) {
        ret = 0;
    } else {
        param->strings = strings;
        param->current = strings;
        first = msg->first;
        if (first == 0) {
            msg->count++;
            msg->first = param;
        } else {
            while (msg->first->next != 0)
                msg->first = msg->first->next;
            msg->first->next = param;
            msg->count++;
            msg->first = first;
        }
    }
    return ret;
}
