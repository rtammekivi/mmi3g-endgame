/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btaudio.h"

int btaudio_deinit(void)
{
    if (btaudio_pal != 0)
        StarRec_PAL_Audio_DeInitImplementation(&btaudio_pal);
    if (btaudio_codecMgr != 0)
        StarRec_StrCodecMgrDeInit(&btaudio_codecMgr);
    return 0;
}
