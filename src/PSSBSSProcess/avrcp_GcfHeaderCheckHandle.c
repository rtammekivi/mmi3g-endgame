/* asmtree-cflags: -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "pss.h"

extern const char key_handle[] __asm__("s_08380398");
extern const char msg_invalid_type[] __asm__("s_08380360");
extern const char msg_get_handle_failed[] __asm__("s_083803a0");
extern const char msg_handle_out_of_range[] __asm__("s_083803e4");

int avrcp_GcfHeaderCheckHandle(int *req, struct avrcp *self, int **handle)
{
    int ret = 0;

    if (*req != 1) {
        CDispatcher_SendError2Router(self->owner, msg_invalid_type);
        ret = 1;
    } else if (GCFStruct_GetInteger(req, key_handle, handle) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_get_handle_failed);
        ret = 1;
    } else if (**handle <= 0 || **handle > self->stream_count) {
        CDispatcher_SendError2Router(self->owner, msg_handle_out_of_range);
        ret = 1;
    }
    return ret;
}
