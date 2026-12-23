/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CISPos.h"

struct SPosAhead {
    char m_0[24];
    int m_vid;
    int m_offset;
    bool m_isForward;
};

class CISPosAhead {
public:
    void find(CISPosFalt *falt, SPosAhead *ahead) __asm__("FUN_08ee13d4");

private:
    char m_0[472];
    int m_distance;
};

static inline int either(int a, int b)
{
    return a | b;
}

void CISPosAhead::find(CISPosFalt *falt, SPosAhead *ahead)
{
    short i;
    int bestIndex = 0;
    int best = 50;
    if (either(falt == 0, ahead == 0))
        return;
    ahead->m_vid = falt->getPath()->getTwid().getVid();
    ahead->m_isForward = !falt->getPath()->getTwid().isReverse();
    ahead->m_offset = falt->getOffset() - m_distance;
    if (ahead->m_offset < 0) {
        for (i = 1; i < falt->getSuccessorAmount(); i++) {
            IPath *path = falt->getSuccessor(i);
            if (path->getTwid().getVid() != falt->getPath()->getTwid().getVid()
                && (!getPosition()->isClosed(path)
                    || (path->getAttributes()->getState() != 0 && path->getAttributes()->getState() != 1 && path->getAttributes()->getState() != 3
                        && !path->getAttributes()->get20() && !path->getAttributes()->get40() && !path->getAttributes()->get44()
                        && !path->getAttributes()->get48()
                        && (!(falt->m_offset > -12.0f) || getPosition()->isClosed(falt->getPath()) || path->getAttributes()->getClass() > 3)))
                && path->getAttributes()->getClass() <= falt->getPath()->getAttributes()->getClass() && !getPosition()->isClosed(path)) {
                short heading = (short)(int)(toHeading(path->getStartAngle()) + 0.5f);
                int difference = getPosition()->m_history.getDifference(getVehicle()->m_direction, heading);
                if (difference < best) {
                    best = difference;
                    bestIndex = i;
                }
            }
        }
        if (bestIndex > 0) {
            IPath *path = falt->getSuccessor(bestIndex);
            ahead->m_vid = path->getTwid().getVid();
            ahead->m_isForward = !path->getTwid().isReverse();
            ahead->m_offset += (short)(int)(path->getLength() + 0.5f);
        }
    }
}
