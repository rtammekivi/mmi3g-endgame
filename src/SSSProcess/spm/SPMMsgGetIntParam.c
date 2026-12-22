/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "msg.h"

int SPMMsgGetIntParam(const char *name, struct SPMMsg *msg, int *value) __asm__("FUN_08081724");

int SPMMsgGetIntParam(const char *name, struct SPMMsg *msg, int *value)
{
    struct SPMMsgParam *param;
    int ret = 1;
    int found = 0;

    if (value == 0) {
        ret = 0;
    } else if (msg == 0 || msg->first == 0 || name == 0) {
        *value = -1;
        ret = 0;
    } else {
        param = msg->first;
        while (param != 0 && found == 0) {
            if (StarRec_PAL_strcmp(name, param->name) == 0) {
                *value = param->value;
                found = 1;
            } else {
                param = param->next;
            }
        }
        if (found == 0) {
            *value = -1;
            ret = 0;
        }
    }
    return ret;
}
