/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "msg.h"

int SPMMsgGetStringParam(const char *name, struct SPMMsg *msg, char **str) __asm__("FUN_08081384");

int SPMMsgGetStringParam(const char *name, struct SPMMsg *msg, char **str)
{
    struct SPMMsgParam *param;
    int found = 0;
    int ret = 1;

    if (msg == 0 || msg->first == 0 || str == 0 || name == 0) {
        ret = 0;
    } else {
        param = msg->first;
        while (param != 0 && found == 0 && ret == 1) {
            if (StarRec_PAL_strcmp(name, param->name) == 0) {
                if (param->str != 0) {
                    *str = param->str;
                    found = 1;
                } else {
                    *str = 0;
                    ret = 0;
                }
            } else {
                param = param->next;
            }
        }
    }
    return ret;
}
