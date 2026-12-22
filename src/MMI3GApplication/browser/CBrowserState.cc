/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CBrowserStateBaseC2Ev=0x08f66236 _ZN17CBrowserRangePairC1Ev=0x08f6f34c _ZN16CBrowserCountersC1Ev=0x08f66200 _ZN13CBrowserStateC1Ev=0x08f663c4 _ZN13CBrowserStateC1ERKS_=0x08f66750 */
#include "CBrowserState.h"

CBrowserState::CBrowserState()
    : m_216(0), m_220(0), m_228(0), m_232(CBrowserEnumA_0), m_240(CBrowserEnumB_0), m_244(0),
      m_252(CBrowserEnumC_1), m_260(1), m_264(0), m_268(0), m_272(0), m_276(1), m_280(1),
      m_284(20000), m_324(20000), m_328(20000), m_332(0), m_336(0), m_340(0), m_348(0), m_352(0),
      m_356(0), m_360(0), m_364(0), m_368(0), m_372(0), m_380(0), m_384(0), m_388(0), m_396(1),
      m_400(0), m_404(0), m_408(CBrowserEnumD_0), m_412(15), m_416(50), m_424(0), m_428(1), m_432(0),
      m_436(0), m_452(0)
{
}

CBrowserState::CBrowserState(const CBrowserState &other) : CBrowserStateBase()
{
    *this = other;
}
