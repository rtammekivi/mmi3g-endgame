/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_matrix[] __asm__("s_08171f18");
extern const char msg_data[] __asm__("s_08171f78");
extern const char msg_fn[] __asm__("s_08171fb8");
extern const char msg_nofn[] __asm__("s_08171ff8");
extern const char msg_option[] __asm__("s_08172038");

int sAmx_SetModeSwitchCb(struct AmxMatrix *m, struct AmxModeSwitchCb *cb, AmxModeSwitchFn fn, void *arg, int option) __asm__("FUN_080f2914");

int sAmx_SetModeSwitchCb(struct AmxMatrix *m, struct AmxModeSwitchCb *cb, AmxModeSwitchFn fn, void *arg, int option)
{
    int ret = 0;

    if (m == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 1023, 1, 1);
        ret = 1;
    } else if (cb == 0) {
        CDC_ThrowMsg(0, msg_data, str_amx_file, 1029, 1, 1);
        ret = 1;
    } else {
        switch (option) {
        case 0:
            if (fn == 0) {
                CDC_ThrowMsg(0, msg_fn, str_amx_file, 1044, 1, 1);
                ret = 1;
            } else {
                cb->fn = fn;
                cb->arg = arg;
            }
            break;
        case 1:
            if (cb->fn == 0) {
                CDC_ThrowMsg(0, msg_nofn, str_amx_file, 1059, 1, 1);
                ret = 1;
            } else {
                cb->fn = 0;
                cb->arg = 0;
            }
            break;
        default:
            CDC_ThrowMsg(0, msg_option, str_amx_file, 1071, 1, 1);
            ret = 1;
            break;
        }
    }
    return ret;
}
