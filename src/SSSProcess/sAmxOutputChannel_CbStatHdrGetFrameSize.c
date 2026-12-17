/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_081743a4");
extern const char msg_matrix[] __asm__("s_081743f0");
extern const char msg_buffer[] __asm__("s_08174450");
extern const char msg_out[] __asm__("s_08174590");
extern const char msg_value[] __asm__("s_081745e0");
extern const char msg_nohdr[] __asm__("s_08174544");

int sAmxOutputChannel_CbStatHdrGetFrameSize(struct AmxOutChan *c, char *body, unsigned int *out) __asm__("FUN_080f5344");

int sAmxOutputChannel_CbStatHdrGetFrameSize(struct AmxOutChan *c, char *body, unsigned int *out)
{
    int ret = 0;
    struct AmxMsg *m;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 7120, 1, 1);
        ret = 1;
    } else if (c->matrix == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 7126, 1, 1);
        ret = 1;
    } else if (body == 0) {
        CDC_ThrowMsg(0, msg_buffer, str_amx_file, 7132, 1, 1);
        ret = 1;
    } else if (out == 0) {
        CDC_ThrowMsg(0, msg_out, str_amx_file, 7138, 1, 1);
        ret = 1;
    } else if (*out != 0) {
        CDC_ThrowMsg(0, msg_value, str_amx_file, 7144, 1, 1);
        ret = 1;
    } else {
        m = (struct AmxMsg *)(body - sizeof(struct AmxMsg));
        if (m->stathdr == 0) {
            CDC_ThrowMsg(0, msg_nohdr, str_amx_file, 7160, 1, 1);
            ret = 3;
        } else
            *out = m->stathdr->framesize;
    }
    return ret;
}
