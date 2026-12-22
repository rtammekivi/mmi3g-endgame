/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815af50[], s_0815af58[];

int SAIPConfData_GetThreadPrio(struct SAIPConfData *conf, int *prio)
{
    int ret = 1;
    int val = 0;

    if (conf == 0)
        ret = 5;
    else if (prio == 0)
        ret = 4;
    else if (ConfigMgr_GetValueIntegerElemDef(conf->configMgr, s_0815af50, s_0815af58, 0, -3, 3, 0, &val) != 0)
        ret = 6;
    else {
        switch (val) {
        case -3:
            *prio = 0;
            break;
        case -2:
            *prio = 1;
            break;
        case -1:
            *prio = 2;
            break;
        case 0:
            *prio = 3;
            break;
        case 1:
            *prio = 4;
            break;
        case 2:
            *prio = 5;
            break;
        case 3:
            *prio = 6;
            break;
        default:
            ret = 6;
            break;
        }
    }
    return ret;
}
