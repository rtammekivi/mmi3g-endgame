/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CCrossingEntryC1ERK12SSegmentPart=0x0828aef4 */
#include "segmentPosition.h"

class CCrossingEntry {
public:
    CCrossingEntry(const SSegmentPart &part);
    int assign(const SSegmentPart &part) __asm__("FUN_0828af0c");

private:
    SSegmentPart m_part;
};

class CCrossingParts {
public:
    void clear() __asm__("FUN_0829baec");
    void append(const CCrossingEntry &entry) __asm__("FUN_082947ec");
};

typedef int (*CrossingFilter)(const CCrossingEntry *entry);

int readCrossingAt(int twid, int direction, SCrossing *crossing) __asm__("FUN_0829bb30");
int readCrossingRoads(int twid, int direction, CCrossingEntry *own, CCrossingParts *roads,
                      CrossingFilter isWanted) __asm__("FUN_0829bb60");

int readCrossingRoads(int twid, int direction, CCrossingEntry *own, CCrossingParts *roads, CrossingFilter isWanted)
{
    SCrossing crossing;
    roads->clear();
    if (isWanted && !readCrossingAt(twid, direction, &crossing)) {
        own->assign(crossing.m_part);
        for (short i = 0; i < crossing.m_count; i++) {
            if (crossing.m_parts[i].m_twid != twid) {
                CCrossingEntry entry(crossing.m_parts[i]);
                if (isWanted(&entry)) {
                    CCrossingEntry road(crossing.m_parts[i]);
                    roads->append(road);
                }
            }
        }
        return 0;
    }
    return -1;
}
