/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_08174b28");
extern const char msg_wait[] __asm__("s_08174b70");
extern const char msg_type[] __asm__("s_08174bb8");
extern const char msg_set[] __asm__("s_08174c00");
extern const char msg_signal[] __asm__("s_08174c48");

int sAmx_SetModeSwitchCb(struct AmxMatrix *m, struct AmxModeSwitchCb *cb, AmxModeSwitchFn fn, void *arg, int option) __asm__("FUN_080f2914");

int sAmxOutputChannel_CbSetModeSwitchCb(struct AmxOutChan *c, AmxModeSwitchFn fn, void *arg, int type, int option) __asm__("FUN_080f5808");

int sAmxOutputChannel_CbSetModeSwitchCb(struct AmxOutChan *c, AmxModeSwitchFn fn, void *arg, int type, int option)
{
    int ret = 0;
    struct AmxModeSwitchCb *cb = 0;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 8096, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 8105, 1, 1);
        ret = 2;
    } else {
        switch (type) {
        case 0:
            cb = &c->cb[0];
            break;
        case 1:
            cb = &c->cb[1];
            break;
        default:
            CDC_ThrowMsg(0, msg_type, str_amx_file, 8122, 1, 1);
            ret = 1;
            break;
        }
        if (ret == 0) {
            ret = sAmx_SetModeSwitchCb(c->matrix, cb, fn, arg, option);
            if (ret != 0)
                CDC_ThrowMsg(0, msg_set, str_amx_file, 8137, 1, 1);
        }
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 8146, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
