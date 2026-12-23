/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

extern char s_0815f174[], s_0815f680[], s_081603f0[], s_08160408[], s_0816042c[], s_0816044c[], s_0816047c[];
extern char s_081604b4[];

int Srec_FindModel(void *srec, const char *name, int *index) __asm__("FUN_080b5cc4");
int Srec_FinishTraining(void *srec, int rule, int *value, unsigned int *count, int **results) __asm__("FUN_080ba6e8");
int DsrF_CheckUtterances(int handle, const char *rulename, int *patternId, unsigned int *count, int **list)
    __asm__("FUN_080aee78");

int DsrF_CheckUtterances(int handle, const char *rulename, int *patternId, unsigned int *count, int **list)
{
    int index;
    void *srec;
    struct Dsr **dsr;
    int type;
    int ret = DsrF_CheckState(handle, 11, 13, DSR_END_STATES);

    if (ret == 0) {
        if (rulename == 0 || patternId == 0 || count == 0 || list == 0) {
            dsr = &DSR_handles[handle];
            StarRec_PAL_strcpy((*dsr)->message, s_0815f174);
            DsrParam_MutexSignal((*dsr)->mutex);
            return 21;
        }
        *patternId = -1;
        dsr = &DSR_handles[handle];
        srec = (*dsr)->srec;
        type = Srec_FindModel(srec, rulename, &index);
        if (type < 0) {
            StarRec_PAL_strcpy((*dsr)->message, s_081603f0);
            StarRec_PAL_strcat((*dsr)->message, rulename);
            DsrParam_MutexSignal((*dsr)->mutex);
            return 50;
        }
        if (type != 5) {
            StarRec_PAL_strcpy((*dsr)->message, s_08160408);
            StarRec_PAL_strcat((*dsr)->message, rulename);
            DsrParam_MutexSignal((*dsr)->mutex);
            return 53;
        }
        switch (Srec_FinishTraining(srec, index, patternId, count, list)) {
        case 0:
            ret = 0;
            break;
        case -3:
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
            ret = 9;
            break;
        case -2:
        case -4:
        case -7:
        case -10:
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0816042c);
            ret = 59;
            break;
        case -5:
            if (*patternId != -1) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0816044c);
                ret = 55;
            } else {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0816047c);
                ret = 73;
            }
            break;
        default:
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081604b4);
            ret = 21;
            break;
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
