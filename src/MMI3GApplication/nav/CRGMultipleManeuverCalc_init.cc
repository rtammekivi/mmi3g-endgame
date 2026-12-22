/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fno-optimize-sibling-calls */
/* asmtree-syms: memset=0x0804b7cc */
#include "navManeuvers.h"

extern "C" void *memset(void *to, int value, unsigned int size);

class CRouteOwner {
public:
    virtual void v0();
    virtual void v1();
    virtual int attach(void *listener);
};

struct CRGManeuverTimeCalc {
    const void *m_methods;
    CRouteOwner *m_owner;
    void *m_route;
    char m_vectors[572];
    char m_steps[1680];
    char m_keys[768];
    short m_mode;
    short m_first;
    short m_last;
    short m_step;
    short m_done;
    short m_next;
    short m_be4;
    short m_be6;
    int m_isSpeedChecked;
    int m_isPending;
    int m_isFast;
    short m_limit;
    char m_bf6[2];
};

struct CRGMultipleManeuverCalc {
    void *m_route;
    char m_state[3032];
    int m_bdc;
    CRGManeuverTimeCalc m_timeCalc;
    int m_17d8;
    char m_maneuver[3400];
};


void *currentRoute() __asm__("FUN_0829908c");
CRouteOwner *routeState() __asm__("FUN_0829ab84");
void initState(void *state, void *route) __asm__("FUN_0828c76c");
void initManeuver(void *maneuver) __asm__("FUN_0828b9c8");
void initTimeCalc(CRGManeuverTimeCalc *self, CRouteOwner *owner, void *route) __asm__("FUN_082c6e94");

void initManeuverCalc(CRGMultipleManeuverCalc *self) __asm__("FUN_082c48d8");

void initManeuverCalc(CRGMultipleManeuverCalc *self)
{
    self->m_route = currentRoute();
    initState(self->m_state, self->m_route);
    self->m_bdc = 0;
    initTimeCalc(&self->m_timeCalc, routeState(), self->m_route);
    self->m_17d8 = 0;
    initManeuver(self->m_maneuver);
}
