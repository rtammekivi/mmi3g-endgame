/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CNavContainerC1Ev=0x08e3ecec _ZN13CNavContainerD1Ev=0x08e3ed6c _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN21CNavRGManeuverElementC1Ev=0x08e385a0 _ZN21CNavRGManeuverElementD1Ev=0x08e385c4 */
#include "CNavRISegmentInfoList.h"
#include "navStreamRecords.h"

int readElement(CNavRGManeuverElement *element, CNavDataBuffer &buffer) __asm__("FUN_08e386b0");
int addElement(CNavRGManeuverElementList *list, const CNavRGManeuverElement &element) __asm__("FUN_08e383b8");

int CNavRISegmentInfoList::getManeuverElements(unsigned char &value, unsigned char &count, CNavRGManeuverElementList &elements) const
{
    int ok = 0;
    value = 0;
    count = 0;
    elements.clear();
    const CNavRISegmentInfo *info = find(19, 0);
    if (info) {
        int number = 0;
        ok = info->getValue(number);
        value = number;
        if (ok) {
            CNavContainer container;
            ok = info->getContainer(container);
            CNavDataBuffer buffer(container.size() + 6);
            unsigned short size = 0;
            container.get(size, buffer);
            count = size / 3;
            CNavRGManeuverElement element;
            int total = count;
            for (int i = 0; i < total && succeeded(ok); i++) {
                ok = readElement(&element, buffer);
                if (ok)
                    ok = addElement(&elements, element);
            }
        }
    }
    return ok;
}
