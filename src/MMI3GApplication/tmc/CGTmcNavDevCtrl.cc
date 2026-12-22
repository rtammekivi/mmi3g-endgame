/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CSGNavClientBaseC2EPv=0x080fb98c _ZTV15CGTmcNavDevCtrl=0x093e750c _ZN15CGTmcNavDevCtrlC2Ei=0x080f90e4 _ZN21CTmcReferencePositionC1Eii=0x08ca8360 */
#include "CGTmcNavDevCtrl.h"

int absolute(int value) __asm__("FUN_0804cdac");
int convertPosition(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");
void measure(const CTmcReferencePosition &from, const CTmcReferencePosition &to, int &distance, short *direction) __asm__("FUN_08ca8194");

extern char s_name[] __asm__("s_093e77f4");

int CTmcReferenceSource::update(CTmcReferencePosition &position)
{
    CTmcReferencePosition current;
    referencePosition(current);
    if (position == current)
        return 0;
    position = current;
    return 1;
}

CGTmcNavDevCtrl::CGTmcNavDevCtrl(int minimumDistance) : CSGNavClientBase(s_name)
{
    request(0xc000000a, true);
    request(0xc0000005, true);
    m_minimumDistance = minimumDistance;
    hbMemset(&m_reference, 0, sizeof(m_reference));
    hbMemset(&m_current, 0, sizeof(m_current));
    m_distance = 0;
    m_routeDistance = 0;
}

void CGTmcNavDevCtrl::onPositionUpdate(const CNavPositionState &position, const int &state)
{
    if (state == 2) {
        const CNaviCoordinates &coordinates = position.coordinates();
        int distance = 0;
        int x;
        int y;
        if (convertPosition(5, coordinates.longitude(), coordinates.latitude(), 3, &x, &y) == 0) {
            CTmcReferencePosition reference(x, y);
            measure(m_reference, reference, distance, 0);
            if (absolute(m_distance - distance) >= m_minimumDistance) {
                m_distance = distance;
                onReferenceChanged(reference);
                m_reference = reference;
            }
            m_current = reference;
        }
    }
}

void CGTmcNavDevCtrl::onRouteDistanceUpdate(const int &distance, const int &state)
{
    if (state == 2) {
        if (distance != -1) {
            if (m_routeDistance == -1) {
                m_routeDistance = distance;
                onRouteDistanceChanged(distance);
            } else if (absolute(m_routeDistance - distance) >= m_minimumDistance) {
                m_routeDistance = distance;
                onRouteDistanceChanged(distance);
            }
        } else {
            m_routeDistance = distance;
        }
    }
}
