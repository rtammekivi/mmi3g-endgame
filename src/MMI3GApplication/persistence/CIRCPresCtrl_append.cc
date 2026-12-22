/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CPersistencePresCtrl.h"

void CIRCPresCtrl::appendLong(CPersistenceData &data, const int &value)
{
    unsigned short high = value >> 16;
    unsigned short low = value;
    appendWord(data, high);
    appendWord(data, low);
}
