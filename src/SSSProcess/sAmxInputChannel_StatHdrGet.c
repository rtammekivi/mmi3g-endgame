/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_channel[] __asm__("s_081735b0");
extern const char msg_hdr[] __asm__("s_081735f4");
extern const char msg_value[] __asm__("s_08173638");
extern const char msg_memory[] __asm__("s_08173680");

int sAmxInputChannel_StatHdrGet(struct AmxInChan *c, struct AmxStatHdr **pp) __asm__("FUN_080f499c");

int sAmxInputChannel_StatHdrGet(struct AmxInChan *c, struct AmxStatHdr **pp)
{
    int ret = 0;
    struct AmxStatHdr *cur;
    struct AmxStatHdr *h;

    if (c == 0) {
        CDC_ThrowMsg(0, msg_channel, str_amx_file, 5934, 1, 1);
        ret = 1;
    } else if (pp == 0) {
        CDC_ThrowMsg(0, msg_hdr, str_amx_file, 5940, 1, 1);
        ret = 1;
    } else if (*pp != 0) {
        CDC_ThrowMsg(0, msg_value, str_amx_file, 5946, 1, 1);
        ret = 1;
    } else {
        cur = c->stathdr;
        if (cur == 0 || cur->refs != 0) {
            h = internStarRec_PAL_calloc(1, sizeof(struct AmxStatHdr));
            if (h == 0) {
                CDC_ThrowMsg(0, msg_memory, str_amx_file, 5975, 1, 1);
                ret = 6;
            } else {
                if (cur != 0) {
                    h->mux = cur->mux;
                    h->rate = cur->rate;
                    h->channels = cur->channels;
                    h->framesize = cur->framesize;
                } else
                    h->mux = 0;
                h->next = c->matrix->stathdrs;
                c->matrix->stathdrs = h;
                c->stathdr = h;
            }
        }
        if (ret == 0)
            *pp = c->stathdr;
    }
    return ret;
}
