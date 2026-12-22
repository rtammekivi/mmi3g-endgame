/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CObjectPoolI13SDeviationJobLi8EE7acquireEv=0x081fd7fc _ZN11CObjectPoolI16SVicinityRequestLi2EE7acquireEv=0x081fe7a8 _ZN11CObjectPoolI15SVicinityResultLi2EE7acquireEv=0x081fe810 _ZN11CObjectPoolI12SSegmentListLi6EE7acquireEv=0x081ff1ec _ZN11CObjectPoolI14SSegmentResultLi6EE7acquireEv=0x081ff254 _ZN11CObjectPoolI13SDeviationJobLi8EE7releaseEPS0_=0x081fd868 _ZN11CObjectPoolI11SRouteEventLi8EE7acquireEv=0x081fd8d4 _ZN11CObjectPoolI15SMostStringListLi1EE7acquireEv=0x081fd994 _ZN11CObjectPoolI15SMostStringListLi1EE7releaseEPS0_=0x081fd9e4 _ZN11CObjectPoolI14SReorderResultLi1EE7acquireEv=0x081fe60c _ZN11CObjectPoolI16SVicinityRequestLi2EE7releaseEPS0_=0x081fe878 _ZN11CObjectPoolI15SVicinityResultLi2EE7releaseEPS0_=0x081fe8e4 */
#include "CObjectPool.h"

struct SDeviationJob {
    int m_0[1066];
};

struct SRouteEvent {
    int m_0[7];
};

struct SMostStringList {
    int m_0[1025];
};

struct SReorderResult {
    int m_0[1028];
};

struct SVicinityRequest {
    int m_0[520];
};

struct SVicinityResult {
    int m_0[1028];
};

struct SSegmentList {
    int m_0[1036];
};

struct SSegmentResult {
    int m_0[1035];
};

template int CObjectPool<SDeviationJob, 8>::release(SDeviationJob *object);
template SRouteEvent *CObjectPool<SRouteEvent, 8>::acquire();
template SMostStringList *CObjectPool<SMostStringList, 1>::acquire();
template int CObjectPool<SMostStringList, 1>::release(SMostStringList *object);
template SReorderResult *CObjectPool<SReorderResult, 1>::acquire();
template int CObjectPool<SVicinityRequest, 2>::release(SVicinityRequest *object);
template int CObjectPool<SVicinityResult, 2>::release(SVicinityResult *object);
template SDeviationJob *CObjectPool<SDeviationJob, 8>::acquire();
template SVicinityRequest *CObjectPool<SVicinityRequest, 2>::acquire();
template SVicinityResult *CObjectPool<SVicinityResult, 2>::acquire();
template SSegmentList *CObjectPool<SSegmentList, 6>::acquire();
template SSegmentResult *CObjectPool<SSegmentResult, 6>::acquire();
