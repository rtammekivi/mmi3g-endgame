/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int playerIsTep(const char *name) __asm__("FUN_080654d0");
int playerIsVepFile(const char *name) __asm__("FUN_08065504");
int DSR_WritePatterns(void *handle, const char *rulename, const void *data) __asm__("FUN_080af244");
int DSR_DeletePattern(void *handle, const char *rulename, int number) __asm__("FUN_080af46c");
const char *DeletePatterns(struct SSDsrEnroll *enroll, const char *rulename, int number) __asm__("FUN_08066e38");

extern char s_08136344[], s_08136490[], s_081364d4[], s_081364dc[], s_08137534[], s_08137564[], s_08137594[],
    s_081375cc[], s_081375f0[];

const char *DeletePatterns(struct SSDsrEnroll *enroll, const char *rulename, int number)
{
    int count = -1;
    int *list = 0;
    int i = 0;
    int rc;

    if (enroll == 0)
        return s_081364dc;
    if (rulename == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136490, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081375f0);
        }
        return s_081364dc;
    }
    if (number == -1) {
        if (playerIsTep(rulename) != 0) {
            if (StarRec_PAL_strcmp(GetPatternNrList(enroll, rulename, &count, &list), s_081364d4) != 0) {
                if (SSDsr_SetErrorMsg(enroll->dsr, s_08137534, 0) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_081375f0);
                }
                return s_081364dc;
            }
            if (DSR_WritePatterns(SSDsr_GetF12(enroll->dsr), rulename, 0) != 0) {
                if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_081375f0);
                }
                return s_081364dc;
            }
            for (i = 0; i < count; i++)
                SSDsrEnroll_StorePattern(enroll, list[i], rulename);
        } else if (playerIsVepFile(rulename) != 0) {
            if (DSR_WritePatterns(SSDsr_GetF12(enroll->dsr), rulename, 0) != 0) {
                if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_081375f0);
                }
                return s_081364dc;
            }
        } else {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08137564, rulename) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081375f0);
            }
            return s_081364dc;
        }
    } else if (playerIsTep(rulename) != 0) {
        rc = DSR_DeletePattern(SSDsr_GetF12(enroll->dsr), rulename, number);
        if (rc != 0) {
            if (rc == 52) {
                CDispatcher_SendInfo2Router(enroll->cdispatcher, s_08137594);
            } else {
                if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_081375f0);
                }
                return s_081364dc;
            }
        }
        SSDsrEnroll_StorePattern(enroll, number, rulename);
    } else {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_081375cc, rulename) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081375f0);
        }
        return s_081364dc;
    }
    return s_081364d4;
}
