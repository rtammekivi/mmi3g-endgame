/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_08156974[];

int SaopChain_Abort(struct SaopChain *chain)
{
    int ret = 0;
    unsigned int i;
    const char *msg = 0;

    if (chain == 0)
        ret = 3;
    else if (chain->devices == 0 || chain->cc == 0 || chain->paco == 0)
        ret = 7;
    else {
        chain->started = 0;
        for (i = 0; i < chain->deviceCnt; i++) {
            if (SaopDevice_Abort(chain->devices[i]) != 0)
                ret = 7;
        }
        if (StarRec_CC_FinalErrorString(chain->cc, &msg) != 0)
            ret = 7;
        else
            SaopDbgInfo_Trace(chain->dbg, 2, s_08156974, 0, StarRec_PAL_strlen(msg), msg);
        if (StarRec_CC_Reset(chain->cc) != 0)
            ret = 7;
        if (PaCo_Reset(chain->paco, 0) != 0)
            ret = 7;
    }
    return ret;
}
