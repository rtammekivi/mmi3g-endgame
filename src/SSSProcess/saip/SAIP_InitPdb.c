/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08159354[], s_08159380[], s_081593b8[], s_081593f4[], s_08159434[], s_08159468[], s_0815948c[],
    s_081594b8[];

int SAIP_InitPdb(struct Saip *saip)
{
    int err = 0;
    int ret = 1;
    int blockSize = 0;
    void *pdb = 0;
    int res = 0;
    struct SaipPdbInit init;

    if (saip == 0) {
        ret = 5;
    } else if (saip->pdb == 0) {
        if (saip->sse != 0 && saip->sseResult != 0) {
            init.f8 = -1;
            init.sse = saip->sse;
            init.sseResult = saip->sseResult;
            if (StarRec_Pdb_Init(&pdb, &init) != 0) {
                SAIP_SendError(saip, s_08159354);
                ret = 3;
            } else if ((res = StarRec_Pdb_SetParam(pdb, 1, saip->f148)) != 0) {
                SAIP_SendError(saip, s_08159380);
                ret = 3;
            } else if ((res = StarRec_Pdb_SetParam(pdb, 4, 1)) != 0) {
                SAIP_SendError(saip, s_081593b8);
                ret = 3;
            } else if (StarRec_Pdb_SetParam(pdb, 5, 1) != 0) {
                SAIP_SendError(saip, s_081593f4);
                ret = 3;
            } else if (StarRec_Pdb_GetBlockSize(pdb, &blockSize) != 0) {
                SAIP_SendError(saip, s_08159434);
                ret = 3;
            } else {
                saip->pdb = pdb;
                saip->f48 = blockSize;
            }
            if (ret != 1) {
                if (pdb != 0)
                    StarRec_Pdb_DeInit(&pdb);
            }
        } else {
            SAIP_SendError(saip, s_08159468);
            ret = 8;
        }
    } else {
        if (StarRec_Pdb_Reset(saip->pdb) != 0) {
            SAIP_SendError(saip, s_0815948c);
            ret = 3;
        } else if (StarRec_Pdb_SetParam(pdb, 1, saip->f148) != 0) {
            SAIP_SendError(saip, s_081594b8);
            ret = 3;
        } else if ((err = StarRec_Pdb_GetBlockSize(pdb, &blockSize)) != 0) {
            SAIP_SendError(saip, s_08159434);
            ret = 3;
        } else {
            saip->f48 = blockSize;
        }
    }
    return ret;
}
