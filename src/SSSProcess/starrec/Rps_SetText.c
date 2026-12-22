/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

extern char s_08179f70[], s_08179f88[];

int Rps_SetText(struct Rps *rps, const char *name, const char *text)
{
    void *value = Rps_GetValue(rps, name);
    int err = Rps_CopyText(value, text, StarRec_PAL_strlen(text));
    const char *msg;

    if (err != 0) {
        msg = err == -5 ? s_08179f70 : s_08179f88;
        StarRec_PAL_strcpy(rps->buf, msg);
    }
    return err;
}
