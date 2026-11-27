/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char key_handle[] __asm__("s_08383924");
extern const char msg_get_handle_failed[] __asm__("s_0838392c");
extern const char msg_handle_out_of_range[] __asm__("s_0838396c");

int sap_getGcfParamHandle(struct sap_module *m, int *req, int *out)
{
    int ret = 0;
    int *handle = 0;

    if (GCFStruct_GetInteger(req, key_handle, &handle) != 0) {
        sap_trace(3, m, msg_get_handle_failed);
        ret = 1;
    } else if (*handle <= 0 || *handle > m->count) {
        sap_trace(3, m, msg_handle_out_of_range);
        ret = 1;
    } else if (out != 0) {
        *out = *handle;
    }
    return ret;
}
