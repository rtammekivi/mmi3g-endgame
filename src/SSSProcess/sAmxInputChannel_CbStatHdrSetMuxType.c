/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_081736b4");
extern const char msg_matrix[] __asm__("s_081736fc");
extern const char msg_value[] __asm__("s_08173754");
extern const char msg_wait[] __asm__("s_081737a0");
extern const char msg_get[] __asm__("s_081737e8");
extern const char msg_signal[] __asm__("s_08173830");

int sAmxInputChannel_StatHdrGet(struct AmxInChan *c, struct AmxStatHdr **h) __asm__("FUN_080f499c");

int sAmxInputChannel_CbStatHdrSetMuxType(struct AmxInChan *c, int v) __asm__("FUN_080f4aa8");

int sAmxInputChannel_CbStatHdrSetMuxType(struct AmxInChan *c, int v)
{
    int ret = 0;
    struct AmxStatHdr *h = 0;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 6173, 1, 1);
        ret = 1;
    } else if (c->matrix == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 6179, 1, 1);
        ret = 1;
    } else if (v != 1 && v != 2) {
        CDC_ThrowMsg(0, msg_value, str_amx_file, 6185, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 6194, 1, 1);
        ret = 2;
    } else {
        ret = sAmxInputChannel_StatHdrGet(c, &h);
        if (ret != 0)
            CDC_ThrowMsg(0, msg_get, str_amx_file, 6207, 1, 1);
        else
            h->mux = v;
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 6223, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
