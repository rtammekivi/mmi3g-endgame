/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDbgInfo_Destroy(struct SaopDbgInfo **dbg)
{
    int ret = 0;
    unsigned int i = 0;

    if (dbg != 0 && *dbg != 0) {
        if ((*dbg)->channelOn != 0) {
            i = 0;
            if (i < (*dbg)->modules) {
                do {
                    if ((*dbg)->channelOn[i] != 0) {
                        internStarRec_PAL_free((*dbg)->channelOn[i]);
                        (*dbg)->channelOn[i] = 0;
                    }
                    i++;
                } while (i < (*dbg)->modules);
            }
            internStarRec_PAL_free((*dbg)->channelOn);
            (*dbg)->channelOn = 0;
        }
        if ((*dbg)->dataOn != 0) {
            internStarRec_PAL_free((*dbg)->dataOn);
            (*dbg)->dataOn = 0;
        }
        if ((*dbg)->f16 != 0) {
            internStarRec_PAL_free((*dbg)->f16);
            (*dbg)->f16 = 0;
        }
        internStarRec_PAL_free(*dbg);
        *dbg = 0;
    }
    return ret;
}
