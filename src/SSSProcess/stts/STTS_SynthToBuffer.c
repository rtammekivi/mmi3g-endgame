/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_SynthToBuffer(const char *text, void *handle, struct Stts *stts, void *buffer, int size)
{
    int ret = 0;

    if (handle == 0) {
        ret = 3;
    } else if (STTS_CheckHandle(handle, stts) != 0) {
        ret = 4;
    } else if (text == 0 || buffer == 0 || size == 0) {
        ret = 1;
    } else if (stts->type != STTS_TYPE_SVOX) {
        ret = 2;
    } else if (StarRec_PAL_strlen(text) == 0) {
        ret = 1;
    } else {
        const char *conv = text;
        if (STTS_ConvertText(stts, text, stts->converted) != 0)
            ret = 1;
        else
            conv = stts->converted->text;
        if (ret == 0)
            ret = Svox_SynthToBuffer(stts->svox, conv, buffer, size);
    }
    return ret;
}
