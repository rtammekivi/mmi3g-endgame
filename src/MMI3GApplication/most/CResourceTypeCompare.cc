/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBCentralResourceManager.h"

int CResourceTypeCompare::operator()(const unsigned short &left, const unsigned short &right) const
{
    if (left > right)
        return -1;
    return left < right;
}
