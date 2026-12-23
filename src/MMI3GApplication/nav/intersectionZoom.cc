/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fcheck-new -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CGraIZServerC1Ev=0x08f2edf8 _ZN12CGraIZServerD1Ev=0x08f2eef4 _ZN22CGraIZManDescGeneratorC1EP12CGraIZServer=0x08f2dc14 */
#include "CGraIZManDescGenerator.h"
#include "rgTrace.h"

extern STraceChannel graWarning __asm__("d_09d669f8");
extern CGraIZServer *intersectionServer __asm__("d_09a5c2ac");
extern CGraIZManDescGenerator *intersectionGenerator __asm__("d_09a5c2a8");
extern const char s_graizIntersectionzoomInitialisiert[] __asm__("s_0992348c");
extern const char s_graizFehlerBeimInitialisiern[] __asm__("s_099234b8");
extern const char s_sendingManeuverS[] __asm__("s_099234f4");
extern const char s_idRadiusDistNext[] __asm__("s_09923518");

void startIntersectionZoom() __asm__("FUN_08f2d8d0");
int sendManeuverList(const SGraIZWayList *ways) __asm__("FUN_08f2d988");
void traceArms(const SGraManeuverArms *arms) __asm__("FUN_08f2da10");
unsigned int squareRoot(unsigned int value) __asm__("FUN_08f2daec");

void startIntersectionZoom()
{
    intersectionServer = new CGraIZServer;
    if (intersectionServer)
        intersectionGenerator = new CGraIZManDescGenerator(intersectionServer);
    if (intersectionGenerator) {
        rgTrace(&graWarning, s_graizIntersectionzoomInitialisiert);
    } else {
        rgTrace(&graWarning, s_graizFehlerBeimInitialisiern);
        delete intersectionServer;
        intersectionServer = 0;
    }
}

int sendManeuverList(const SGraIZWayList *ways)
{
    int isSent = 0;
    if (((intersectionServer != 0) & (ways != 0)) != 0)
        isSent = intersectionServer->setWays(ways);
    return isSent;
}

void traceArms(const SGraManeuverArms *arms)
{
    const SGraManeuverArmsEntry *entries = arms->m_entries;
    rgTrace(&graWarning, s_sendingManeuverS, arms->m_count);
    for (unsigned short i = 0; i < arms->m_count; i++) {
        rgTrace(&graWarning, s_idRadiusDistNext, entries[i].m_id, entries[i].m_radius,
            entries[i].m_nextDistance, entries[i].m_flags, entries[i].m_maneuver.m_longitude, entries[i].m_maneuver.m_latitude);
    }
}

unsigned int squareRoot(unsigned int value)
{
    unsigned int root = 0;
    unsigned int bit = 0x40000000;
    do {
        unsigned int part = root + bit;
        root >>= 1;
        if (part <= value) {
            value -= part;
            root += bit;
        }
        bit >>= 2;
    } while (bit);
    if (root < value)
        root++;
    return root;
}
