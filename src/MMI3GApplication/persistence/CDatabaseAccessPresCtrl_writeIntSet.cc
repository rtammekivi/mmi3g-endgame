/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CPersistenceIntArrayC1ERKS_=0x0831b288 _ZN20CPersistenceIntArrayD1Ev=0x080728e0 _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN36CDatabaseAccessRequestWriteIntSetJobC1EP23CDatabaseAccessPresCtrlixi20CPersistenceIntArray=0x08902f80 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo tiRequestWriteIntSet __asm__("d_09d03374");
extern const char sRequestWriteIntSet[] __asm__("s_096bb850");

void CDatabaseAccessPresCtrl::requestWriteIntSet(const int &nameSpace, const long long &key, const int &count,
                                              const CPersistenceIntArray &data)
{
    CHBTrace trace(&tiRequestWriteIntSet);
    if (trace.isEnabled(64))
        trace.debug(sRequestWriteIntSet, nameSpace, key, count, data.size());
    if (count > data.size()) {
        m_stub->responseWriteIntSet(nameSpace, key, 7);
    } else {
        CDatabaseAccessRequestWriteIntSetJob *job =
            new CDatabaseAccessRequestWriteIntSetJob(this, nameSpace, key, count, data);
        if (job)
            m_lastJob = m_jobs.append(job);
        else
            m_stub->responseWriteIntSet(nameSpace, key, 2);
    }
}
