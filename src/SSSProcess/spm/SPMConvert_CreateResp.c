/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPMConvert_FreeResp(struct GCFStruct **resp) __asm__("FUN_08077f7c");
int SPMConvert_CreateResp(struct GCFStruct **resp, struct GCFStruct *msg) __asm__("FUN_08077fa8");

int SPMConvert_CreateResp(struct GCFStruct **resp, struct GCFStruct *msg)
{
    void *to = 0;
    void *from = 0;
    int ret = 1;

    if (resp == 0 || msg == 0) {
        ret = 0;
    } else {
        if (GCFStruct_Init(resp) != 0 || GCFStruct_AddGCFAddr(&to, *(void **)msg->from) != 0 ||
            GCFStruct_AddGCFAddr(&from, *(void **)msg->to) != 0) {
            ret = 0;
        } else {
            (*resp)->id = msg->id;
            (*resp)->type = 2;
            (*resp)->to = to;
            (*resp)->from = from;
        }
        if (ret != 1 && resp != 0)
            SPMConvert_FreeResp(resp);
    }
    return ret;
}
