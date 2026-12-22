/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CChannelListD1Ev=0x0808588c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CGSyncSrcSRM.h"

extern const char allocText[] __asm__("d_0997e5fc");
extern const char postponeText[] __asm__("d_0997e614");
extern const char alreadyText[] __asm__("d_0997e664");
extern const char pendingText[] __asm__("d_0997e69c");
extern const char notFoundText[] __asm__("d_0997e6e4");
extern const char subJobText[] __asm__("d_0997e70c");

int allocateSource(CSyncAllocator *allocator, CSyncAllocatorClient *client, unsigned source, int operation) __asm__("FUN_0903a25c");
int allocateExternalSource(CSyncAllocator *allocator, CSyncAllocatorClient *client, unsigned source, unsigned block, unsigned instance) __asm__("FUN_0903a410");
int allocateMostSource(CSyncMostAllocator *allocator, CSyncAllocatorClient *client, unsigned source, CMostPayload channels, unsigned block) __asm__("FUN_090398b8");

void CGSyncSrcSRM::allocate(CSyncJob *job)
{
    CHBTrace trace(&syncSourceInfo);
    trace.info(allocText);
    if (job) {
        CSyncJobList &jobs = job->jobs();
        if (jobs.count() != 1)
            hbAssertFailed(540, syncSourceFile);
        CSyncJob *subJob = jobs[0];
        if (subJob->state() == 6) {
            if (job->sink()->state() != 0x8000)
                hbAssertFailed(549, syncSourceFile);
            CSyncSourceResourceDescriptor *source = job->source();
            if (job->source()->state() != 0x8000)
                hbAssertFailed(555, syncSourceFile);
            CSyncSink *sink = job->sink();
            unsigned long long key = source->key();
            int index = m_80.indexOf(key);
            if (index != -1) {
                CSyncSource *entry = m_80.at(index).m_source;
                if (!entry->m_26) {
                    if (!entry->m_36->isLocked()) {
                        entry->m_28 = job;
                        entry->m_56 = 0;
                        if (entry->m_36->allocator()) {
                            if (m_152) {
                                if (source->block() == 2)
                                    allocateSource(entry->m_36->allocator(), this, source->source(), 2);
                                else
                                    allocateExternalSource(entry->m_36->allocator(), this, source->source(), source->block(), source->instance());
                            } else {
                                allocateSource(entry->m_36->allocator(), this, source->source(), source->block());
                            }
                        } else if (entry->m_36->mostAllocator()) {
                            const CChannelList &channels = ::allocatedChannels(subJob->sink());
                            CMostPayload payload;
                            for (int i = 0; i < channels.count(); i++)
                                payload.add((unsigned char)channels[i]);
                            allocateMostSource(entry->m_36->mostAllocator(), this, source->source(), payload, source->block());
                        }
                        entry->m_26++;
                        entry->m_4.push((CSyncJob *)job);
                    } else {
                        trace.info(postponeText, job->id(), (unsigned)key);
                        queueJob(pendingJobs(job->source()), job);
                        allocated(job, 4);
                    }
                } else {
                    trace.info(alreadyText, entry->m_26);
                    if (entry->m_40.count() > 0) {
                        sink->setChannels(entry->m_40);
                        allocated(job, 0);
                    } else {
                        trace.warning(pendingText);
                    }
                    entry->m_26++;
                    entry->m_4.push((CSyncJob *)job);
                }
            } else {
                trace.error(notFoundText);
                allocated(job, 2);
            }
        } else {
            trace.error(subJobText);
            allocated(job, 2);
        }
    }
}
