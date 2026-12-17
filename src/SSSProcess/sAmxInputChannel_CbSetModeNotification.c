/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_08173150");
extern const char msg_matrix[] __asm__("s_08173198");
extern const char msg_wait[] __asm__("s_081731f4");
extern const char msg_notify[] __asm__("s_08173240");
extern const char msg_signal[] __asm__("s_0817329c");

int sAmxInputChannel_SetModeNotification(struct AmxMatrix *m, struct AmxInChan *c, void *mode, int option) __asm__("FUN_080f3f7c");

int sAmxInputChannel_CbSetModeNotification(struct AmxInChan *c, void *mode, int option) __asm__("FUN_080f41e8");

int sAmxInputChannel_CbSetModeNotification(struct AmxInChan *c, void *mode, int option)
{
    int ret;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 4558, 1, 1);
        ret = 1;
    } else if (c->matrix == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 4564, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 4573, 1, 1);
        ret = 2;
    } else {
        ret = sAmxInputChannel_SetModeNotification(c->matrix, c, mode, option);
        if (ret != 0)
            CDC_ThrowMsg(0, msg_notify, str_amx_file, 4589, 1, 1);
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 4597, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
