/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPMFreeGCF(struct GCFStruct **gcf) __asm__("FUN_0807d1dc");
int SPMInitResponse(struct GCFStruct **resp, struct GCFStruct *msg) __asm__("FUN_0807d208");

int SPMInitResponse(struct GCFStruct **resp, struct GCFStruct *msg)
{
    void *from = 0;
    void *to = 0;
    int ret = 1;

    if (resp == 0 || msg == 0 || GCFStruct_Init(resp) != 0) {
        ret = 0;
    } else {
        if (GCFStruct_AddGCFAddr(&from, *(void **)msg->from) != 0 || GCFStruct_AddGCFAddr(&to,
                                                                                          *(void **)msg->to) != 0) {
            ret = 0;
        } else {
            (*resp)->id = msg->id;
            (*resp)->type = 2;
            (*resp)->to = from;
            (*resp)->from = to;
        }
        if (ret != 1 && *resp != 0)
            SPMFreeGCF(resp);
    }
    return ret;
}
