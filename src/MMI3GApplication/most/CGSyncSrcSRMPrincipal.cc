/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSyncSrcSRM.h"

extern const char firstJobText[] __asm__("d_0997e744");
extern const char templateText[] __asm__("d_0997e784");
extern const char subJobsText[] __asm__("d_0997e7cc");
extern const char testingText[] __asm__("d_0997e80c");
extern const char existingText[] __asm__("d_0997e848");
extern const char noSubJobText[] __asm__("d_0997e898");
extern const char noJobTableText[] __asm__("d_0997e8d0");

CSyncJob *CGSyncSrcSRM::getPrincipalForSubJob(CSyncJob *job, CSyncSourceResourceDescriptor *resource)
{
    CHBTrace trace(&syncSourceInfo);
    CSyncJob *principal = 0;
    int valid = job != 0 && resource != 0;
    if (valid) {
        unsigned long long key = job->source()->key();
        int index = m_80.indexOf(key);
        if (index != -1) {
            CSyncJobList &sourceJobs = m_80.at(index).m_source->m_4;
            if (sourceJobs.isEmpty()) {
                trace.info(firstJobText, job->id());
            } else {
                CSyncJob *existing = sourceJobs.at(0);
                trace.info(templateText, existing->id());
                CSyncJobList &jobs = existing->jobs();
                trace.info(subJobsText, existing->id(), jobs.count());
                int i;
                for (i = 0; i < jobs.count(); i++) {
                    CSyncJob *subJob = jobs.at(i);
                    trace.info(testingText, subJob->id());
                    if (resource->matches(subJob->source()))
                        break;
                }
                if (i != jobs.count()) {
                    principal = jobs.at(i)->principal();
                    int existingId = jobs.at(i)->principal()->id();
                    trace.info(existingText, job->id(), existingId);
                } else {
                    trace.warning(noSubJobText);
                }
            }
        } else {
            trace.warning(noJobTableText);
        }
    }
    return principal;
}
