/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "msg.h"

int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
int SPMMsg_Free(struct SPMMsg **msg) __asm__("FUN_080811d4");

int SPMMsg_Free(struct SPMMsg **msg)
{
    struct SPMMsgParam *p;
    struct SPMMsgParam *next;
    int i = 0;
    int ret = 1;

    if (msg == 0 || *msg == 0) {
        ret = 0;
    } else {
        p = (*msg)->first;
        while (i < (*msg)->count) {
            if (p->name != 0) {
                internStarRec_PAL_free(p->name);
                p->name = 0;
            }
            if (p->str != 0) {
                internStarRec_PAL_free(p->str);
                p->str = 0;
            }
            if (p->strings != 0) {
                ret = SPMMsg_FreeStrings(&p->strings);
                if (ret == 1)
                    p->strings = 0;
            }
            if (p->gcf != 0) {
                if (GCFStruct_FreeGCFStruct(p->gcf) != 0)
                    ret = 0;
                p->gcf = 0;
            }
            if (ret != 1)
                break;
            next = (*msg)->first->next;
            internStarRec_PAL_free(p);
            p = next;
            (*msg)->first = next;
            i++;
        }
        if (ret == 1) {
            internStarRec_PAL_free(*msg);
            *msg = 0;
        }
    }
    return ret;
}
