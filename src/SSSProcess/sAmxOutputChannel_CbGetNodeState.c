/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_08174c94");
extern const char msg_state[] __asm__("s_08174cd8");
extern const char msg_state0[] __asm__("s_08174d20");
extern const char msg_wait[] __asm__("s_08174d6c");
extern const char msg_find[] __asm__("s_08174db0");
extern const char msg_signal[] __asm__("s_08174e00");

int sAmx_FindLinkedInput(struct AmxMatrix *m, void *out, struct AmxInChan **in) __asm__("FUN_080f5420");

int sAmxOutputChannel_CbGetNodeState(struct AmxOutChan *c, unsigned int *state) __asm__("FUN_080f5934");

int sAmxOutputChannel_CbGetNodeState(struct AmxOutChan *c, unsigned int *state)
{
    int ret = 0;
    struct AmxInChan *in = 0;
    struct AmxOutChan *d = c;

    if (c == 0)
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 8202, 1, 1);
    if (state == 0) {
        CDC_ThrowMsg(0, msg_state, str_amx_file, 8208, 1, 1);
        ret = 1;
    } else if (*state > 1) {
        CDC_ThrowMsg(0, msg_state0, str_amx_file, 8214, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(d->matrix->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 8223, 1, 1);
        ret = 2;
    } else {
        ret = sAmx_FindLinkedInput(d->matrix, d, &in);
        switch (ret) {
        case 0:
            *state = 1;
            break;
        case 3:
            *state = 0;
            ret = 0;
            break;
        default:
            CDC_ThrowMsg(0, msg_find, str_amx_file, 8250, 1, 1);
            break;
        }
        if (StarRec_PAL_MutexSignal(d->matrix->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 8259, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
