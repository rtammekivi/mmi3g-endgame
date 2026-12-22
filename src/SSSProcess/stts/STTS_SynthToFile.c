/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_SynthToFile(const char *text, const char *file, void *handle, struct Stts *stts, void *callback, void *arg)
{
    int ret;

    if (handle == 0) {
        ret = 3;
    } else if (STTS_CheckHandle(handle, stts) != 0) {
        ret = 4;
    } else if (text == 0 || file == 0 || callback == 0 || arg == 0) {
        ret = 1;
    } else if (stts->type != STTS_TYPE_SVOX) {
        ret = 2;
    } else {
        stts->f0[3] = (int)callback;
        stts->f0[2] = (int)arg;
        ret = Svox_SynthToFile(stts->svox, text, (int)file);
        Svox_Finish(stts->svox);
        stts->f28 = 0;
        stts->f32[0] = 0;
    }
    return ret;
}
