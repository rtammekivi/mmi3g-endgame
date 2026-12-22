/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN15CSyncSubRequestC1Ei=0x09036c08 _ZN11CSyncSourceC1Ev=0x09033e44 _ZN11CSyncSourceD1Ev=0x09033df8 */
#include "CGSyncSrcSRM.h"

extern const char calledText[] __asm__("d_0997e90c");
extern const char typeText[] __asm__("d_0997e93c");
extern const char channelsText[] __asm__("d_0997e97c");
extern const char noTableText[] __asm__("d_0997e9b4");
extern const char noBlockText[] __asm__("d_0997e9dc");
extern const char wrongSourceText[] __asm__("d_0997ea14");
extern const char addedText[] __asm__("d_0997ea54");
extern const char returningText[] __asm__("d_0997ea90");

int CGSyncSrcSRM::determineSubRequests(CSyncJob *job, CSyncSubRequestList &requests)
{
    CHBTrace trace(&syncSourceInfo);
    if (job) {
        trace.info(calledText, job->id());
        if (job->source()->state() != 0x8000)
            hbAssertFailed(113, syncSourceFile);
        CSyncSourceResourceDescriptor *source = job->source();
        if (m_112->find((unsigned short)(source->key() >> 16))) {
            int type = descriptorState(source);
            CSyncSubRequest *request = new CSyncSubRequest(type);
            trace.info(typeText, request->type(), source->invalid());
            request->setWidth(0);
            int index = m_80.indexOf(source->key());
            if (index != -1) {
                CSyncSource *entry = m_80.at(index).m_source;
                request->setWidth(entry->m_24);
                trace.info(channelsText, job->id(), entry->m_24);
            } else {
                trace.warning(noTableText);
            }
            requests.push((CSyncSubRequest *)request);
            return 1;
        }
    }
    return 0;
}

CSyncJobTable *CGSyncSrcSRM::jobTable(CSyncSourceResourceDescriptor *source)
{
    CHBTrace trace(&syncSourceInfo);
    CSyncJobTable *jobs = 0;
    if (source->state() != 0x8000)
        hbAssertFailed(311, syncSourceFile);
    int index = m_80.indexOf(source->key());
    if (index == -1) {
        unsigned short address = source->address();
        int number = source->source();
        CSyncDevice *device = m_112->find(address);
        if (!device) {
            trace.warning(noBlockText, address);
            return 0;
        }
        CSyncSource *entry = new CSyncSource;
        entry->m_0 = address;
        entry->m_2 = number;
        entry->m_20 = 0;
        entry->m_26 = 0;
        entry->m_28 = 0;
        entry->m_32 = 0;
        entry->m_36 = device;
        entry->m_56 = 0;
        if (entry->m_36) {
            if (entry->m_36->isReady()) {
                if (entry->m_36->isVerified(number)) {
                    jobs = allocateJobs(0xffff, m_36, m_40, m_44);
                    entry->m_24 = entry->m_36->quantity(number);
                } else {
                    trace.warning(wrongSourceText);
                    delete entry;
                    return 0;
                }
            } else {
                jobs = allocateJobs(0, m_36, m_40, m_44);
                entry->m_24 = 0;
            }
        }
        entry->m_20 = jobs;
        trace.info(addedText, address, number);
        if (!m_80.insert(source->key(), entry))
            hbAssertFailed(387, syncSourceFile);
    } else {
        jobs = m_80.at(index).m_source->m_20;
    }
    trace.info(returningText, (unsigned)source->key());
    return jobs;
}
