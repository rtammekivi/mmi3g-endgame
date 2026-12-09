/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

extern const char msg_invalid_dst[] __asm__("s_082df118");
extern const char msg_invalid_src[] __asm__("s_082df14c");

int DA_vcExport_Encode_strcat(struct DA_Instance *self, char *dst, int max, const char *src, int charset, int encoding)
{
    int ret = 0;
    unsigned int slen;
    unsigned int room;
    register int kr12 __asm__("r12");
    register int kr13 __asm__("r13");

    if (self == 0)
        ret = 1;
    else if (self->owner == 0)
        ret = 1;
    else if (dst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_dst);
    } else if (src == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_src);
    } else {
        __asm__ ("" : : "r" (dst));
        slen = StarRec_PAL_strlen(src);
        room = max - StarRec_PAL_strlen(dst);
        if (room != 0 && room > slen)
            StarRec_PAL_strcat(dst, src);
    }
    __asm__ ("" : : "r" (kr12));
    __asm__ ("" : : "r" (kr13));
    { register int z __asm__("r1"); __asm__ volatile ("" : "=z" (z)); }
    return ret;
}
