/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btaudio.h"

int btaudio_init(void *ctx)
{
    int ret = 0;
    int r;

    if (btaudio_avdtpReady == 0) {
        r = avdtp_init();
        if (r != 1)
            ret = 5;
        else
            btaudio_avdtpReady = r;
    }
    if (ret != 0)
        return ret;
    if (btaudio_sbcReady == 0) {
        r = sbc_init();
        if (r != 1)
            ret = 5;
        else
            btaudio_sbcReady = r;
    }
    if (ret != 0)
        return ret;
    if (StarRec_PAL_Audio_InitImplementation(&btaudio_pal, 0) != 0 || StarRec_StrCodecMgrInit(&btaudio_codecMgr, btaudio_codecs) != 0)
        ret = 5;
    else
        btaudio_ctx = ctx;
    if (ret != 0)
        btaudio_deinit();
    return ret;
}
