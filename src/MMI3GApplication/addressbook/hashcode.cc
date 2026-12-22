/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .rodata=0x096836f0 */
#include "CAddressbookCommand.h"

long long hashcode(const char *data, unsigned size, unsigned long long polynomial)
{
    long long hash = 0;
    for (unsigned i = 0; i < size; i++) {
        unsigned char byte = data[i];
        for (unsigned j = 0; j < 8; j++) {
            hash <<= 1;
            hash |= byte & 1;
            if (hash < 0)
                hash ^= polynomial;
            byte >>= 1;
        }
    }
    return hash & 0x7fffffffffffffffLL;
}
