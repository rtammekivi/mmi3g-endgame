/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CPatternRefC1ERKS_=0x08e6153c */
#include "CConstituentNode.h"

CPatternRef::CPatternRef(const CPatternRef &other) : m_pattern(other.m_pattern)
{
    if (m_pattern)
        m_pattern->addReference();
}
