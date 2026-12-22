/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CPersistenceStringArrayC1ERKS_=0x0806c508 _ZN23CPersistenceStringArrayD1Ev=0x0804d4b0 _ZN23CPersistenceStringArrayC1Ev=0x080642b0 _ZN9CHBStringD1Ev=0x08077774 _ZN38CDatabaseAccessRequestReadStringSetJobC1EP23CDatabaseAccessPresCtrlixi=0x08902d30 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo tiRequestReadStringSet __asm__("d_09d03350");
extern const char sRequestReadStringSet[] __asm__("s_096bb7a4");

void CDatabaseAccessPresCtrl::requestReadStringSet(const int &nameSpace, const long long &key, const int &count)
{
    CHBTrace trace(&tiRequestReadStringSet);
    trace.info(sRequestReadStringSet, nameSpace, key, count);
    CDatabaseAccessRequestReadStringSetJob *job = new CDatabaseAccessRequestReadStringSetJob(this, nameSpace, key, count);
    if (job) {
        m_lastJob = m_jobs.append(job);
    } else {
        CPersistenceStringArray empty;
        m_stub->responseReadStringSet(nameSpace, key, empty, 2);
    }
}
