/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CGRPMJobListC1Ev=0x09033e24 _ZN12CGRPMJobListD1Ev=0x0805f374 */
#include "CJobTable.h"

extern const CHBTraceInfo jobTableInfo __asm__("d_09d7da6c");
extern const char jobTableFile[] __asm__("d_09982958");
extern const char defaultText[] __asm__("d_09982968");
extern const char waitingText[] __asm__("d_099829dc");
extern const char revokeText[] __asm__("d_09982a20");
extern const char unknownStateText[] __asm__("d_09982a50");

int CJobTable::doSetJobState(int index, int state)
{
    CHBTrace trace(&jobTableInfo);
    int changed = 0;
    CGRPMJob *job = m_jobs.at(index);
    int oldState = job->state();
    if (oldState != state) {
        unsigned required = quantityOf(job, 0);
        unsigned effective = quantityOf(job, 1);
        int wasAllocated = job->isAllocated();
        job->setState(state);
        int skipped = state == 8 && oldState == 2;
        if (skipped)
            state = 0;
        if (oldState == 7)
            m_revoking -= required;
        if (state == 7)
            m_revoking += required;
        int allocated = job->isAllocated();
        if (allocated != wasAllocated) {
            changed = 1;
            if (allocated)
                m_reserved += effective;
            else
                m_reserved -= effective;
        }
        if (state == 0) {
            trace.info(defaultText, totalQuantity(), effective, required);
            m_jobs.remove(index, index);
            if (job->isShadow())
                job->detachFromPrincipal();
        } else if (state == 4 && m_shadowMode && !job->isPrincipal()) {
            trace.info(waitingText);
            if (m_reserved < required)
                hbAssertFailed(339, jobTableFile);
            m_reserved -= required;
            changed = 1;
        }
    }
    return changed;
}

unsigned CJobTable::doRevoc(int index, CGRPMJobList &changed, int *revoked, int force)
{
    CHBTrace trace(&jobTableInfo);
    CGRPMJob *job = m_jobs.at(index);
    unsigned quantity = quantityOf(job, 1);
    if (!job->isAllocated())
        return 0;
    int oldState = job->state();
    int state;
    switch (oldState) {
    case 2:
    case 3:
    case 5:
        state = job->isWaitable() ? 2 : 0;
        break;
    case 4:
        state = job->isWaitable() ? 4 : 0;
        break;
    case 6:
        if (!force) {
            state = 7;
            break;
        }
    case 10:
        state = job->isWaitable() ? 9 : 8;
        break;
    case 7:
        if (force) {
            state = job->isWaitable() ? 9 : 8;
            break;
        }
    case 8:
    case 9:
    case 11:
    case 12:
        if (invalidApplication == job->application()) {
            state = 8;
            trace.info(revokeText, job->id());
            if (changed.indexOf((CGRPMJob *)job) == -1) {
                changed.push((CGRPMJob *)job);
                *revoked = 1;
            }
        } else {
            state = oldState;
        }
        break;
    default:
        state = oldState;
        trace.error(unknownStateText);
        break;
    }
    if (state != oldState) {
        *revoked = 1;
        if (changed.indexOf((CGRPMJob *)job) == -1)
            changed.push((CGRPMJob *)job);
        doSetJobState(index, state);
    }
    int waiting = m_shadowMode != 0 && oldState == 4;
    if (waiting)
        quantity = 0;
    return quantity;
}
