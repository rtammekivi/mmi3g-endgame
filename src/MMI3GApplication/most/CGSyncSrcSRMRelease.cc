/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CGSyncSrcSRM.h"

extern const char jobText[] __asm__("d_0997e214");
extern const char sendText[] __asm__("d_0997e238");
extern const char removeText[] __asm__("d_0997e280");
extern const char postponeAgainText[] __asm__("d_0997e2d4");
extern const char invalidatedText[] __asm__("d_0997e32c");
extern const char labelText[] __asm__("d_0997e378");
extern const char decrementText[] __asm__("d_0997e3a4");
extern const char postponeText[] __asm__("d_0997e3d8");
extern const char noChannelsText[] __asm__("d_0997e42c");
extern const char postponePendingText[] __asm__("d_0997e498");
extern const char successText[] __asm__("d_0997e500");
extern const char unusedText[] __asm__("d_0997e55c");
extern const char alreadyText[] __asm__("d_0997e5b4");
extern const char deallocateName[] __asm__("d_0997dbc0");

int deallocateSource(CSyncAllocator *allocator, CSyncAllocatorClient *client, unsigned source, int operation) __asm__("FUN_0903a5a0");
int deallocateExternalSource(CSyncAllocator *allocator, CSyncAllocatorClient *client, unsigned source, unsigned block, unsigned instance) __asm__("FUN_0903a8fc");
int deallocateMostSource(CSyncMostAllocator *allocator, CSyncAllocatorClient *client, unsigned source, unsigned block) __asm__("FUN_09039a50");

void CGSyncSrcSRM::deallocate(CSyncJob *job)
{
    CHBTrace trace(&syncSourceInfo);
    if (job) {
        trace.info(jobText, job->id());
        if (job->source()->state() != 0x8000)
            hbAssertFailed(706, syncSourceFile);
        CSyncSourceResourceDescriptor *source = job->source();
        unsigned long long key = source->key();
        int index = m_80.indexOf(key);
        if (index != -1) {
            CSyncSource *entry = m_80.at(index).m_source;
            if (entry->m_26 == 1) {
                if (entry->m_40.count() > 0) {
                    if (!entry->m_36->isLocked()) {
                        entry->m_32 = job;
                        if (entry->m_36->isConnected() && !entry->m_56) {
                            trace.info(sendText, (unsigned)key, entry->m_26);
                            if (entry->m_36->allocator()) {
                                if (m_152) {
                                    if (source->block() == 2)
                                        deallocateSource(entry->m_36->allocator(), this, source->source(), 2);
                                    else
                                        deallocateExternalSource(entry->m_36->allocator(), this, source->source(), source->block(), source->instance());
                                } else {
                                    deallocateSource(entry->m_36->allocator(), this, source->source(), source->block());
                                }
                            } else if (entry->m_36->mostAllocator()) {
                                deallocateMostSource(entry->m_36->mostAllocator(), this, source->source(), source->block());
                            }
                        } else {
                            trace.info(removeText, (unsigned)key, entry->m_26);
                            if (entry->m_40.count() > 0) {
                                if (m_48 > 1) {
                                    trace.info(postponeAgainText, job->id(), (unsigned)key, entry->m_26);
                                    entry->m_32 = 0;
                                    queueJob(pendingJobs(job->source()), job);
                                    deallocated(job, 4);
                                    return;
                                }
                                int released = 0;
                                if (entry->m_40.at(0) == 0xff) {
                                    trace.info(invalidatedText);
                                    entry->m_40.resize(0, 0);
                                    entry->m_4.append((CSyncJob *)job);
                                    entry->m_32 = (CSyncJob *)released;
                                    entry->m_56 = released;
                                    deallocated(job, 0);
                                } else {
                                    CMostPayload label;
                                    label.add(entry->m_40.at(0));
                                    trace.info(labelText, entry->m_40.at(0));
                                    if (m_116) {
                                        m_136.push((CSyncJob *)job);
                                        if (m_136.count() == 1)
                                            m_116->connect(this, deallocateName, label, CMostPayload());
                                    }
                                }
                            }
                        }
                        if (!entry->m_26)
                            hbAssertFailed(834, syncSourceFile);
                        if (!entry->m_26)
                            trace.error(decrementText);
                        entry->m_26--;
                    } else {
                        trace.info(postponeText, job->id(), (unsigned)key, entry->m_26);
                        queueJob(pendingJobs(job->source()), job);
                        deallocated(job, 4);
                    }
                } else {
                    if (!entry->m_28) {
                        trace.info(noChannelsText, job->id(), (unsigned)key, entry->m_26);
                        entry->m_56 = 0;
                        entry->m_4.append((CSyncJob *)job);
                        entry->m_26--;
                        deallocated(job, 0);
                    } else {
                        trace.info(postponePendingText, job->id(), (unsigned)key, entry->m_26);
                        queueJob(pendingJobs(job->source()), job);
                        deallocated(job, 4);
                    }
                }
            } else if (entry->m_26 > 1) {
                trace.info(successText, job->id(), (unsigned)key, entry->m_26);
                if (!entry->m_26)
                    hbAssertFailed(894, syncSourceFile);
                if (!entry->m_26)
                    trace.error(decrementText);
                deallocated(job, 0);
                entry->m_4.append((CSyncJob *)job);
                entry->m_26--;
            } else {
                trace.info(unusedText);
                if (entry->m_26)
                    hbAssertFailed(913, syncSourceFile);
                if (entry->m_28)
                    hbAssertFailed(914, syncSourceFile);
                if (entry->m_32)
                    hbAssertFailed(915, syncSourceFile);
                if (entry->m_56)
                    hbAssertFailed(916, syncSourceFile);
                entry->m_4.append((CSyncJob *)job);
                deallocated(job, 0);
            }
        } else {
            trace.warning(alreadyText, job->id(), (unsigned)key);
            deallocated(job, 2);
        }
    }
}
