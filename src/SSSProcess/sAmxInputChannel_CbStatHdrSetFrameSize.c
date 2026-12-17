/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_08173c34");
extern const char msg_matrix[] __asm__("s_08173c7c");
extern const char msg_value[] __asm__("s_08173cd8");
extern const char msg_wait[] __asm__("s_08173d24");
extern const char msg_get[] __asm__("s_08173d70");
extern const char msg_signal[] __asm__("s_08173db8");

int sAmxInputChannel_StatHdrGet(struct AmxInChan *c, struct AmxStatHdr **h) __asm__("FUN_080f499c");

int sAmxInputChannel_CbStatHdrSetFrameSize(struct AmxInChan *c, unsigned int v) __asm__("FUN_080f4df0");

int sAmxInputChannel_CbStatHdrSetFrameSize(struct AmxInChan *c, unsigned int v)
{
    int ret = 0;
    struct AmxStatHdr *h = 0;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 6497, 1, 1);
        ret = 1;
    } else if (c->matrix == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 6503, 1, 1);
        ret = 1;
    } else if (v == 0) {
        CDC_ThrowMsg(0, msg_value, str_amx_file, 6509, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 6518, 1, 1);
        ret = 2;
    } else {
        ret = sAmxInputChannel_StatHdrGet(c, &h);
        if (ret != 0)
            CDC_ThrowMsg(0, msg_get, str_amx_file, 6531, 1, 1);
        else
            h->framesize = v;
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 6547, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
