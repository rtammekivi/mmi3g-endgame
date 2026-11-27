/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btaudio.h"

extern const char str_CODEC_HEX[] __asm__("s_0838fafc");

int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int btaudio_encodeHex(const void *data, int len, char **out) __asm__("FUN_0820522c");

int btaudio_encodeHex(const void *data, int len, char **out)
{
    int ret = 0;
    int n = 0;
    int r;

    if (btaudio_codecMgr == 0)
        ret = 15;
    else {
        r = StarRec_StrCodecMgrEncode(btaudio_codecMgr, str_CODEC_HEX, data, len, 0, &n);
        if (r != 0) {
            ret = 1;
            *out = 0;
        } else {
            *out = internStarRec_PAL_calloc(n + 1, 1);
            if (*out != 0) {
                if (StarRec_StrCodecMgrEncode(btaudio_codecMgr, str_CODEC_HEX, data, len, *out, &n) != 0) {
                    ret = 1;
                    internStarRec_PAL_free(*out);
                    *out = 0;
                }
            }
        }
    }
    return ret;
}
