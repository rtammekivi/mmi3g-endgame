/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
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

struct SDisplayUpdate {
    int m_0;
    char m_4[3404];
};

extern int s_displayState __asm__("d_09cb8888");
extern int s_displaySource __asm__("d_09cb88c0");

void initUpdate(void *update, void *state) __asm__("FUN_082c1e9e");
void addSource(void *update, int source) __asm__("FUN_082c1ebc");
void sendUpdate(void *update) __asm__("FUN_082c1eae");

inline void showUpdate(void *update)
{
    initUpdate(update, &s_displayState);
    addSource(update, s_displaySource);
    sendUpdate(update);
}


extern const int s_timeCalcMethods[] __asm__("d_09467df0");
extern SManeuver *s_maneuverSlots[9] __asm__("d_09cc74dc");

extern const char delManDAndAllLater[] __asm__("s_09467970");
extern const char crgdatapoolCleardisplaydata[] __asm__("s_0946798c");

void initListener(void *self) __asm__("FUN_082bb608");
void initVectors(void *vectors) __asm__("FUN_0828c71c");
void initKeys(void *keys) __asm__("FUN_082c8c5c");
int routeMode(CRouteOwner *owner, int kind) __asm__("FUN_0829ac84");
void initManeuver(void *maneuver) __asm__("FUN_0828b9c8");
void destroyManeuver(void *maneuver) __asm__("FUN_082c4844");
int copyManeuver(void *to, const void *from) __asm__("FUN_0829dbb0");
void *displayData() __asm__("FUN_082a7b24");
void clearDisplay(void *display) __asm__("FUN_082d1df4");

void initTimeCalc(CRGManeuverTimeCalc *const self, CRouteOwner *owner, void *route) __asm__("FUN_082c6e94");
void deleteManeuversFrom(CRGMultipleManeuverCalc *self, int number) __asm__("FUN_082c5c30");

void initTimeCalc(CRGManeuverTimeCalc *const self, CRouteOwner *owner, void *route)
{
    initListener(self);
    self->m_methods = s_timeCalcMethods;
    self->m_owner = owner;
    self->m_route = route;
    initVectors(self->m_vectors);
    memset(self->m_steps, 0, 1680);
    initKeys(self->m_keys);
    self->m_mode = routeMode(self->m_owner, 7);
    self->m_first = 0;
    self->m_last = 0;
    self->m_step = 0;
    self->m_done = 0;
    self->m_next = 0;
    self->m_be4 = 0;
    self->m_be6 = 0;
    self->m_isSpeedChecked = 0;
    self->m_isPending = 0;
    self->m_isFast = 0;
    self->m_limit = 0;
    self->m_owner->attach(self);
}

void deleteManeuversFrom(CRGMultipleManeuverCalc *self, int number)
{
    rgTrace(s_maneuverTrace, delManDAndAllLater, number);
    while (number <= 7)
        resetManeuver(s_maneuverSlots[++number]);
    SDisplayUpdate update;
    void *const kept = self->m_maneuver;
    showUpdate(update.m_4);
    self->m_17d8 = 0;
    rgTrace(s_infoTrace, crgdatapoolCleardisplaydata);
    clearDisplay(displayData());
    SManeuver maneuver;
    initManeuver(&maneuver);
    copyManeuver(kept, &maneuver);
    destroyManeuver(&maneuver);
}
