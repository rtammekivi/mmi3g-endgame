/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "msg.h"

int SPMMsgGetStringListParam(const char *name, struct SPMMsg *msg,
                             struct SPMMsgString **strings) __asm__("FUN_080814b8");

int SPMMsgGetStringListParam(const char *name, struct SPMMsg *msg, struct SPMMsgString **strings)
{
    struct SPMMsgParam *param;
    int found = 0;
    int ret = 1;

    if (strings == 0) {
        ret = 0;
    } else if (msg == 0 || msg->first == 0 || name == 0) {
        *strings = 0;
        ret = 0;
    } else {
        param = msg->first;
        while (param != 0 && found == 0 && ret == 1) {
            if (StarRec_PAL_strcmp(name, param->name) == 0) {
                if (param->strings != 0) {
                    *strings = param->current;
                    found = 1;
                } else {
                    *strings = 0;
                    ret = 0;
                }
            } else {
                param = param->next;
            }
        }
    }
    return ret;
}
