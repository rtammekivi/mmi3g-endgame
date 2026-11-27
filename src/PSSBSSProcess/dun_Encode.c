/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char msg_encode_failed[] __asm__("s_08382cb4");



char *dun_Encode(struct dun_codec *self, const char *a, const char *in, int n)
{
    char *buf = 0;
    int len = 0;
    void *mgr = self->codec;

    if (StarRec_StrCodecMgrEncode(mgr, a, in, n, 0, &len) != 0
        || (buf = internStarRec_PAL_calloc(len, 1)) == 0
        || StarRec_StrCodecMgrEncode(self->codec, a, in, n, buf, &len) != 0) {
        dun_SendError(self->owner, msg_encode_failed);
        if (buf) {
            internStarRec_PAL_free(buf);
            buf = 0;
        }
    }
    return buf;
}
