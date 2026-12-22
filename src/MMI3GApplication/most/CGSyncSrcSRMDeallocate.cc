/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSyncSrcSRM.h"

extern const char deallocatedUsedText[] __asm__("d_0997dd30");
extern const char unexpectedText[] __asm__("d_0997dd78");
extern const char reallocText[] __asm__("d_0997ddc0");
extern const char obsoleteText[] __asm__("d_0997de00");
extern const char notFoundText[] __asm__("d_0997de34");

unsigned long long sourceKey(unsigned char block, int instance, int address, unsigned char source) __asm__("FUN_0903396c");
int allocateSource(CSyncAllocator *allocator, CSyncAllocatorClient *client, unsigned char source, int operation) __asm__("FUN_0903a25c");

void CGSyncSrcSRM::deallocateResult(int address, unsigned block, int instance, unsigned char source, int success)
{
    CHBTrace trace(&syncSourceInfo);
    int index = m_80.indexOf(sourceKey(block, instance, address, source));
    if (index != -1) {
        CSyncSource *entry = m_80.at(index).m_source;
        if (!entry->m_32)
            hbAssertFailed(1161, syncSourceFile);
        if (entry->m_28)
            hbAssertFailed(1162, syncSourceFile);
        CSyncJob *job = entry->m_32;
        if (job) {
            entry->m_32 = 0;
            entry->m_56 = 0;
            if (success) {
                entry->m_4.append((CSyncJob *)job);
                if (!entry->m_26)
                    entry->m_40.resize(0, 0);
                else
                    trace.info(deallocatedUsedText);
                deallocated(job, 0);
            } else {
                deallocated(job, 2);
            }
        } else {
            trace.warning(unexpectedText, address, source);
        }
        if (entry->m_28) {
            int count = entry->m_26;
            if (count) {
                trace.info(reallocText, count);
                if (entry->m_36->allocator())
                    allocateSource(entry->m_36->allocator(), this, entry->m_2, 2);
            } else {
                trace.info(obsoleteText);
                entry->m_28 = 0;
            }
        }
    } else {
        trace.info(notFoundText, address, source);
    }
}
