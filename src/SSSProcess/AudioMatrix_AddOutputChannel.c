/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AudioMatrix_FindOutput(struct AmxMatrix *m, const char *name, struct AmxOutChan **out) __asm__("FUN_080f2bb0");
int AudioMatrix_FindExOutput(struct AmxMatrix *m, const char *name, struct AmxExOutChan **out) __asm__("FUN_080f2c24");
int sAmxOutputChannel_CbSetModeSwitchCb() __asm__("FUN_080f5808");
int sAmxOutputChannel_CbSetModeNotification() __asm__("FUN_080f5718");
int sAmxOutputChannel_CbGetNodeState() __asm__("FUN_080f5934");
int AmxOutChan_Release() __asm__("FUN_080f5b0c");
int AmxOutChan_TryReceive() __asm__("FUN_080f5b6c");
int AmxOutChan_Receive() __asm__("FUN_080f5c08");
int sAmxOutputChannel_MsgAlloc() __asm__("FUN_080f5a64");
int AmxOutChan_Send() __asm__("FUN_080f5c70");
int AmxOutChan_Notify() __asm__("FUN_080f5cb0");
int sAmxOutputChannel_CbDynHdrGetValue() __asm__("FUN_080f4f04");
int sAmxOutputChannel_CbStatHdrGetMuxType() __asm__("FUN_080f50cc");
int sAmxOutputChannel_CbStatHdrGetSampleRate() __asm__("FUN_080f518c");
int sAmxOutputChannel_CbStatHdrGetNumChannels() __asm__("FUN_080f5268");
int sAmxOutputChannel_CbStatHdrGetFrameSize() __asm__("FUN_080f5344");
int MsgQueue_Init(struct MsgQueue **q, int size);
int MsgQueue_DeInit(struct MsgQueue **q);
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
void internStarRec_PAL_free(void *p);

int AudioMatrix_AddOutputChannel(struct AmxMatrix *m, const char *name, int size, void **pc) __asm__("FUN_080f66d8");

int AudioMatrix_AddOutputChannel(struct AmxMatrix *m, const char *name, int size, void **pc)
{
    int ret = 0;
    struct AmxOutChan *found = 0;
    struct AmxExOutChan *exfound = 0;
    struct AmxOutChan *c;

    if (m == 0)
        ret = 1;
    else if (name == 0)
        ret = 1;
    else if (*name == 0)
        ret = 1;
    else if (size == 0)
        ret = 1;
    else if (pc == 0)
        ret = 1;
    else if (*pc != 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        ret = 2;
    else {
        ret = AudioMatrix_FindOutput(m, name, &found);
        if (ret == 3) {
            ret = AudioMatrix_FindExOutput(m, name, &exfound);
            if (ret == 3)
                ret = 0;
        }
        if (ret == 0) {
            c = internStarRec_PAL_calloc(1, sizeof(struct AmxOutChan));
            if (c == 0)
                ret = 6;
            else {
                c->matrix = m;
                c->vtbl[0] = (void *)sAmxOutputChannel_CbSetModeSwitchCb;
                c->vtbl[1] = (void *)sAmxOutputChannel_CbSetModeNotification;
                c->vtbl[2] = (void *)sAmxOutputChannel_CbGetNodeState;
                c->vtbl[5] = (void *)AmxOutChan_Receive;
                c->vtbl[3] = (void *)AmxOutChan_Release;
                c->vtbl[6] = (void *)sAmxOutputChannel_MsgAlloc;
                c->vtbl[7] = (void *)AmxOutChan_Send;
                c->vtbl[4] = (void *)AmxOutChan_TryReceive;
                c->vtbl[8] = (void *)AmxOutChan_Notify;
                c->vtbl[9] = (void *)sAmxOutputChannel_CbDynHdrGetValue;
                c->vtbl[10] = (void *)sAmxOutputChannel_CbStatHdrGetMuxType;
                c->vtbl[11] = (void *)sAmxOutputChannel_CbStatHdrGetSampleRate;
                c->vtbl[12] = (void *)sAmxOutputChannel_CbStatHdrGetNumChannels;
                c->vtbl[13] = (void *)sAmxOutputChannel_CbStatHdrGetFrameSize;
                c->cbpending = ret;
                if (MsgQueue_Init(&c->queue, size) != 0)
                    ret = 2;
                else {
                    c->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
                    if (c->name == 0)
                        ret = 6;
                    else {
                        StarRec_PAL_strcpy(c->name, name);
                        *pc = c;
                        c->next = m->outputs;
                        m->outputs = c;
                        c = 0;
                    }
                }
                if (ret != 0 && c != 0) {
                    if (c->queue != 0)
                        MsgQueue_DeInit(&c->queue);
                    if (c->name != 0)
                        internStarRec_PAL_free(c->name);
                    internStarRec_PAL_free(c);
                }
            }
        }
        if (StarRec_PAL_MutexSignal(m->mutex) != 0)
            ret = 2;
    }
    return ret;
}
