/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SGuidanceData;
struct SManeuver;
struct SRoutePlan;
struct SDisplayState;

class CManeuverStore {
public:
    void set(const SManeuver *maneuver, const SRoutePlan *plan) __asm__("FUN_082c1968");
};

class CGuidanceData {
public:
    int street() __asm__("FUN_082b521c");
    const SDisplayState *displayState() __asm__("FUN_082d1e20");
};

class CRGDisplayEngine {
public:
    int isReady() __asm__("FUN_082bf920");
    void update(const SDisplayState *state) __asm__("FUN_082bf7f0");
};

CManeuverStore *maneuverStore() __asm__("FUN_082c17e8");
CGuidanceData *guidanceData() __asm__("FUN_082a7b24");
CRGDisplayEngine *displayEngine() __asm__("FUN_082bf704");
int notifyManeuver(const SManeuver *maneuver, const SRoutePlan *plan, int street, int part, int kinds) __asm__("FUN_082c0418");
int notifyListeners(int part, int kinds) __asm__("FUN_082c02a8");
int refreshGuidance(const SManeuver *maneuver, const SRoutePlan *plan) __asm__("FUN_082b649c");

int refreshGuidance(const SManeuver *maneuver, const SRoutePlan *plan)
{
    maneuverStore()->set(maneuver, plan);
    notifyManeuver(maneuver, plan, guidanceData()->street(), 0, 3);
    notifyListeners(0, 3);
    if (!maneuver)
        return 0;
    if (displayEngine()->isReady()) {
        const SDisplayState *state = guidanceData()->displayState();
        displayEngine()->update(state);
    }
    return 0;
}
