/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CISPosTwidC1ERKS_=0x08ee60da _ZN21CISPosJunctionPointerC1E10CISPosTwid=0x08ee616c _ZN21CISPosJunctionPointerD1Ev=0x08ee2520 _ZN17CISPosPathPointerC1E10CISPosTwid=0x08eeadd4 _ZN17CISPosPathPointerD1Ev=0x08ee2590 __fpscr_values=0x09a61230 */
#include "CISPos.h"

int CISPosBendCheck::check()
{
    if (!m_path)
        return 0;
    CISPosTwid twid(m_path->getTwid());
    int length = 0;
    short amount = 0;
    if (m_path->getAttributes()->getClass() > 9)
        return 0;
    if (m_path->getAttributes()->getState() <= 0 || m_path->getAttributes()->getState() > 4)
        return 0;
    if (m_path->getAttributes()->get8() <= 50)
        return 0;
    while (length < m_maximumLength) {
        CISPosPathPointer pointer(twid);
        IPath *path = pointer.get();
        short limit = path->getAttributes()->getClass();
        if (limit < 4)
            limit = 4;
        CISPosJunctionPointer junction(twid);
        if (!junction.isValid())
            return 0;
        IPathJunction *paths = junction.get();
        IPath *next = 0;
        for (int i = 1; i < paths->getAmount(); i++) {
            if (paths->getPath(0)->getTwid().getVid() != paths->getPath(i)->getTwid().getVid() && paths->getPath(i)->getAttributes()->getClass() <= limit) {
                if (next)
                    return 0;
                next = paths->getPath(i);
            }
        }
        if (!next)
            return 0;
        if (next->getAttributes()->getState() <= 0 || next->getAttributes()->getState() > 4)
            return 0;
        if (next->getAttributes()->get48())
            return 0;
        length += static_cast<int>(path->getLength() + 0.5f);
        short end = static_cast<short>(toHeading(m_path->getStartAngle()) + 0.5f);
        short start = static_cast<short>(toHeading(next->getStartAngle()) + 0.5f);
        int turn = getHeadingDifference(start, end);
        if (turn > m_angle || (turn > m_nearAngle && length < m_nearLimit))
            return 1;
        amount++;
        if (amount > m_maximumAmount)
            return 0;
        twid = next->getTwid();
    }
    return 0;
}
