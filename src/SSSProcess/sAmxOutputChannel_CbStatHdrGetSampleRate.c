/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_081741c8");
extern const char msg_matrix[] __asm__("s_08174214");
extern const char msg_buffer[] __asm__("s_08174270");
extern const char msg_out[] __asm__("s_081742bc");
extern const char msg_value[] __asm__("s_0817430c");
extern const char msg_nohdr[] __asm__("s_0817435c");

int sAmxOutputChannel_CbStatHdrGetSampleRate(struct AmxOutChan *c, char *body, unsigned short *out) __asm__("FUN_080f518c");

int sAmxOutputChannel_CbStatHdrGetSampleRate(struct AmxOutChan *c, char *body, unsigned short *out)
{
    int ret = 0;
    struct AmxMsg *m;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 6899, 1, 1);
        ret = 1;
    } else if (c->matrix == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 6905, 1, 1);
        ret = 1;
    } else if (body == 0) {
        CDC_ThrowMsg(0, msg_buffer, str_amx_file, 6911, 1, 1);
        ret = 1;
    } else if (out == 0) {
        CDC_ThrowMsg(0, msg_out, str_amx_file, 6917, 1, 1);
        ret = 1;
    } else if (*out != 0) {
        CDC_ThrowMsg(0, msg_value, str_amx_file, 6923, 1, 1);
        ret = 1;
    } else {
        m = (struct AmxMsg *)(body - sizeof(struct AmxMsg));
        if (m->stathdr == 0) {
            CDC_ThrowMsg(0, msg_nohdr, str_amx_file, 6939, 1, 1);
            ret = 3;
        } else
            *out = m->stathdr->rate;
    }
    return ret;
}
