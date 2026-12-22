/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int SSVERulePatternList_SetIncompleteEncodedVEPrompt(void *list, const char *name, void **data)
    __asm__("FUN_08070994");
int SSDsrEnroll_SendRespMsgOfBlockingGetPrompt(struct SSDsrEnroll *enroll, const char *result) __asm__("FUN_0806d0e4");
int SSDsrEnroll_SendRespMsgOfGetPromptWait(struct SSDsrEnroll *enroll, struct GCFStruct *resp,
                                           const char *result) __asm__("FUN_0806a3c4");
int StarRec_IoFileClose(void **file);
int StarRec_IoMemClose(void **file);
int StarRec_PAL_SemaSignal(void *sema);
void SSDsrEnroll_VEPromptEncodedCb(void *data, void *io, int reason) __asm__("FUN_0806d184");

extern char s_081364d4[], s_081364dc[], s_0813a0e8[];

void SSDsrEnroll_VEPromptEncodedCb(void *data, void *io, int reason)
{
    struct SSDsrEnroll *enroll;

    if (data == 0)
        return;
    enroll = data;
    switch (reason) {
    case 2:
        if (io != 0)
            StarRec_IoFileClose(&io);
        if (enroll != 0) {
            if (enroll->mutex != 0)
                StarRec_PAL_MutexWait(enroll->mutex);
            SSVERulePatternList_SetIncompleteEncodedVEPrompt(enroll->patternList, 0, 0);
            if (enroll->lastPattern != 0) {
                internStarRec_PAL_free(enroll->lastPattern);
                enroll->lastPattern = 0;
            }
            if (enroll->rulename != 0) {
                internStarRec_PAL_free(enroll->rulename);
                enroll->rulename = 0;
            }
            enroll->number = -1;
            if (enroll->f64 != 0) {
                if (SSDsrEnroll_SendRespMsgOfBlockingGetPrompt(enroll, s_081364d4) != 0) {
                    GCFStruct_FreeGCFStruct(enroll->f64);
                    enroll->f64 = 0;
                }
            }
            if (enroll->f68 != 0) {
                SSDsrEnroll_SendRespMsgOfGetPromptWait(enroll, enroll->f68, s_081364d4);
                enroll->f68 = 0;
            }
            if (enroll->mutex != 0)
                StarRec_PAL_MutexSignal(enroll->mutex);
        }
        break;
    case 4:
        if (io != 0)
            StarRec_IoFileClose(&io);
        if (enroll != 0) {
            if (enroll->mutex != 0)
                StarRec_PAL_MutexWait(enroll->mutex);
            if (enroll->f92[2] == 0)
                SSVERulePatternList_SetIncompleteEncodedVEPrompt(enroll->patternList, 0, 0);
            enroll->number = -1;
            if (enroll->rulename != 0) {
                internStarRec_PAL_free(enroll->rulename);
                enroll->rulename = 0;
            }
            if (enroll->lastPattern != 0) {
                internStarRec_PAL_free(enroll->lastPattern);
                enroll->lastPattern = 0;
            }
            if (enroll->f64 != 0) {
                if (enroll->f92[2] == 0) {
                    if (SSDsrEnroll_SendRespMsgOfBlockingGetPrompt(enroll, s_0813a0e8) != 0) {
                        GCFStruct_FreeGCFStruct(enroll->f64);
                        enroll->f64 = 0;
                    }
                } else {
                    if (SSDsrEnroll_SendRespMsgOfBlockingGetPrompt(enroll, s_081364dc) != 0) {
                        GCFStruct_FreeGCFStruct(enroll->f64);
                        enroll->f64 = 0;
                    }
                }
            }
            enroll->f92[2] = 0;
            if (enroll->f68 != 0) {
                SSDsrEnroll_SendRespMsgOfGetPromptWait(enroll, enroll->f68, s_0813a0e8);
                enroll->f68 = 0;
            }
            if (enroll->mutex != 0)
                StarRec_PAL_MutexSignal(enroll->mutex);
            if (enroll->sema != 0)
                StarRec_PAL_SemaSignal(enroll->sema);
        }
        break;
    case 5:
        if (enroll != 0) {
            if (enroll->mutex != 0)
                StarRec_PAL_MutexWait(enroll->mutex);
            enroll->f92[2] = 1;
            if (enroll->number >= 0 && enroll->rulename != 0) {
                if (enroll->mutex != 0)
                    StarRec_PAL_MutexSignal(enroll->mutex);
                SSDsrEnroll_StorePattern(enroll, enroll->number, enroll->rulename);
            } else {
                if (enroll->mutex != 0)
                    StarRec_PAL_MutexSignal(enroll->mutex);
            }
            SSVERulePatternList_SetIncompleteEncodedVEPrompt(enroll->patternList, 0, 0);
        }
    case 0:
    case 3:
        if (io != 0)
            StarRec_IoMemClose(&io);
        break;
    case 1:
        break;
    }
}
