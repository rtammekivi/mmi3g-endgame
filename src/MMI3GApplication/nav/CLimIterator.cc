/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimIteratorC1ERKS_=0x08efc3bc */
#pragma interface
#include "CLim.h"

CLimIterator CLimIterator::operator++(int)
{
    CLimIterator result(*this);
    m_4++;
    return result;
}
