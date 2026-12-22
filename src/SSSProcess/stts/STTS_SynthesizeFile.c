/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165098[];

int STTS_SynthesizeFile(const char *path, void *config, void *handle, struct Stts *stts, void *callback, int unused,
                        void *arg)
{
    char *text;
    int ret;

    text = Text_LoadFile(path);
    if (text == 0)
        return 1;
    if (stts->type != STTS_TYPE_SVOX) {
        internStarRec_PAL_free(text);
        return STTS_Trace(s_08165098);
    }
    ret = STTS_SynthesizeText(text, handle, stts, callback, arg);
    internStarRec_PAL_free(text);
    return ret;
}
