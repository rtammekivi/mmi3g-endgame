/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_0817387c");
extern const char msg_matrix[] __asm__("s_081738c8");
extern const char msg_value[] __asm__("s_08173924");
extern const char msg_wait[] __asm__("s_08173970");
extern const char msg_get[] __asm__("s_081739bc");
extern const char msg_signal[] __asm__("s_08173a04");

int sAmxInputChannel_StatHdrGet(struct AmxInChan *c, struct AmxStatHdr **h) __asm__("FUN_080f499c");

int sAmxInputChannel_CbStatHdrSetSampleRate(struct AmxInChan *c, unsigned short v) __asm__("FUN_080f4bc0");

int sAmxInputChannel_CbStatHdrSetSampleRate(struct AmxInChan *c, unsigned short v)
{
    int ret = 0;
    struct AmxStatHdr *h = 0;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 6281, 1, 1);
        ret = 1;
    } else if (c->matrix == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 6287, 1, 1);
        ret = 1;
    } else if (v == 0) {
        CDC_ThrowMsg(0, msg_value, str_amx_file, 6293, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 6302, 1, 1);
        ret = 2;
    } else {
        ret = sAmxInputChannel_StatHdrGet(c, &h);
        if (ret != 0)
            CDC_ThrowMsg(0, msg_get, str_amx_file, 6315, 1, 1);
        else
            h->rate = v;
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 6331, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
