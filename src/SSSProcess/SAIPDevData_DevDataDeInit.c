/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

extern const char msg_type[] __asm__("s_08176260");
extern const char msg_fn[] __asm__("s_081762a0");
extern const char msg_stop_call[] __asm__("s_081762bc");
extern const char msg_stop[] __asm__("s_081762d8");
extern const char msg_close[] __asm__("s_08176318");
extern const char msg_release[] __asm__("s_0817635c");
extern const char msg_remove[] __asm__("s_081763a0");
extern const char msg_invalid[] __asm__("s_081763e8");

struct AmxExChan {
    void *f0;
    void *f4;
    void *f8;
    int (*setActive)(struct AmxExChan *c, int on);
};

int StarRec_PAL_AudioIn_Stop(void *h);
int StarRec_PAL_AudioIn_Close(void **h);
int SAIPDevData_TracePALError(struct SAIPDevData *e, int err, const char *fn, const char *call, const char *name) __asm__("FUN_080f7be0");
int SAIPDevData_ReleaseAMXPckts(struct SAIPDevData *e) __asm__("FUN_080f84cc");
int AmxSvcComp_RemoveExOutputChannel(void *amx, void *chan) __asm__("FUN_0806fba8");
int SAIPDevCBData_DeInit(struct SAIPDevCBData **pd) __asm__("FUN_080f8df4");

int SAIPDevData_DevDataDeInit(struct SAIPDevData **pe, void *amx, const char *name) __asm__("FUN_080f857c");

int SAIPDevData_DevDataDeInit(struct SAIPDevData **pe, void *amx, const char *name)
{
    int ret;
    int type;
    struct SAIPDevCBData *cb;
    int r;

    cb = 0;
    ret = 1;
    type = 1;

    if (pe == 0)
        ret = 5;
    else if (*pe != 0) {
        cb = (*pe)->cb;
        if (cb != 0) {
            if (SAIPDevCBData_GetDevType(cb, &type) != 1) {
                ret = 3;
                SAIPDevCBData_Trace(cb, msg_type);
            }
            if (type == 1) {
                if ((*pe)->chan != 0) {
                    r = StarRec_PAL_AudioIn_Stop((*pe)->chan);
                    if (r != 0) {
                        if (SAIPDevData_TracePALError(*pe, r, msg_fn, msg_stop_call, name) != 1)
                            SAIPDevCBData_Trace(cb, msg_stop);
                        ret = 7;
                    }
                    r = StarRec_PAL_AudioIn_Close(&(*pe)->chan);
                    if (r != 0) {
                        if (SAIPDevData_TracePALError(*pe, r, msg_fn, msg_stop_call, name) != 1)
                            SAIPDevCBData_Trace(cb, msg_close);
                        ret = 7;
                    }
                }
            } else if (type == 0) {
                if ((*pe)->chan != 0) {
                    ((struct AmxExChan *)(*pe)->chan)->setActive((*pe)->chan, 1);
                    ret = SAIPDevData_ReleaseAMXPckts(*pe);
                    if (ret != 1) {
                        ret = 7;
                        SAIPDevCBData_Trace(cb, msg_release);
                    }
                    if (AmxSvcComp_RemoveExOutputChannel(amx, (*pe)->chan) != 0) {
                        SAIPDevCBData_Trace(cb, msg_remove);
                        ret = 7;
                    }
                }
            } else {
                ret = 3;
                SAIPDevCBData_Trace(cb, msg_invalid);
            }
            r = SAIPDevCBData_DeInit(&cb);
            if (r != 1)
                ret = r;
        }
        internStarRec_PAL_free(*pe);
        *pe = 0;
    }
    return ret;
}
