/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSyncSinkSRM.h"

extern const char resetText[] __asm__("d_0997f288");
extern const char resetTableText[] __asm__("d_0997f2b4");
extern const char quantityText[] __asm__("d_0997f2ec");
extern const char newQuantityText[] __asm__("d_0997f318");
extern const char notVerifiedText[] __asm__("d_0997f368");

unsigned jobCount(CSyncJobTable *jobs) __asm__("FUN_09043b86");

void CGSyncSinkSRM::handleReset(unsigned address)
{
    CHBTrace trace(&syncSinkInfo);
    trace.info(resetText, address);
    for (int i = 0; i < m_64.count(); i++) {
        CSyncSinkState *sink = m_64.at(i).m_sink;
        if (sink->m_0 == address) {
            if (jobCount(sink->m_8)) {
                resetJobs(sink->m_8, 0);
                trace.info(resetTableText, sink->m_0);
            }
        }
    }
}

void CGSyncSinkSRM::handleQD(unsigned address)
{
    CHBTrace trace(&syncSinkInfo);
    trace.info(quantityText, address);
    for (int i = 0; i < m_64.count(); i++) {
        CSyncSinkState *sink = m_64.at(i).m_sink;
        if (sink->m_0 == address) {
            if (!sink->m_20) {
                sink->m_20 = m_92->find(address);
                if (!sink->m_20)
                    hbAssertFailed(536, syncSinkFile);
                if (!sink->m_20)
                    return;
            }
            if (sink->m_20->isVerifiedSink(sink->m_2)) {
                trace.info(newQuantityText, address, sink->m_2, jobCount(sink->m_8));
                resetJobs(sink->m_8, 1);
            } else {
                trace.warning(notVerifiedText, sink->m_2, address);
                if (sink->m_4)
                    failJob((CSyncJob *)sink->m_4, 2);
            }
        }
    }
}
