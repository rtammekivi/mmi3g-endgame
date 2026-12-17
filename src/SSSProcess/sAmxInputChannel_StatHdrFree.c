/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_matrix[] __asm__("s_081725bc");
extern const char msg_hdr[] __asm__("s_08172600");
extern const char msg_value[] __asm__("s_08172648");

void internStarRec_PAL_free(void *p);

int sAmxInputChannel_StatHdrFree(struct AmxMatrix *m, struct AmxStatHdr **pp) __asm__("FUN_080f3134");

int sAmxInputChannel_StatHdrFree(struct AmxMatrix *m, struct AmxStatHdr **pp)
{
    int ret = 3;
    struct AmxStatHdr *p;
    struct AmxStatHdr *prev;

    if (m == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 6070, 1, 1);
        ret = 1;
    } else if (pp == 0) {
        CDC_ThrowMsg(0, msg_hdr, str_amx_file, 6076, 1, 1);
        ret = 1;
    } else if (*pp == 0) {
        CDC_ThrowMsg(0, msg_value, str_amx_file, 6082, 1, 1);
        ret = 1;
    } else {
        p = m->stathdrs;
        prev = p;
        while (p != 0 && ret == 3) {
            if (*pp == p) {
                if (p == prev)
                    m->stathdrs = p->next;
                else
                    prev->next = p->next;
                internStarRec_PAL_free(*pp);
                *pp = 0;
                ret = 0;
            } else {
                prev = p;
                p = p->next;
            }
        }
    }
    return ret;
}
