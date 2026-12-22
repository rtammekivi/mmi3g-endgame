/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CPersistenceStringArrayC1ERKS_=0x0806c508 _ZN23CPersistenceStringArrayD1Ev=0x0804d4b0 _ZN23CPersistenceStringArrayC1Ev=0x080642b0 _ZN9CHBStringD1Ev=0x08077774 _ZN39CDatabaseAccessRequestWriteStringSetJobC1EP23CDatabaseAccessPresCtrlixi23CPersistenceStringArray=0x08902ff0 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo tiRequestWriteStringSet __asm__("d_09d0335c");
extern const char sRequestWriteStringSet[] __asm__("s_096bb8f8");

void CDatabaseAccessPresCtrl::requestWriteStringSet(const int &nameSpace, const long long &key, const int &count,
                                              const CPersistenceStringArray &data)
{
    CHBTrace trace(&tiRequestWriteStringSet);
    if (trace.isEnabled(64))
        trace.debug(sRequestWriteStringSet, nameSpace, key, count, data.size());
    if (count > data.size()) {
        m_stub->responseWriteStringSet(nameSpace, key, 7);
    } else {
        CDatabaseAccessRequestWriteStringSetJob *job =
            new CDatabaseAccessRequestWriteStringSetJob(this, nameSpace, key, count, data);
        if (job)
            m_lastJob = m_jobs.append(job);
        else
            m_stub->responseWriteStringSet(nameSpace, key, 2);
    }
}
