/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

extern char s_08136344[], s_08136490[], s_081364d4[], s_081364dc[], s_081367e0[], s_08136810[];

const char *GetPatternNrList(struct SSDsrEnroll *enroll, const char *rulename, int *count, int **list)
{
    const char *status;

    if (enroll == 0) {
        status = s_081364dc;
    } else {
        if (rulename == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136490, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136810);
            }
            status = s_081364dc;
        } else if (list == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_081367e0, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136810);
            }
            status = s_081364dc;
        } else if (DSR_GetParam(SSDsr_GetF12(enroll->dsr), 524, rulename, count, list) == 0) {
            status = s_081364d4;
        } else {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136810);
            }
            status = s_081364dc;
        }
    }
    return status;
}
