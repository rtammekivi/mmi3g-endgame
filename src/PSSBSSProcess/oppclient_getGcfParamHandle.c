/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

extern const char key_handle[] __asm__("s_0837a2fc");

int oppclient_getGcfParamHandle(struct oppclient_module *m, int *req, int *out)
{
    int ret = 0;
    int *handle = 0;

    if (GCFStruct_GetInteger(req, key_handle, &handle) != 0 || *handle <= 0 || *handle > m->count)
        ret = 1;
    else
        *out = *handle;
    return ret;
}
