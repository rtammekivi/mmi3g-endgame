/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_08175364");
extern const char msg_wait[] __asm__("s_081753ac");
extern const char msg_type[] __asm__("s_081753f8");
extern const char msg_set[] __asm__("s_08175444");
extern const char msg_signal[] __asm__("s_0817548c");

int sAmx_SetModeSwitchCb(struct AmxMatrix *m, struct AmxModeSwitchCb *cb, AmxModeSwitchFn fn, void *arg, int option) __asm__("FUN_080f2914");

int sAmxExOutputChannel_CbSetModeSwitchCb(struct AmxExOutChan *c, AmxModeSwitchFn fn, void *arg, int type, int option) __asm__("FUN_080f6098");

int sAmxExOutputChannel_CbSetModeSwitchCb(struct AmxExOutChan *c, AmxModeSwitchFn fn, void *arg, int type, int option)
{
    int ret = 0;
    struct AmxModeSwitchCb *cb = 0;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 9784, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 9793, 1, 1);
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
            CDC_ThrowMsg(0, msg_type, str_amx_file, 9810, 1, 1);
            ret = 1;
            break;
        }
        if (ret == 0) {
            ret = sAmx_SetModeSwitchCb(c->matrix, cb, fn, arg, option);
            if (ret != 0)
                CDC_ThrowMsg(0, msg_set, str_amx_file, 9825, 1, 1);
        }
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 9834, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
