/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

struct AmxNameList {
    struct AmxNameList *next;
    int f4[4];
    char *name;
};

struct AmxTraceCfg {
    int f0[5];
    struct AmxNameList *names;
};

int sAmx_ResetTrace(struct AmxMatrix *m) __asm__("FUN_080f33a8");
int AudioMatrix_FindInput(struct AmxMatrix *m, const char *name, struct AmxInChan **out) __asm__("FUN_080f2b3c");
int AudioMatrix_FindOutput(struct AmxMatrix *m, const char *name, struct AmxOutChan **out) __asm__("FUN_080f2bb0");
int AudioMatrix_FindExOutput(struct AmxMatrix *m, const char *name, struct AmxExOutChan **out) __asm__("FUN_080f2c24");

int AudioMatrix_SetTrace(struct AmxMatrix *m, struct AmxTraceCfg *cfg, unsigned int period, unsigned int trace) __asm__("FUN_080f77ac");

int AudioMatrix_SetTrace(struct AmxMatrix *m, struct AmxTraceCfg *cfg, unsigned int period, unsigned int trace)
{
    int ret = 0;
    void *ch = 0;
    struct AmxNameList *l;
    char *name;

    if (m == 0)
        ret = 1;
    else if (cfg == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        ret = 2;
    else {
        if (sAmx_ResetTrace(m) != 0)
            ret = 2;
        else {
            l = cfg->names;
            name = l->name;
            if (*name != 0) {
                m->traceperiod = period;
                while (l != 0 && ret == 0) {
                    name = l->name;
                    ret = AudioMatrix_FindInput(m, name, (struct AmxInChan **)&ch);
                    switch (ret) {
                    case 0:
                        ((struct AmxInChan *)ch)->trace = trace;
                        break;
                    case 3:
                        ret = AudioMatrix_FindOutput(m, name, (struct AmxOutChan **)&ch);
                        switch (ret) {
                        case 0:
                            ((struct AmxOutChan *)ch)->trace = trace;
                            break;
                        case 3:
                            ret = AudioMatrix_FindExOutput(m, name, (struct AmxExOutChan **)&ch);
                            if (ret == 0)
                                ((struct AmxExOutChan *)ch)->trace = trace;
                            break;
                        }
                        break;
                    }
                    if (ret == 0)
                        l = l->next;
                }
                if (ret != 0)
                    sAmx_ResetTrace(m);
            }
        }
        if (StarRec_PAL_MutexSignal(m->mutex) != 0)
            ret = 2;
    }
    return ret;
}
