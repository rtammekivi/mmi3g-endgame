/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CHRISegmentId.h"

class CHRIWay {
public:
    int isTripWay() const __asm__("FUN_08228d0c");
    int isPreview() const __asm__("FUN_08228ddc");
    int isPreviewOpen() const __asm__("FUN_08228dfc");
    int isPending() const __asm__("FUN_08228d78");
    int isAvailable() const __asm__("FUN_08228d22");
    int tripNumber() const __asm__("FUN_081fd05a");
    int segmentNumber() const __asm__("FUN_081fd06a");
    int wayId() const __asm__("FUN_081fd07a");
    int changeCount() const __asm__("FUN_081fd04a");
    int number() const __asm__("FUN_08228526");
};

void CHRISegmentId::assign(const CHRIWay *way)
{
    if (way->isTripWay()) {
        if (way->isPreview())
            set(way->tripNumber(), way->segmentNumber(), -1, -1, 1, way->isPreviewOpen() ? 5 : 6, way->changeCount());
        else
            set(way->tripNumber(), way->segmentNumber(), -1, -1, 1, 1, way->changeCount());
    } else if (way->isPending()) {
        set(way->wayId(), way->number(), -1, -1, 1, 4, 0);
    } else if (way->isAvailable()) {
        set(way->wayId(), way->number(), -1, -1, 1, 2, 0);
    } else {
        set(-1, -1, -1, -1, 0, 0, 0);
    }
}
