/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

int audiopp_logic_start(void) __asm__("FUN_081d4a04");

int audiopp_logic_start(void)
{
    int ret = 0;

    audiopp_logic.busy = 0;
    if (cvc_open(&cvc_handle, audiopp_cvc_callback, cvc_handle) != 0) {
        ret = 5;
    } else {
        audiopp_sink.f4 = 0;
        audiopp_sink.callback = audiopp_sink_callback;
        audiopp_sink.f0 = 0;
        if (audio_sink_register(&audiopp_sink) != 0 || audio_sink_enable(&audiopp_sink, 0xffff) != 0) {
            ret = 1;
        } else {
            audiopp_logic.f20 = 0;
            audiopp_logic.opened = 1;
            audiopp_logic.state = 5;
        }
    }
    return ret;
}
