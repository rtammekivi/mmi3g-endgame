/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AudioMatrix_FindInput(struct AmxMatrix *m, const char *name, struct AmxInChan **out) __asm__("FUN_080f2b3c");
int sAmxInputChannel_CbSetModeSwitchCb() __asm__("FUN_080f39ac");
int sAmxInputChannel_CbSetModeNotification() __asm__("FUN_080f41e8");
int AmxInChan_Alloc() __asm__("FUN_080f4360");
int AmxInChan_Release() __asm__("FUN_080f43dc");
int AmxInChan_Send() __asm__("FUN_080f4444");
int AmxInChan_Put() __asm__("FUN_080f44ec");
int AmxInChan_SetMode() __asm__("FUN_080f4524");
int AmxInChan_GetMode() __asm__("FUN_080f457c");
int AmxInChan_SetCallback() __asm__("FUN_080f45d4");
int sAmxInputChannel_CbDynHdrSetValue() __asm__("FUN_080f4650");
int sAmxInputChannel_CbStatHdrSetMuxType() __asm__("FUN_080f4aa8");
int sAmxInputChannel_CbStatHdrSetSampleRate() __asm__("FUN_080f4bc0");
int sAmxInputChannel_CbStatHdrSetNumChannels() __asm__("FUN_080f4cd8");
int sAmxInputChannel_CbStatHdrSetFrameSize() __asm__("FUN_080f4df0");
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
void internStarRec_PAL_free(void *p);

int AudioMatrix_AddInputChannel(struct AmxMatrix *m, const char *name, void **pc) __asm__("FUN_080f63f8");

int AudioMatrix_AddInputChannel(struct AmxMatrix *m, const char *name, void **pc)
{
    int ret = 0;
    struct AmxInChan *found = 0;
    struct AmxInChan *c;

    if (m == 0)
        ret = 1;
    else if (name == 0)
        ret = 1;
    else if (*name == 0)
        ret = 1;
    else if (pc == 0)
        ret = 1;
    else if (*pc != 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        ret = 2;
    else {
        {
            ret = AudioMatrix_FindInput(m, name, &found);
            if (ret == 3)
                ret = 0;
            if (ret == 0) {
                c = internStarRec_PAL_calloc(1, sizeof(struct AmxInChan));
                if (c == 0)
                    ret = 6;
                else {
                    c->matrix = m;
                    c->vtbl[0] = (void *)sAmxInputChannel_CbSetModeSwitchCb;
                    c->vtbl[1] = (void *)sAmxInputChannel_CbSetModeNotification;
                    c->vtbl[2] = (void *)AmxInChan_Alloc;
                    c->vtbl[3] = (void *)AmxInChan_Release;
                    c->vtbl[4] = (void *)AmxInChan_Send;
                    c->vtbl[5] = (void *)AmxInChan_Put;
                    c->vtbl[6] = (void *)AmxInChan_SetMode;
                    c->vtbl[7] = (void *)AmxInChan_GetMode;
                    c->vtbl[8] = (void *)AmxInChan_SetCallback;
                    c->vtbl[9] = (void *)sAmxInputChannel_CbDynHdrSetValue;
                    c->vtbl[10] = (void *)sAmxInputChannel_CbStatHdrSetMuxType;
                    c->vtbl[11] = (void *)sAmxInputChannel_CbStatHdrSetSampleRate;
                    c->vtbl[12] = (void *)sAmxInputChannel_CbStatHdrSetNumChannels;
                    c->vtbl[13] = (void *)sAmxInputChannel_CbStatHdrSetFrameSize;
                    c->mode = ret;
                    c->cbpending = ret;
                    c->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
                    if (c->name == 0)
                        ret = 6;
                    else {
                        StarRec_PAL_strcpy(c->name, name);
                        *pc = c;
                        c->next = m->inputs;
                        m->inputs = c;
                        c = 0;
                    }
                    if (ret != 0 && c != 0) {
                        if (c->name != 0)
                            internStarRec_PAL_free(c->name);
                        internStarRec_PAL_free(c);
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(m->mutex) != 0)
                ret = 2;
        }
    }
    return ret;
}
