/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGNamingText.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

void CGNamingText::copy(const CGNamingText &other)
{
    unsigned *to = data();
    const unsigned *from = other.text();
    if ((to && from) != 0) {
        unsigned length = capacity() - 1;
        if (other.m_length < length)
            length = other.m_length;
        to[length] = 0;
        memcpy(to, from, length * sizeof(unsigned));
        m_length = length;
    }
}
