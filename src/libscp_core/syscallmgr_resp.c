#include "scp.h"

typedef struct SysCallRespData {
    int a0;
    int a4;
    int a8;
    int a12;
    int a16;
    int a20;
} SysCallRespData;

int SysCallMgr_InitSysCallRespData(SysCallRespData *data, int a, int b, int c, int d, int e, int f)
{
    int ret = 0;

    if (data == NULL) {
        ret = 1;
    } else {
        data->a0 = a;
        data->a16 = e;
        data->a4 = b;
        data->a12 = d;
        data->a8 = c;
        data->a20 = f;
    }
    return ret;
}
