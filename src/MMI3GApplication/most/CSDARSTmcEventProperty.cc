/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CMostField.h"

class CSDARSTmcEventProperty {
public:
    int markNotified() __asm__("FUN_081f8ddc");

private:
    int m_0[97];
    CMostIndexRange m_notified;
};

int CSDARSTmcEventProperty::markNotified()
{
    int isNew = 0;
    if (!m_notified.isMarked(0)) {
        m_notified.mark(0);
        isNew = 1;
    }
    return isNew;
}
