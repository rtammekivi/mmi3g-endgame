/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CNavIntersectionC1Ev=0x0833b408 _ZN17CNavIntersectionsC1Ei=0x08dab764 _ZN21CNavIntersectionsBaseC2Ei=0x0808489c _Znaj=0x0807e760 */
#include "CNavIntersections.h"

void *operator new[](unsigned int size) throw();

CNavIntersections::CNavIntersections(int capacity)
    : CNavIntersectionsBase(capacity), m_elements(new CNavIntersection[m_capacity])
{
}
