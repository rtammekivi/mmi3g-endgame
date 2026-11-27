/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

void oppserver_gcfRespFree(struct oppgcf_resp *resp)
{
    do {
        OPPGCF_CHECK_SELF(resp, 1361, oppgcf_msgRespNull, oppgcf_msgRespFreed, oppgcf_msgRespBad, return)
    } while (oppgcf_busy);
    if (resp->gcf != 0)
        GCFStruct_FreeGCFStruct(resp->gcf);
    StarRec_PAL_memset(resp, 0, 16);
    internStarRec_PAL_free(resp);
}
