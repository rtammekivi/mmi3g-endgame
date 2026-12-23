#include "scp.h"

typedef struct ScSlot {
    int a0[2];
    StarRec_PAL_Sema sema;
    int timedOut;
    int countdown;
} ScSlot;

typedef struct ScGroup {
    unsigned int count;
    int a4;
    StarRec_PAL_Mutex mutex;
    ScSlot *slots;
    void *disp;
} ScGroup;

typedef struct ScMgr {
    StarRec_PAL_Sema sema;
    int a4;
    int stop;
    ScGroup *groups[30];
    unsigned int groupCount;
} ScMgr;

int CDispatcher_SendError2Router(void *d, const char *text);
void *sSysCallMgr_ProcessThread(ScMgr *m) __asm__("FUN_00034fc4");

void *sSysCallMgr_ProcessThread(ScMgr *m)
{
    int done = 0;
    int again;
    int pending;
    unsigned int g;
    unsigned int i;
    ScGroup *grp;
    ScSlot *slot;

    if (m != NULL) {
        do {
            if (StarRec_PAL_SemaWait(m->sema) != 0) {
                done = 1;
            } else {
                again = 1;
                if (m->stop == 1) {
                    done = 1;
                } else {
                    while (again == 1) {
                        pending = 0;
                        for (g = 0; g < m->groupCount; g++) {
                            grp = m->groups[g];
                            if (StarRec_PAL_MutexWait(grp->mutex) != 0) {
                                done = 1;
                                CDispatcher_SendError2Router(
                                    grp->disp, "sSysCallMgr_ProcessThread(), function call StarRec_PAL_MutexWait() failed.");
                            } else {
                                for (i = 0; i < grp->count; i++) {
                                    slot = &grp->slots[i];
                                    if (slot->countdown != 0) {
                                        slot->countdown--;
                                        if (slot->countdown == 0) {
                                            slot->timedOut = 1;
                                            again = 0;
                                            if (StarRec_PAL_SemaSignal(slot->sema) != 0) {
                                                done = 1;
                                                CDispatcher_SendError2Router(
                                                    grp->disp,
                                                    "sSysCallMgr_ProcessThread(), function call StarRec_PAL_SemaSignal() failed.");
                                            }
                                        } else {
                                            pending++;
                                        }
                                    }
                                }
                                if (StarRec_PAL_MutexSignal(grp->mutex) != 0) {
                                    done = 1;
                                    again = 0;
                                    CDispatcher_SendError2Router(
                                        grp->disp, "sSysCallMgr_ProcessThread(), function call StarRec_PAL_MutexSignal() failed.");
                                }
                            }
                        }
                        if (pending == 0) {
                            again = 0;
                        }
                        if (again == 1) {
                            StarRec_PAL_msleep(500);
                        }
                    }
                }
            }
        } while (done == 0);
    }
    return NULL;
}
