/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

extern const char key_handle[] __asm__("s_0837918c");
extern const char msg_invalid_type[] __asm__("s_083793a4");
extern const char msg_get_handle_failed[] __asm__("s_083793d8");
extern const char msg_handle_out_of_range[] __asm__("s_0837941c");

int opp_checkGcfHeaderContent(int *req, struct bssopp *self, int **handle)
{
    int ret = 0;

    if (*req != 1) {
        CDispatcher_SendError2Router(self->owner, msg_invalid_type);
        ret = 1;
    } else if (GCFStruct_GetInteger(req, key_handle, handle) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_get_handle_failed);
        ret = 1;
    } else if (**handle <= 0 || **handle > self->count) {
        CDispatcher_SendError2Router(self->owner, msg_handle_out_of_range);
        ret = 1;
    }
    return ret;
}
