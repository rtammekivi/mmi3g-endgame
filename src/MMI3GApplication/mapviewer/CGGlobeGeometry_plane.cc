/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGlobeGeometry.h"

void SGGlobePlane::set(const CGGlobeVector &first, const CGGlobeVector &origin, const CGGlobeVector &second)
{
    CGGlobeVector firstEdge;
    CGGlobeVector secondEdge;
    firstEdge = first.difference(origin);
    secondEdge = second.difference(origin);
    m_normal = secondEdge.cross(firstEdge);
    m_normal.normalize();
    m_origin = origin;
    m_distance = -(m_normal.dot(m_origin));
}
