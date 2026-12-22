/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: */
#include "CASWDLCrc.h"

void CASWDLCrc::update(unsigned value)
{
    update((unsigned char)(value >> 24));
    update((unsigned char)(value >> 16));
    update((unsigned char)(value >> 8));
    update((unsigned char)value);
}

void CASWDLCrc::update(unsigned long long value)
{
    update((unsigned)(value >> 32));
    update((unsigned)value);
}

void CASWDLCrc::update(const CSWString &text)
{
    for (unsigned i = 0; i < (unsigned)text.length(); ++i)
        update((unsigned char)text.at(i));
}

void CASWDLCrc::update(const unsigned char *data, unsigned size)
{
    for (unsigned i = 0; i < size; ++i)
        update(data[i]);
}
