/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CPersistenceIntArrayC1ERKS_=0x0831b288 _ZN20CPersistenceIntArrayD1Ev=0x080728e0 _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN35CDatabaseAccessRequestReadIntSetJobC1EP23CDatabaseAccessPresCtrlixi=0x08902c38 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo tiRequestReadIntSet __asm__("d_09d03368");
extern const char sRequestReadIntSet[] __asm__("s_096bb7fc");

void CDatabaseAccessPresCtrl::requestReadIntSet(const int &nameSpace, const long long &key, const int &count)
{
    CHBTrace trace(&tiRequestReadIntSet);
    trace.info(sRequestReadIntSet, nameSpace, key, count);
    CDatabaseAccessRequestReadIntSetJob *job = new CDatabaseAccessRequestReadIntSetJob(this, nameSpace, key, count);
    if (job) {
        m_lastJob = m_jobs.append(job);
    } else {
        CPersistenceIntArray empty;
        m_stub->responseReadIntSet(nameSpace, key, empty, 2);
    }
}
