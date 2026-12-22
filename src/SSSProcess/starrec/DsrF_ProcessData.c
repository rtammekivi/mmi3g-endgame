/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

int Srec_ProcessData(void *srec, unsigned int state) __asm__("FUN_080b7474");
const char *Srec_GetErrorText(void *srec) __asm__("FUN_080bffb8");
int DsrF_UpdateState(int handle) __asm__("FUN_080ae7e4");
int DsrF_ProcessData(int handle) __asm__("FUN_080ae968");

extern char s_0816023c[];

int DsrF_ProcessData(int handle)
{
    int ret = DsrF_CheckState(handle, DSR_ANY_STATE);
    struct Dsr *dsr;

    if (ret == 0) {
        dsr = DSR_handles[handle];
        if (dsr->state == 1 || dsr->state == 2 || dsr->state == 3) {
            DsrF_ReportState(handle);
            ret = 2;
        } else if (dsr->state == 5 || dsr->state == 10 || dsr->state == 12) {
            if (Srec_ProcessData(dsr->srec, dsr->state) == 0)
                ret = DsrF_UpdateState(handle);
            else {
                StarRec_PAL_strcpy(dsr->message, s_0816023c);
                StarRec_PAL_strcat(dsr->message, Srec_GetErrorText(dsr->srec));
                ret = 21;
            }
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
