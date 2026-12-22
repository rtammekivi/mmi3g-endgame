/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN12CSyncJobListC1ERKS_=0x09037284 _ZN12CSyncJobListD1Ev=0x0805f374 _ZN12CChannelListC1ERKS_=0x08085a24 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGSyncSinkSRM.h"

extern const char tooManyText[] __asm__("d_0997f500");
extern const char disconnectText[] __asm__("d_0997f544");
extern const char postponeText[] __asm__("d_0997f574");
extern const char disconnectedText[] __asm__("d_0997f5b0");
extern const char alreadyText[] __asm__("d_0997f5e8");
extern const char tooManyRequestsText[] __asm__("d_0997f62c");
extern const char postponeAllocText[] __asm__("d_0997f664");
extern const char notVerifiedText[] __asm__("d_0997f6a0");
extern const char notReadyText[] __asm__("d_0997f6e0");
extern const char noKeyText[] __asm__("d_0997f70c");
extern const char subJobsText[] __asm__("d_0997f73c");

void CGSyncSinkSRM::deallocate(CSyncSinkJob *job)
{
    CHBTrace trace(&syncSinkInfo);
    if (job) {
        CSyncJobList jobs(job->jobs());
        if (jobs.count() > 1) {
            trace.error(tooManyText);
        } else {
            if (job->sink()->state() != 1)
                hbAssertFailed(444, syncSinkFile);
            CSyncSinkResourceDescriptor *source = job->source();
            unsigned short address;
            unsigned char number;
            splitSinkKey(source->key(), address, number);
            int index = m_64.indexOf(source->key());
            if (index != -1) {
                CSyncDevice *device = m_64.at(index).m_sink->m_20;
                if (device->isConnected()) {
                    if (!device->isPending()) {
                        m_64.at(index).m_sink->m_16 = job;
                        trace.info(disconnectText, source->key());
                        device->disconnect((CSyncAllocatorClient *)(CSyncConnectorClient *)this, number);
                    } else {
                        trace.info(postponeText, job->id());
                        queueJob(pendingJobs((CSyncSourceResourceDescriptor *)job->source()), (CSyncJob *)job);
                        allocated((CSyncJob *)job, 4);
                    }
                } else {
                    trace.info(disconnectedText, source->key());
                    deallocated((CSyncJob *)job, 0);
                    m_64.at(index).m_sink->m_4 = 0;
                }
            } else {
                trace.error(alreadyText, job->id(), source->key());
                deallocated((CSyncJob *)job, 2);
            }
        }
    }
}

void CGSyncSinkSRM::allocate(CSyncSinkJob *job)
{
    CHBTrace trace(&syncSinkInfo);
    if (job) {
        CSyncJobList jobs(job->jobs());
        if (jobs.count() > 1) {
            trace.error(tooManyRequestsText);
        } else {
            CSyncJob *subJob = jobs.at(0);
            if (subJob->state() == 6) {
                if (job->source()->state() != 1)
                    hbAssertFailed(317, syncSinkFile);
                CSyncSinkResourceDescriptor *source = job->source();
                if (job->sink()->state() != 1)
                    hbAssertFailed(323, syncSinkFile);
                CSyncSinkChannels *sink = job->sink();
                if (subJob->sink()->state() != 0x8000)
                    hbAssertFailed(329, syncSinkFile);
                CSyncSink *subSink = subJob->sink();
                unsigned short address;
                unsigned char number;
                splitSinkKey(source->key(), address, number);
                const CChannelList &channels = subSink->channels();
                int count = channels.count();
                unsigned char *buffer = new unsigned char[count];
                for (int i = 0; i < count; i++)
                    buffer[i] = channels[i];
                int index = m_64.indexOf(source->key());
                if (index != -1) {
                    CSyncDevice *device = m_64.at(index).m_sink->m_20;
                    if (device->isReady()) {
                        if (device->isVerifiedSink(number)) {
                            if (!device->isPending()) {
                                m_64.at(index).m_sink->m_12 = job;
                                device->connect((CSyncAllocatorClient *)(CSyncConnectorClient *)this, number, subSink->delay(), buffer, count);
                                if (m_64.at(index).m_sink->m_4)
                                    hbAssertFailed(369, syncSinkFile);
                                m_64.at(index).m_sink->m_4 = job;
                            } else {
                                trace.info(postponeAllocText, job ? job->id() : 0);
                                queueJob(pendingJobs((CSyncSourceResourceDescriptor *)job->source()), (CSyncJob *)job);
                                allocated((CSyncJob *)job, 4);
                            }
                        } else {
                            trace.info(notVerifiedText, number, job ? job->id() : 0);
                            allocated((CSyncJob *)job, 2);
                        }
                    } else {
                        trace.warning(notReadyText, number);
                        allocated((CSyncJob *)job, 2);
                    }
                } else {
                    trace.warning(noKeyText);
                    allocated((CSyncJob *)job, 2);
                }
                sink->setChannels(channels);
                sink->setDelay(subSink->delay());
                delete[] buffer;
            } else {
                trace.error(subJobsText);
                allocated((CSyncJob *)job, 2);
            }
        }
    }
}
