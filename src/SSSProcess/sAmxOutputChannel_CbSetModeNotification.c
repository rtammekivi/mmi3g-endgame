/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_08174988");
extern const char msg_matrix[] __asm__("s_081749d4");
extern const char msg_wait[] __asm__("s_08174a30");
extern const char msg_notify[] __asm__("s_08174a7c");
extern const char msg_signal[] __asm__("s_08174ad8");

int sAmxOutputChannel_SetModeNotification(struct AmxMatrix *m, struct AmxOutChan *c, void *mode, int option) __asm__("FUN_080f54ac");

int sAmxOutputChannel_CbSetModeNotification(struct AmxOutChan *c, void *mode, int option) __asm__("FUN_080f5718");

int sAmxOutputChannel_CbSetModeNotification(struct AmxOutChan *c, void *mode, int option)
{
    int ret;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 7985, 1, 1);
        ret = 1;
    } else if (c->matrix == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 7991, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 8000, 1, 1);
        ret = 2;
    } else {
        ret = sAmxOutputChannel_SetModeNotification(c->matrix, c, mode, option);
        if (ret != 0)
            CDC_ThrowMsg(0, msg_notify, str_amx_file, 8016, 1, 1);
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 8024, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
