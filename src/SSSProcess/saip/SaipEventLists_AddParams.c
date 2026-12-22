/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SaipEventLists_AddParams(struct SaipEventLists *lists, struct SaipEvent *event, struct GCFListFV *params)
{
    int ret = 1;
    struct GCFListFV *fv;
    unsigned int len;
    char *buf;
    const char *str;

    if (event == 0 || params == 0 || lists == 0)
        ret = 3;
    else {
        fv = params->elem;
        if (fv == 0)
            ret = 3;
        while (fv != 0 && ret == 1 && event->paramCnt <= 9) {
            str = (const char *)fv->elem;
            len = StarRec_PAL_strlen(str);
            if (len != 0) {
                buf = internStarRec_PAL_calloc(len + 1, 1);
                if (buf == 0)
                    ret = 2;
                else {
                    StarRec_PAL_memcpy(buf, str, len);
                    event->params[event->paramCnt] = buf;
                    event->paramCnt++;
                }
            } else
                ret = 3;
            fv = fv->next;
        }
        if (event->paramCnt == 10 && fv != 0)
            ret = 3;
    }
    return ret;
}
