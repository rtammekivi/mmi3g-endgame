/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 */
#include "CHRINode.h"
#include "CGrmNodeInfo.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
void setPosition(SNavPosition *position, int longitude, int latitude) __asm__("FUN_0820838c");

struct STourSummary {
    int m_0;
    unsigned m_destinationCount;
    int m_length;
    int m_x;
    int m_y;
    int m_category;
    int m_season;
    int m_duration;
};

void CHRIGuidedTour::readInfo(const void *selection, CGrmNodeInfo *info)
{
    if (!m_source)
        return;
    STourSummary summary;
    memcpy(&summary, m_source->summary(), sizeof summary);
    if (isSelected(selection, 150)) {
        info->m_5812[0] = summary.m_length;
        info->m_options.set(150);
    }
    if (isSelected(selection, 151)) {
        info->m_5812[1] = summary.m_duration;
        info->m_options.set(151);
    }
    if (isSelected(selection, 142)) {
        SNavPosition position;
        convertCoordinates(3, summary.m_x, summary.m_y, 5, &position.m_longitude, &position.m_latitude);
        setPosition(&info->m_destination, position.m_longitude, position.m_latitude);
        info->m_options.set(142);
    }
    if (isSelected(selection, 153)) {
        info->m_5812[2] = summary.m_category;
        info->m_options.set(153);
    }
    if (isSelected(selection, 152)) {
        info->m_5812[3] = summary.m_season;
        info->m_options.set(152);
    }
    if (isSelected(selection, 45)) {
        int hasSeveral = summary.m_destinationCount > 1;
        info->m_tourKind = 129 + hasSeveral;
        info->m_options.set(45);
    }
    if (isSelected(selection, 6)) {
        m_source->readText(&info->m_text);
        info->m_options.set(6);
    }
}
