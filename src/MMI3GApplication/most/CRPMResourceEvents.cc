/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CRPMEventC2Ev=0x0904cd4c _ZTV19CRPMRequestResource=0x099850ac _ZTV19CRPMReleaseResource=0x09985188 _ZN19CRPMRequestResourceC1EP8CGRPMJobi=0x0904c5a8 _ZN19CRPMReleaseResourceC1EP8CGRPMJobii=0x0904c834 */
#include "CRPMEvent.h"

extern const CHBTraceInfo requestResourceInfo __asm__("d_09d7db78");
extern const CHBTraceInfo releaseResourceInfo __asm__("d_09d7db8c");
extern const unsigned short invalidApplication __asm__("d_099828ec");
extern const char requestJobNullText[] __asm__("d_099850c0");
extern const char releaseJobNullText[] __asm__("d_09985220");

CRPMRequestResource::CRPMRequestResource(CGRPMJob *job, int priority)
{
    CHBTrace trace(&requestResourceInfo);
    setPriority(priority);
    setType(RPM_REQUEST_RESOURCE);
    if (job) {
        setApplication(job->application());
        setJobId(job->id());
    } else {
        setApplication(invalidApplication);
        trace.error(requestJobNullText);
    }
}

CRPMReleaseResource::CRPMReleaseResource(CGRPMJob *job, int wait, int priority)
    : m_wait(wait)
{
    CHBTrace trace(&releaseResourceInfo);
    setType(RPM_RELEASE_RESOURCE);
    setPriority(priority);
    if (job) {
        setPriority(priority);
        setApplication(job->application());
        setType(RPM_RELEASE_RESOURCE);
        setJobId(job->id());
    } else {
        setApplication(invalidApplication);
        trace.error(releaseJobNullText);
    }
}
