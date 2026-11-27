/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

void AudioPP_logic_Close(void)
{
    audiopp_logic.callback = 0;
    audiopp_logic.ctx = 0;
}
