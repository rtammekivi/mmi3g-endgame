/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZdaPv=0x0807e79c _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c _ZN9CTypeNodeC2Ev=0x08e735c0 _ZN9CTypeNodeD2Ev=0x08e735e8 _ZN8CSetHeadC2Ev=0x08e6693c _ZN12CPatternHeadD2Ev=0x08e77aa4 _ZTV9CCsetType=0x0986e168 _ZTV8CPatType=0x0986dec8 _ZN8CPatTypeD2Ev=0x08e67a3c _ZN8CPatTypeC1EP8CPatternRK15CPatternSpecRef=0x08e699b8 _ZN8CPatTypeD0Ev=0x08e67960 _ZdlPv=0x0807e414 _ZN13CPatternTableC1EPv=0x08e77d60 _ZN12CPatternTextC1Ev=0x08e66ed0 _ZN9CCsetTypeC1ERK9CSetValueS2_=0x08e6b1ec _ZN9CCsetTypeC2ERK7CSetRefS2_=0x08e6b4d8 _ZN9CCsetTypeC2ERK7CSetRefRK8CPathRef=0x08e6b6fc _ZN12CSetElementsC1Ei=0x08e6accc _ZN14CPatternStatesD1Ev=0x08e67920 _ZN12CPatternRowsD1Ev=0x08e677f8 _ZN12CPatternTextD1Ev=0x08e674c0 _ZN13CPatternTableD1Ev=0x08e77ce4 _ZN14CPatternSourceD1Ev=0x08e6697c */
#include "CUnifiableTypes.h"

extern int isPatternEmpty __asm__("d_09a5b224");
extern int isSetEmpty __asm__("d_09d11514");

CFeatureRef intersectPatterns(CPattern *pattern, const CPatternSpecRef &spec) __asm__("FUN_08e69ae0");
CFeatureRef intersectSets(const CSetValue &first, const CSetValue &second) __asm__("FUN_08e6b274");

CPatType::~CPatType()
{
    delete[] m_matches;
    while (--m_addedAmount != -1)
        m_source->m_nodes.removeLast();
}

CFeatureRef intersectPatterns(CPattern *pattern, const CPatternSpecRef &spec)
{
    CFeatureRef type((CFeatureNode *)(CFufNode *)new CPatType(pattern, spec));
    if (isPatternEmpty)
        return CFeatureRef(0);
    return type;
}

CFeatureRef intersectSets(const CSetValue &first, const CSetValue &second)
{
    CFeatureRef type((CFeatureNode *)(CFufNode *)new CCsetType(first, second));
    if (isSetEmpty)
        return CFeatureRef(0);
    return type;
}

CCsetType::CCsetType(const CSetRef &first, const CSetRef &second) : m_elements(0), m_pattern(first.m_type->m_pattern)
{
    isSetEmpty = 0;
    if (!merge(first.m_type, second.m_type))
        isSetEmpty = 1;
}

CCsetType::CCsetType(const CSetRef &first, const CPathRef &second) : m_elements(0), m_pattern(first.m_type->m_pattern)
{
    isSetEmpty = 0;
    if (!merge(first.m_type, second.m_type))
        isSetEmpty = 1;
}
