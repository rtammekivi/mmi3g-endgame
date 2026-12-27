/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CGRPMJobListC1Ev=0x09033e24 _ZN12CPointerListD2Ev=0x0805f374 */
#include "CJobTable.h"

extern const CHBTraceInfo jobTableInfo __asm__("d_09d7da6c");
extern const char jobTableFile[] __asm__("d_09982958");
extern const char endOfTableText[] __asm__("d_09982a84");
extern const char reservationText[] __asm__("d_09982abc");
extern const char quantityText[] __asm__("d_09982af0");
extern const char insertedText[] __asm__("d_09982b64");
extern const char ownedText[] __asm__("d_09982ba8");
extern const char conflictText[] __asm__("d_09982be4");

int CJobTable::checkForReserv(CGRPMJobList &changed)
{
    CHBTrace trace(&jobTableInfo);
    trace.info(reservationText, m_available, allocatedQuantity());
    if (isIdle())
        return 0;
    if (m_available >= allocatedQuantity()) {
    int result = 0;
    unsigned free = m_available - allocatedQuantity();
    int blocked = 0;
    int passed = 0;
    for (int i = 0; m_jobs.count() != i; i++) {
        unsigned quantity = quantityOf(m_jobs.at(i), 1);
        if (m_jobs.at(i)->state() == 2 || m_jobs.at(i)->state() == 1) {
            if (quantity <= free) {
                result = 1;
                if (doSetJobState(i, 3)) {
                    if (changed.indexOf((CGRPMJob *)m_jobs.at(i)) == -1)
                        changed.push((CGRPMJob *)m_jobs.at(i));
                }
                free -= quantity;
                if (blocked)
                    passed += quantity;
            } else {
                if (quantity <= revokingQuantity() + free || m_shadowMode != 2)
                    break;
                if (quantity <= m_passed + (revokingQuantity() + free) && checkForRevoc(changed))
                    break;
                blocked = 1;
            }
        } else if (blocked) {
            passed += quantity;
        }
    }
    m_passed = passed;
    return result;
    }
    return 0;
}

int CJobTable::checkForRevoc(CGRPMJobList &changed)
{
    CHBTrace trace(&jobTableInfo);
    int isRevoked = 0;
    int i;
    if (isIdle())
        return 0;
    if (m_available >= allocatedQuantity()) {
        int total = 0;
        int limit = 0;
        for (; m_jobs.count() > limit; limit++) {
            total += quantityOf(m_jobs.at(limit), 1);
            if ((unsigned)total > m_available)
                break;
        }
        if (m_jobs.count() == limit) {
            trace.error(endOfTableText);
            return 0;
        }
        int end = limit - 1;
        unsigned possible;
        possible = m_available - allocatedQuantity();
        for (i = m_jobs.count() - 1; i != end; i--) {
            if (m_jobs.at(i)->isAllocated())
                possible += quantityOf(m_jobs.at(i), 1);
        }
        if (m_available < allocatedQuantity())
            hbAssertFailed(786, jobTableFile);
        unsigned free = m_available - allocatedQuantity();
        int isBlocked = 0;
        int j = 0;
        i = m_jobs.count() - 1;
        for (; m_jobs.count() != j; j++) {
            if (j == limit && m_shadowMode != 2)
                isBlocked = 1;
            int isAllocated = m_jobs.at(j)->isAllocated();
            if (!isAllocated) {
                unsigned quantity = quantityOf(m_jobs.at(j), 1);
                if (isBlocked)
                    continue;
                if (quantity <= possible) {
                    isRevoked = 1;
                    while (free < quantity) {
                        free += doRevoc(i, changed, &isRevoked, m_revokeMode == 1);
                        i--;
                        if (i == -1)
                            hbAssertFailed(817, jobTableFile);
                    }
                    possible -= quantity;
                    free -= quantity;
                }
            }
        }
    }
    for (int i = 0; m_jobs.count() > i;) {
        int index = i;
        if (m_jobs.at(i)->state() == 1) {
            int position = i;
            if (m_jobs.at(index)->isWaitable())
                i++;
            if (changed.indexOf((CGRPMJob *)m_jobs.at(index)) == -1)
                changed.push((CGRPMJob *)m_jobs.at(index));
            doSetJobState(position, m_jobs.at(index)->isWaitable() ? 2 : 0);
        } else
            i++;
    }
    return isRevoked;
}

int CJobTable::setTotAvailQuant(unsigned quantity, CGRPMJobList &changed)
{
    CHBTrace trace(&jobTableInfo);
    trace.info(quantityText, this, m_available, quantity);
    int result = 0;
    unsigned oldQuantity = m_available;
    if (oldQuantity != quantity) {
        m_available = quantity;
        m_reserved = 0;
        m_revoking = 0;
        m_passed = 0;
        int blocked = 0;
        for (int i = 0; i < m_jobs.count(); i++) {
            CGRPMJob *job = m_jobs.at(i);
            unsigned required = quantityOf(job, 1);
            int state = job->state();
            if (job->isAllocated()) {
                m_reserved += required;
                if (blocked)
                    m_passed += required;
            } else {
                blocked = 1;
            }
            if (state == 7)
                m_revoking += required;
        }
        if (quantity > oldQuantity)
            result = checkForReserv(changed);
        if (quantity < allocatedQuantity()) {
            unsigned allocated = allocatedQuantity();
            int last;
            for (last = m_jobs.count() - 1; last != -1; last--) {
                allocated -= doRevoc(last, changed, &result, m_revokeMode == 1);
                if (allocated <= quantity)
                    break;
            }
            if (last == -1)
                hbAssertFailed(689, jobTableFile);
        }
    }
    return result;
}

int CJobTable::checkAfterIns(int index, CGRPMJobList &changed)
{
    CHBTrace trace(&jobTableInfo);
    trace.info(insertedText, totalQuantity(), m_available);
    int result = 0;
    bool conflict = false;
    int single = m_available == 0xffff || m_available == 1;
    if (single) {
        for (int i = 0; i < m_jobs.count() && !conflict; i++) {
            if (invalidApplication == m_jobs.at(i)->application()) {
                conflict = true;
                trace.warning(ownedText);
                doSetJobState(index, 0);
            }
        }
    }
    if (!conflict) {
        result = 1;
        if (totalQuantity() > m_available) {
            trace.warning(conflictText, totalQuantity(), m_available);
            if (checkForRevoc(changed))
                checkForReserv(changed);
        } else {
            doSetJobState(index, 3);
            if (changed.indexOf((CGRPMJob *)m_jobs.at(index)) == -1)
                changed.push((CGRPMJob *)m_jobs.at(index));
        }
    }
    return result;
}
