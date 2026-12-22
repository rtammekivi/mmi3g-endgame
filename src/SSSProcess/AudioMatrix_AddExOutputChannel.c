/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AudioMatrix_FindOutput(struct AmxMatrix *m, const char *name, struct AmxOutChan **out) __asm__("FUN_080f2bb0");
int AudioMatrix_FindExOutput(struct AmxMatrix *m, const char *name, struct AmxExOutChan **out) __asm__("FUN_080f2c24");
int sAmxExOutputChannel_CbSetModeSwitchCb() __asm__("FUN_080f6098");
int sAmxExOutputChannel_CbSetModeNotification() __asm__("FUN_080f5fa8");
int AmxExOutChan_Release() __asm__("FUN_080f61c4");
int AmxExOutChan_SetMode() __asm__("FUN_080f6228");
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
void internStarRec_PAL_free(void *p);

int AudioMatrix_AddExOutputChannel(struct AmxMatrix *m, const char *name, AmxExOutFn fn, void *arg, void **pc) __asm__("FUN_080f69f0");

int AudioMatrix_AddExOutputChannel(struct AmxMatrix *m, const char *name, AmxExOutFn fn, void *arg, void **pc)
{
    int ret = 0;
    struct AmxOutChan *found = 0;
    struct AmxExOutChan *exfound = 0;
    struct AmxExOutChan *c;

    if (m == 0)
        ret = 1;
    else if (name == 0)
        ret = 1;
    else if (*name == 0)
        ret = 1;
    else if (fn == 0)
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
            c = internStarRec_PAL_calloc(1, sizeof(struct AmxExOutChan));
            if (c == 0)
                ret = 6;
            else {
                c->matrix = m;
                c->f0[0] = (int)sAmxExOutputChannel_CbSetModeSwitchCb;
                c->f0[1] = (int)sAmxExOutputChannel_CbSetModeNotification;
                c->f0[2] = (int)AmxExOutChan_Release;
                c->f0[3] = (int)AmxExOutChan_SetMode;
                c->mode = ret;
                c->cbpending = ret;
                c->fn = fn;
                c->arg = arg;
                c->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
                if (c->name == 0)
                    ret = 6;
                else {
                    StarRec_PAL_strcpy(c->name, name);
                    *pc = c;
                    c->next = m->exoutputs;
                    m->exoutputs = c;
                    c = 0;
                }
                if (ret != 0) {
                    if (c != 0) {
                        if (c->name != 0)
                            internStarRec_PAL_free(c->name);
                        internStarRec_PAL_free(c);
                    }
                }
            }
        }
        if (StarRec_PAL_MutexSignal(m->mutex) != 0)
            ret = 2;
    }
    return ret;
}
