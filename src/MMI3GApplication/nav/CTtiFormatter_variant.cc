/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fno-regmove -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CCrossingEntryC1ERK12SSegmentPart=0x0828aef4 */
#pragma interface

#include "segmentPosition.h"

struct STtiAnswer {
    int m_0[3];
    SSegmentPart m_part;
};

class CCrossingEntry {
public:
    CCrossingEntry(const SSegmentPart &part);
    int roadClass() const __asm__("FUN_08289a96");

private:
    SSegmentPart m_part;
};

int querySegment(int id, int direction, STtiAnswer *answer) __asm__("FUN_0829bd80");

class CTtiFormatter {
public:
    int readVariant(int textId, char *variant) __asm__("FUN_08289db8");
};

int CTtiFormatter::readVariant(int textId, char *variant)
{
    STtiAnswer answer;
    if (textId) {
        if (!querySegment(textId, 0, &answer)) {
            CCrossingEntry entry(answer.m_part);
            variant[0] = entry.roadClass() + '0';
            variant[1] = 0;
            return 1;
        }
    }
    return 0;
}
