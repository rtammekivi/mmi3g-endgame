/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 memset=0x0804b7cc _ZN12CSyncJobListD1Ev=0x0805f374 _ZN18CSyncSourceRequestC1Ev=0x09033888 */
#include "CGSyncSinkSRM.h"

extern const char notInitializedText[] __asm__("d_0997f3ac");
extern const char noBlockText[] __asm__("d_0997f768");
extern const char wrongSinkText[] __asm__("d_0997f7a4");
extern const char insertText[] __asm__("d_0997f7e4");

int CGSyncSinkSRM::determineSubRequests(CSyncSinkJob *job, CSyncSourceRequestList &requests)
{
    CHBTrace trace(&syncSinkInfo);
    if (job) {
        if (job->source()->state() != 1)
            hbAssertFailed(111, syncSinkFile);
        CSyncSinkResourceDescriptor *source = job->source();
        unsigned short sinkAddress;
        unsigned char sinkNumber;
        unsigned short sourceAddress;
        unsigned char sourceNumber;
        splitSinkKey(source->key(), sinkAddress, sinkNumber);
        splitSinkKey(source->sourceKey(), sourceAddress, sourceNumber);
        CSyncDevice *sourceDevice = m_92->find(sourceAddress);
        CSyncDevice *sinkDevice = m_92->find(sinkAddress);
        CSyncSourceRequest *request = new CSyncSourceRequest;
        unsigned char block = blockOf(sourceDevice);
        int instance = instanceOf(sourceDevice);
        if (block != (unsigned char)blockOf(sinkDevice))
            block = 2;
        request->setKey(makeDeviceKey(block, instance, source->sourceKey()));
        if (sinkDevice && sinkDevice->isConnected() && sourceDevice && sourceDevice->isConnected()) {
            request->setInternal(sourceDevice->isInternal() && sinkDevice->isInternal());
            requests.push((CSyncSourceRequest *)request);
            return 1;
        }
        trace.warning(notInitializedText, sinkDevice, sinkDevice ? sinkDevice->isConnected() : 0, sourceDevice, sourceDevice ? sourceDevice->isConnected() : 0);
        delete request;
        return -1;
    }
    return 0;
}

CSyncJobTable *CGSyncSinkSRM::jobTable(CSyncSinkResourceDescriptor *source)
{
    CHBTrace trace(&syncSinkInfo);
    CSyncJobTable *jobs = 0;
    if (source->state() != 1)
        hbAssertFailed(193, syncSinkFile);
    unsigned short sinkAddress;
    unsigned char sinkNumber;
    unsigned short sourceAddress;
    unsigned char sourceNumber;
    splitSinkKey(source->key(), sinkAddress, sinkNumber);
    splitSinkKey(source->sourceKey(), sourceAddress, sourceNumber);
    int index = m_64.indexOf(source->key());
    if (index == -1) {
        CSyncDevice *device = m_92->find(sinkAddress);
        if (!device) {
            trace.warning(noBlockText, sinkAddress);
            return 0;
        }
        CSyncSinkState *entry = new CSyncSinkState();
        entry->m_0 = sinkAddress;
        entry->m_2 = sinkNumber;
        entry->m_8 = 0;
        entry->m_4 = 0;
        entry->m_12 = 0;
        entry->m_16 = 0;
        entry->m_20 = device;
        if (entry->m_20) {
            if (entry->m_20->isReady()) {
                if (entry->m_20->isVerifiedSink(sinkNumber)) {
                    jobs = allocateJobs(1, m_36, m_40, m_44);
                } else {
                    trace.warning(wrongSinkText);
                    delete entry;
                    return 0;
                }
            } else {
                jobs = allocateJobs(0, m_36, m_40, m_44);
            }
        }
        entry->m_8 = jobs;
        if (m_64.insert(source->key(), entry) != 1)
            trace.error(insertText);
    } else {
        jobs = m_64.at(index).m_sink->m_8;
    }
    return jobs;
}

CSyncSinkJob *CGSyncSinkSRM::findJob(CSyncSinkResourceDescriptor *source, int kind)
{
    CSyncSinkJob *found = 0;
    int index = m_64.indexOf(source->key());
    if (index != -1) {
        CSyncSinkJobTable *table = (CSyncSinkJobTable *)m_64.at(index).m_sink->m_8;
        if (table) {
            CSyncJobList jobs = table->jobs();
            for (int i = 0; i < jobs.count() && !found; i++) {
                CSyncSinkJob *job = (CSyncSinkJob *)jobs.at(i);
                if (job) {
                    CSyncSinkResourceDescriptor *other = job->source();
                    if (other && other->sourceKey() == source->sourceKey()) {
                        if (job->kind() == kind)
                            found = job;
                    }
                }
            }
        }
    }
    return found;
}
