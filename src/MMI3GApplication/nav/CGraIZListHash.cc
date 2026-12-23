/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __udivsi3_i4=0x0804a33c */
#include "CGraIZLists.h"

unsigned int CGraIZVectorList::hash(unsigned int id) const
{
    return id % m_buckets;
}

unsigned int CGraIZPointList::hash(int x, int y, int layer) const
{
    return (unsigned int)(x + y + layer) % m_buckets;
}
