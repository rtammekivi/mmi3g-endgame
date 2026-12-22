/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "msg.h"

int SPMMsgGetGCFParam(const char *name, struct SPMMsg *msg, struct GCFStruct **gcf) __asm__("FUN_08081698");

int SPMMsgGetGCFParam(const char *name, struct SPMMsg *msg, struct GCFStruct **gcf)
{
    struct SPMMsgParam *param;
    int found = 0;
    int ret = 1;

    if (gcf == 0) {
        ret = 0;
    } else if (msg == 0 || msg->first == 0 || name == 0) {
        *gcf = 0;
        ret = 0;
    } else {
        param = msg->first;
        while (param != 0 && found == 0 && ret == 1) {
            if (StarRec_PAL_strcmp(name, param->name) == 0) {
                if ((*gcf = param->gcf) != 0)
                    found = 1;
                else
                    ret = 0;
            } else {
                param = param->next;
            }
        }
        if (found == 0) {
            *gcf = 0;
            ret = 0;
        }
    }
    return ret;
}
