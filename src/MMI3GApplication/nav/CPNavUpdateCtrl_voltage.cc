/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN10CMediaListC1Ev=0x083d0758 _ZN10CMediaListC1ERKS_=0x084681fc _ZN10CMediaListD1Ev=0x083d093c */
#include "CPNavUpdateCtrl.h"

extern CPNavUpdateCtrl *updateCtrl __asm__("d_09a37a80");

static inline void reportVoltage(CPNavUpdateCtrl *ctrl, int critical, int state)
{
    int isCritical = critical;
    int status = state;
    ctrl->onCriticalVoltageModeUpdate(isCritical, status);
}

int CPNavUpdateCtrl::simulateCriticalVoltage(int isNormal)
{
    if (updateCtrl != 0) {
        int isCritical = isNormal == 0;
        reportVoltage(updateCtrl, isCritical, 2);
        CMediaList empty;
        if (isCritical > 0) {
            CMediaList media(updateCtrl->m_allMedia);
            updateCtrl->onAllMediaUpdate(empty, 2);
            updateCtrl->m_allMedia = media;
        } else {
            updateCtrl->onAllMediaUpdate(updateCtrl->m_allMedia, 2);
        }
    }
    return 1;
}
