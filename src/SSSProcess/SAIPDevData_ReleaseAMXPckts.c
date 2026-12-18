/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

unsigned int PaCo_ReleaseSamples(void *paco, int n, void **msg);
void SAIPDevData_ReleaseAmxMsg(void *msg, void *chan) __asm__("FUN_080f7ca4");

int SAIPDevData_ReleaseAMXPckts(struct SAIPDevData *e) __asm__("FUN_080f84cc");

int SAIPDevData_ReleaseAMXPckts(struct SAIPDevData *e)
{
    int ret = 1;
    int type;
    void *paco;
    void *msg;
    unsigned int r;

    msg = 0;
    type = 1;
    paco = 0;
    if (e == 0)
        ret = 4;
    else if (SAIPDevCBData_GetDevType(e->cb, &type) != 1)
        ret = 3;
    else if (type != 0)
        ret = 3;
    else if (SAIPDevCBData_GetPaCo(e->cb, &paco) != 1)
        ret = 3;
    else if (paco == 0)
        ret = 3;
    else {
        do {
            r = PaCo_ReleaseSamples(paco, 0, &msg);
            if (r == 0 || r == 1) {
                if (msg != 0)
                    SAIPDevData_ReleaseAmxMsg(msg, e->chan);
                msg = 0;
            } else if (r != 6)
                ret = 3;
        } while (ret == 1 && r == 1);
    }
    return ret;
}
