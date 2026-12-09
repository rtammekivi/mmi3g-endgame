#include "scp.h"

typedef struct SAMState {
    StarRec_PAL_Mutex mutex;
    int a4[6];
    int restarts;
    StarRec_PAL_Sema sema;
    int mode;
} SAMState;

int StarRec_PAL_printf(const char *format, ...);
int sSAM_StopInternal(SAMState *sam) __asm__("FUN_00020d40");
int sSAM_Start(SAMState *sam) __asm__("FUN_00020380");
int sSAM_Restart(SAMState *sam) __asm__("FUN_00020e70");

int sSAM_Restart(SAMState *sam)
{
    if (sam != NULL) {
        if (StarRec_PAL_SemaSignal(sam->sema) == 0) {
            if (StarRec_PAL_MutexWait(sam->mutex) == 0) {
                if (sam->mode != 1) {
                    if (sSAM_StopInternal(sam) == 0) {
                        StarRec_PAL_printf("--> SAM is stopped.\n");
                        if (sSAM_Start(sam) == 0) {
                            sam->restarts++;
                            StarRec_PAL_printf("--> SAM is restarted #%d.\n", sam->restarts);
                        }
                    }
                }
                StarRec_PAL_MutexSignal(sam->mutex);
            }
        }
    }
    return 0;
}
