/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int MsgQueue_DeInit(void **queue);
int SaopEndCb_Destroy(struct SaopCb **c) __asm__("FUN_080f7b54");
int SaopDataCb_Destroy(struct SaopCb **c) __asm__("FUN_080f7a64");

int SaopDevice_Free(struct SaopDevice **dev)
{
    int ret = 0;
    int result = 0;
    unsigned int i;
    struct SaopChunkMsg *msgs;
    struct SaopChunkMsg *msg;

    if (dev == 0 || *dev == 0)
        ret = 3;
    else {
        if ((*dev)->q.thread != 0) {
            if ((*dev)->q.queue != 0) {
                msgs = (*dev)->q.msgs;
                msg = (struct SaopChunkMsg *)((*dev)->q.index * sizeof(struct SaopChunkMsg) + (int)msgs);
                msg->type = 3;
                msg->chunk = 0;
                if (MsgQueue_SendMsg((*dev)->q.queue, msg, 256) != 0)
                    ret = 7;
            }
            if (StarRec_PAL_ThreadWait((*dev)->q.thread, &result) != 0)
                ret = 7;
            if (StarRec_PAL_ThreadDeInit(&(*dev)->q.thread) != 0)
                ret = 7;
        }
        if ((*dev)->mutex != 0) {
            if (StarRec_PAL_MutexWait((*dev)->mutex) != 0)
                ret = 7;
        }
        if ((*dev)->q.queue != 0) {
            if (MsgQueue_DeInit(&(*dev)->q.queue) != 0)
                ret = 7;
        }
        if ((*dev)->q.msgs != 0) {
            internStarRec_PAL_free((*dev)->q.msgs);
            (*dev)->q.msgs = 0;
        }
        if ((*dev)->audioOut != 0) {
            if (StarRec_PAL_AudioOut_Close(&(*dev)->audioOut) != 0)
                ret = 7;
        }
        if ((*dev)->q.chunks != 0) {
            for (i = 0; i < (*dev)->q.count; i++) {
                if ((*dev)->q.chunks[i] != 0) {
                    if (SaopChunk_Destroy(&(*dev)->q.chunks[i]) != 0)
                        ret = 7;
                }
            }
            internStarRec_PAL_free((*dev)->q.chunks);
            (*dev)->q.chunks = 0;
        }
        if ((*dev)->dataCbs != 0) {
            for (i = 0; i < (*dev)->channels; i++) {
                if ((*dev)->dataCbs[i] != 0) {
                    if (SaopDataCb_Destroy(&(*dev)->dataCbs[i]) != 0)
                        ret = 7;
                }
            }
            internStarRec_PAL_free((*dev)->dataCbs);
            (*dev)->dataCbs = 0;
        }
        if ((*dev)->endCb != 0) {
            if (SaopEndCb_Destroy(&(*dev)->endCb) != 0)
                ret = 7;
        }
        if ((*dev)->name != 0) {
            if (dynstring_deInit(&(*dev)->name) != 0)
                ret = 7;
        }
        if ((*dev)->ids != 0) {
            internStarRec_PAL_free((*dev)->ids);
            (*dev)->ids = 0;
        }
        if ((*dev)->format != 0) {
            if (SaopFormat_Destroy(&(*dev)->format) != 0)
                ret = 7;
        }
        if ((*dev)->sema != 0)
            StarRec_PAL_SemaDeInit(&(*dev)->sema);
        if ((*dev)->mutex != 0) {
            if (StarRec_PAL_MutexDeInit(&(*dev)->mutex) != 0)
                ret = 7;
        }
        internStarRec_PAL_free(*dev);
        *dev = 0;
    }
    return ret;
}
