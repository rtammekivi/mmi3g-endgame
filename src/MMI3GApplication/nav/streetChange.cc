/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"

struct SStreetRecord {
    int m_id;
    char m_4[240];
};

int readRecord(int street, SStreetRecord *record) __asm__("FUN_08296278");

int CRGRouteList::isStreetChange(const int *street, int index, int limit)
{
    SStreetRecord record;
    do {
        if (isEnd(index))
            break;
        if (readRecord(streetId(index++), &record) < 0)
            break;
        if (!record.m_id || record.m_id != *street)
            return 1;
    } while (index != limit);
    return 0;
}
