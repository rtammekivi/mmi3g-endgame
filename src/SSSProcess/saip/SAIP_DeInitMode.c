/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815a6c4[], s_0815a704[], s_0815a73c[], s_0815a77c[], s_0815a7b8[], s_0815a7e4[], s_0815a81c[],
    s_0815a84c[], s_0815a878[], s_0815a8c0[], s_0815a908[], s_0815a950[], s_0815a980[], s_0815a9b0[], s_0815a9e4[];

static inline int SAIP_DeInitCCResultBuffer(struct Saip *saip)
{
    int ret = 1;

    if (saip == 0)
        ret = 2;
    else if (saip->f164[1] != 0) {
        internStarRec_PAL_free((void *)saip->f164[1]);
        saip->f164[1] = 0;
    }
    return ret;
}

static inline int SAIP_ResetTriggerSema(void *sema)
{
    int ret = 1;
    unsigned int r;

    if (sema == 0)
        ret = 4;
    else {
        do {
            r = StarRec_PAL_SemaTryWait(sema);
            if (r > 1)
                ret = 3;
        } while (r != 1 && ret == 1);
    }
    return ret;
}

int SAIP_DeInitMode(struct Saip *saip)
{
    int ret = 1;

    if (saip == 0)
        ret = 5;
    else {
        saip->f88[3] = 0;
        if (saip->amxCtrl != 0) {
            if (saip->f88[0] == 1) {
                if (saip->amxCtrl->setCallbackActivation(saip->amxCtrl, 1) != 0)
                    SAIP_SendError(saip, s_0815a6c4);
            }
            saip->f88[1] = 0;
            saip->f88[2] = 0;
            if (saip->amxCtrl->setInputSendCb(saip->amxCtrl, 1, SAIP_ActivateSendRecogDataCB, saip) != 0)
                SAIP_SendError(saip, s_0815a704);
        }
        if (saip->amxRefCtrl != 0) {
            if (saip->f88[0] == 1) {
                if (saip->amxRefCtrl->setCallbackActivation(saip->amxRefCtrl, 1) != 0)
                    SAIP_SendError(saip, s_0815a73c);
            }
        }
        if (SAIPDevData_DevDataListDeInit(&saip->devDataList, saip->amxData) != 1)
            SAIP_SendError(saip, s_0815a77c);
        if (SAIP_DeInitCC(saip) != 1)
            SAIP_SendError(saip, s_0815a7b8);
        ret = SAIP_DeInitCCResultBuffer(saip);
        if (ret != 1)
            SAIP_SendError(saip, s_0815a7e4);
        if (SAIP_ResetDbgStatus(saip) != 1)
            SAIP_SendError(saip, s_0815a81c);
        if (SAIP_DeInitSSE(saip) != 1) {
            SAIP_SendError(saip, s_0815a84c);
            ret = 3;
        }
        saip->f88[4] = 0;
        if (saip->dataBufs != 0) {
            if (SAIP_FreeBuffers(&saip->dataBufs, saip->dataCnt) != 1) {
                SAIP_SendError(saip, s_0815a878);
                ret = 3;
            }
        }
        if (saip->refBufs != 0) {
            if (SAIP_FreeBuffers(&saip->refBufs, saip->refCnt) != 1) {
                SAIP_SendError(saip, s_0815a8c0);
                ret = 3;
            }
        }
        if (saip->recvBufs != 0) {
            if (SAIP_FreeBuffers(&saip->recvBufs, saip->recvCnt) != 1) {
                SAIP_SendError(saip, s_0815a908);
                ret = 3;
            }
        }
        saip->dataCnt = 0;
        saip->recvCnt = 0;
        saip->refCnt = 0;
        saip->f88[0] = 0;
        if (SAIP_ResetTriggerSema(saip->threadSema) != 1) {
            SAIP_SendError(saip, s_0815a950);
            ret = 3;
        }
        if (saip->pdb != 0) {
            if (StarRec_Pdb_DeInit(&saip->pdb) != 0) {
                SAIP_SendError(saip, s_0815a980);
                ret = 3;
            }
        }
        if (saip->sema80 != 0) {
            if (StarRec_PAL_SemaDeInit(&saip->sema80) != 0) {
                SAIP_SendError(saip, s_0815a9b0);
                ret = 3;
            }
        }
        if (saip->sema84 != 0) {
            if (StarRec_PAL_SemaDeInit(&saip->sema84) != 0) {
                SAIP_SendError(saip, s_0815a9b0);
                ret = 3;
            }
        }
        if (SAIP_SetOperationMode(saip, 0) != 1) {
            SAIP_SendError(saip, s_0815a9e4);
            ret = 3;
        }
        if (saip->sseError != 0)
            dynstring_reset(saip->sseError);
        saip->f32[0] = 0;
        saip->f32[1] = 0;
    }
    return ret;
}
