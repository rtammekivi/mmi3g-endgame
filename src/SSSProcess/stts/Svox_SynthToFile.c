/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081652d4[], s_081652dc[], s_08165318[];

int SVOX_SynthItemFile(void *engine, void *channel, const char *name);

int Svox_SynthToFile(struct Svox *svox, const char *text, int size)
{
    int ret = 0;
    int err;
    int type = 0;
    int len = 0;

    if (svox == 0 || text == 0) {
        ret = 1;
    } else if (size == 0) {
        ret = 1;
    } else {
        err = 0;
        if (text == 0 || size == 0) {
            err = 1;
        } else if (StarRec_PAL_strncmp(text, s_081652d4, 4) == 0) {
            type = 1;
        } else if (StarRec_PAL_strncmp(text, s_081652dc, 4) == 0) {
            type = 2;
        } else {
            err = 1;
            type = 0;
        }
        if (err != 0) {
            ret = 1;
        } else if (type == 1) {
            len = size - 4;
            if (dynstring_reset(svox->name) != 0 || dynstring_append(svox->name, s_08165318, text + 4, len, &len) != 0) {
                ret = 1;
            } else if (Svox_SetState(svox, 2) == 0) {
                SVOX_SynthItemFile(svox->engine, svox->channel, svox->name->text);
                if (ret != 0)
                    ret = 9;
                if (Svox_SetState(svox, 1) != 0)
                    ret = 1;
            } else {
                ret = 1;
            }
        } else if (type == 2) {
            if (Svox_SetState(svox, 2) == 0) {
                SVOX_SynthString(svox->engine, svox->channel, text + 4, 0);
                if (ret != 0)
                    ret = 9;
                if (Svox_SetState(svox, 1) != 0)
                    ret = 1;
            } else {
                ret = 1;
            }
        } else {
            ret = 1;
        }
    }
    return ret;
}
