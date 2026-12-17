/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_08174044");
extern const char msg_matrix[] __asm__("s_0817408c");
extern const char msg_buffer[] __asm__("s_081740e8");
extern const char msg_muxtype[] __asm__("s_08174134");
extern const char msg_nohdr[] __asm__("s_08174180");

int sAmxOutputChannel_CbStatHdrGetMuxType(struct AmxOutChan *c, char *body, int *mux) __asm__("FUN_080f50cc");

int sAmxOutputChannel_CbStatHdrGetMuxType(struct AmxOutChan *c, char *body, int *mux)
{
    int ret = 0;
    struct AmxMsg *m;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 6794, 1, 1);
        ret = 1;
    } else if (c->matrix == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 6800, 1, 1);
        ret = 1;
    } else if (body == 0) {
        CDC_ThrowMsg(0, msg_buffer, str_amx_file, 6806, 1, 1);
        ret = 1;
    } else if (mux == 0) {
        CDC_ThrowMsg(0, msg_muxtype, str_amx_file, 6812, 1, 1);
        ret = 1;
    } else {
        m = (struct AmxMsg *)(body - sizeof(struct AmxMsg));
        if (m->stathdr == 0) {
            CDC_ThrowMsg(0, msg_nohdr, str_amx_file, 6828, 1, 1);
            ret = 3;
        } else
            *mux = m->stathdr->mux;
    }
    return ret;
}
