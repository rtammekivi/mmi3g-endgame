/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_081751b8");
extern const char msg_matrix[] __asm__("s_08175204");
extern const char msg_wait[] __asm__("s_08175264");
extern const char msg_notify[] __asm__("s_081752b4");
extern const char msg_signal[] __asm__("s_08175314");

int sAmxExOutputChannel_SetModeNotification(struct AmxMatrix *m, struct AmxExOutChan *c, void *mode, int option) __asm__("FUN_080f5d3c");

int sAmxExOutputChannel_CbSetModeNotification(struct AmxExOutChan *c, void *mode, int option) __asm__("FUN_080f5fa8");

int sAmxExOutputChannel_CbSetModeNotification(struct AmxExOutChan *c, void *mode, int option)
{
    int ret;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 9673, 1, 1);
        ret = 1;
    } else if (c->matrix == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 9679, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 9688, 1, 1);
        ret = 2;
    } else {
        ret = sAmxExOutputChannel_SetModeNotification(c->matrix, c, mode, option);
        if (ret != 0)
            CDC_ThrowMsg(0, msg_notify, str_amx_file, 9704, 1, 1);
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 9712, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
