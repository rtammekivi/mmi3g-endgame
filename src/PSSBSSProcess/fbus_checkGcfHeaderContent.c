/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char key_handle[] __asm__("s_0837ba40");
extern const char msg_invalid_type[] __asm__("s_0837ba0c");
extern const char msg_get_handle_failed[] __asm__("s_0837ba48");
extern const char msg_handle_out_of_range[] __asm__("s_0837ba8c");

int fbus_checkGcfHeaderContent(int *req, struct bssfbus *self, int **handle)
{
    int ret = 0;

    if (*req != 1) {
        fbus_SendError(self, msg_invalid_type);
        ret = 1;
    } else if (GCFStruct_GetInteger(req, key_handle, handle) != 0) {
        fbus_SendError(self, msg_get_handle_failed);
        ret = 1;
    } else if (**handle <= 0 || **handle > self->count) {
        fbus_SendError(self, msg_handle_out_of_range);
        ret = 1;
    }
    return ret;
}
