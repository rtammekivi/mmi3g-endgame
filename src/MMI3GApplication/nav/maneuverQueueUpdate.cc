/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CRouteWayC1Ev=0x08ecdb84 */
#pragma interface

struct SManeuver;
struct SGuidanceList;

class CRouteWay {
public:
    CRouteWay();

    int isMissing() __asm__("FUN_08ecce40");

    int m_0[222];
};

class CManeuverCollector {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void clear() = 0;

    void add(const SManeuver *state, const SManeuver *distance) __asm__("FUN_082bebd8");
    unsigned int count() __asm__("FUN_082a7170");
};

class CManeuverScreen {
public:
    void update(CManeuverCollector *maneuvers) __asm__("FUN_082bf7f0");
};

extern int systemSettings[] __asm__("d_098749e8");

CManeuverCollector *maneuverCollector() __asm__("FUN_082a46c4");
CManeuverScreen *maneuverScreen() __asm__("FUN_082a4664");
SGuidanceList *guidanceList() __asm__("FUN_082c4948");
SManeuver *currentManeuver(SGuidanceList *list) __asm__("FUN_082a422e");
SManeuver *firstManeuver(SGuidanceList *list, int isOpen) __asm__("FUN_082c4a0c");
SManeuver *nextManeuver(SGuidanceList *list, int kind, SManeuver *maneuver) __asm__("FUN_082c498c");
int isActive(const SManeuver *maneuver) __asm__("FUN_0821e930");
int laneAttributes(const SManeuver *maneuver) __asm__("FUN_082a421a");
int hasAttribute(int attributes, int attribute) __asm__("FUN_0828b3e2");
void updateManeuverQueue(int state) __asm__("FUN_082a7188");

void updateManeuverQueue(int state)
{
    unsigned int limit;
    maneuverCollector()->clear();
    if (systemSettings[4] == 3)
        limit = 3;
    else
        limit = 8;
    SManeuver *current = currentManeuver(guidanceList());
    CRouteWay way;
    if (!way.isMissing()) {
        SManeuver *maneuver = firstManeuver(guidanceList(), 1);
        if (maneuver && (state == 2 || state == 3)) {
            for (unsigned int i = 0; maneuver && isActive(maneuver) && i < limit;) {
                i++;
                if (hasAttribute(laneAttributes(maneuver), 64) && isActive(current)) {
                    maneuverCollector()->add(maneuver, current);
                    if (maneuverCollector()->count() < limit)
                        maneuverCollector()->add(current, 0);
                    break;
                }
                SManeuver *next = nextManeuver(guidanceList(), 0, maneuver);
                maneuverCollector()->add(maneuver, next);
                maneuver = next;
            }
            if (!maneuverCollector()->count() && isActive(current))
                maneuverCollector()->add(current, 0);
        }
    } else if (state == 2) {
        if (isActive(current))
            maneuverCollector()->add(current, 0);
    }
    CManeuverCollector *maneuvers = maneuverCollector();
    maneuverScreen()->update(maneuvers);
}
