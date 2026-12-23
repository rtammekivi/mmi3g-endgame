/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
#include "CLwtPhonemeReader.h"

CLwtPhonemeItem *CLwtPhonemeItem::getNext()
{
    if (m_next)
        return (CLwtPhonemeItem *)((char *)this + m_next);
    return 0;
}
