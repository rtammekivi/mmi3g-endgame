/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlDomainListC1ERKS_=0x08615634 _ZN11CSwdlDomainC1ERK9CHBStringS2_S2_S2_S2_S2_S2_ii=0x08640f04 _ZN11CSwdlDomainC1ERKS_=0x0860ce0c _Znaj=0x0807e760 */
#include "CSWDLDevCtrlSelection.h"



void *operator new[](unsigned size) throw();

static inline CSwdlDomain *allocateDomains(int count)
{
    return count ? new CSwdlDomain[count] : 0;
}

CSwdlDomainList::CSwdlDomainList(const CSwdlDomainList &list)
    : m_count(list.m_count), m_capacity(list.m_capacity), m_data(allocateDomains(list.m_capacity)),
      m_default(list.m_default)
{
    if (m_count)
        copyDomains(m_data, list.m_data, m_count);
}
