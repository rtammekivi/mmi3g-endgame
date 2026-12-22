/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDbgInfo_Create(struct SaopDbgInfo **out, void *trace, int instId)
{
    int ret = 0;
    unsigned int i;
    struct SaopDbgInfo *dbg = 0;

    if (out == 0 || *out != 0 || trace == 0 || instId < 0)
        ret = 1;
    else {
        dbg = internStarRec_PAL_calloc(1, sizeof(*dbg));
        if (dbg == 0)
            ret = 2;
        else {
            dbg->instId = instId;
            dbg->modules = 6;
            dbg->channels = 100;
            if ((dbg->f16 = internStarRec_PAL_calloc(6,
                                                     4)) == 0 || (dbg->dataOn = internStarRec_PAL_calloc(dbg->modules,
                                                                                                         4)) == 0 || (dbg->channelOn = internStarRec_PAL_calloc(dbg->modules, 4)) == 0)
                ret = 2;
            else {
                for (i = 0; i < dbg->modules; i++) {
                    if ((dbg->channelOn[i] = internStarRec_PAL_calloc(dbg->channels, 4)) == 0)
                        ret = 2;
                }
                dbg->trace = trace;
                *out = dbg;
                dbg = 0;
            }
        }
        if (dbg != 0)
            SaopDbgInfo_Destroy(&dbg);
    }
    return ret;
}
