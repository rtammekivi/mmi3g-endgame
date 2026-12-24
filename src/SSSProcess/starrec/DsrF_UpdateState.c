/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrEvent {
    unsigned short type;
    short f2[13];
};

struct DsrConfig {
    int f0[266];
    int vad;
    int f1068[209];
    void (*call)(int handle, int unused, struct DsrEvent *event, void *arg);
    int input;
    void *arg;
    unsigned int last;
};

extern char s_08160218[];

int Srec_Lock(void *srec, int id) __asm__("FUN_080c11ac");
void Srec_Unlock(void *srec, int token) __asm__("FUN_080c1248");
int Srec_Process(void *srec, int input) __asm__("FUN_080b7a50");
const char *Srec_GetErrorText(void *srec) __asm__("FUN_080bffb8");
int DsrF_GetEvent(int handle, struct DsrEvent **event) __asm__("FUN_080adb3c");
int DsrF_UpdateState(int handle) __asm__("FUN_080ae7e4");

int DsrF_UpdateState(int handle)
{
    struct DsrEvent extra;
    struct DsrEvent *event;
    int token;
    int both;
    struct Dsr **dsr;
    struct DsrConfig *config;
    unsigned int type;
    int ret;

    for (;;) {
        dsr = &DSR_handles[handle];
        config = (*dsr)->config;
        token = Srec_Lock((*dsr)->srec, 14);
        ret = Srec_Process((*dsr)->srec, config->input);
        if (ret != 0) {
            StarRec_PAL_strcpy((*dsr)->message, s_08160218);
            StarRec_PAL_strcat((*dsr)->message, Srec_GetErrorText((*dsr)->srec));
        } else if (config->call != 0) {
            ret = DsrF_GetEvent(handle, &event);
            if (ret == 0) {
                type = event->type;
                if (config->last != type && type != 0) {
                    both = 0;
                    switch (event->type) {
                    case 2:
                    case 9:
                        both = DSR_handles[handle]->config->vad != 0;
                    case 7:
                    case 11:
                        if (config->last != 1) {
                            extra.type = 1;
                            config->call(handle, 0, &extra, config->arg);
                            if (both && config->last != 11) {
                                extra.type = 11;
                                config->call(handle, 0, &extra, config->arg);
                            }
                        }
                    default:
                        config->call(handle, 0, event, config->arg);
                        config->last = type;
                    }
                }
            }
        }
        break;
    }
    Srec_Unlock(DSR_handles[handle]->srec, token);
    return ret;
}
