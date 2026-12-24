/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 memcmp=0x0804b44c __movstrSI12_i4=0x0804d180 */

extern "C" void *memset(void *to, int value, unsigned int size);
extern "C" void *memcpy(void *to, const void *from, unsigned int size);
extern "C" int memcmp(const void *a, const void *b, unsigned int size);

class CAdviceList {
public:
    void addStart() __asm__("FUN_08287668");
    void addStraight() __asm__("FUN_08287694");
    void addAngle(int id, int angle, int isShown) __asm__("FUN_082874b8");

    int m_kind;
    unsigned char m_side;
    char m_values[3];
    int m_count;
    char m_entries[256];
};

struct SAdviceDistance {
    int m_distance;
    int m_hasExit;
    int m_exit;
};

struct SAdviceStreet {
    int m_way;
    int m_code;
    char m_name[256];
};

struct SManeuverLane {
    unsigned int m_kind;
    int m_direction;
    int m_values[56];
};

struct SManeuverLanes {
    int m_id;
    char m_values[224];
    short m_unused;
    short m_count;
    SManeuverLane m_lanes[4];
};

struct SRouteAdvice {
    int m_type;
    CAdviceList m_list;
    SAdviceDistance m_distance;
    SAdviceStreet m_streets[2];
    SManeuverLanes m_lanes;
    int m_place;
    int m_way;
};

struct SRouteStep {
    int m_values[4];
    int m_place;
};

struct SRouteManeuver {
    int m_0;
    unsigned int m_kind;
    int m_values[4];
    short m_side;
    short m_unused;
    int m_values2[5];
    int m_distance;
    int m_values3[2];
    int m_way;
    int m_nextWay;
    short m_unused2;
    short m_angle;
    int m_values4[13];
    SRouteStep m_step;
};

struct SRouteGuidance {
    int m_values[3];
    short m_exitCount;
    short m_unused;
    int m_values2[2];
    short m_exit;
    short m_unused2;
    int m_type;
    int m_value;
    SRouteManeuver m_maneuver;
    int m_values3[42];
    SManeuverLanes m_lanes;
    unsigned int m_unused3 : 2;
    unsigned int m_isShown : 1;

    int isShown() const { return m_isShown; }
};

struct SLanguage;

class CNameQuery {
public:
    void init(int kind, SLanguage *language) __asm__("FUN_08edcf18");
    int read(int id, const char *separator, int way, int code, const char *name, int *newWay, int *newCode,
             char *newName, int size) __asm__("FUN_08edd868");

    int m_values[2];
};

struct SVehicleSettings {
    int m_values[2];
    int m_mode;
};

extern SRouteAdvice adviceRoute __asm__("d_09c9aec4");
extern unsigned int adviceChanges __asm__("d_09a32d30");
extern int adviceDistance __asm__("d_09cb97c4");
extern char adviceLock[] __asm__("d_09c9b680");
extern char adviceTrace[] __asm__("d_09a32f28");
extern const char separator[] __asm__("s_0945b964");
extern const char noElement[] __asm__("s_0945b968");
extern SVehicleSettings *vehicleSettings __asm__("d_09874968");

int startAdvice(int mode) __asm__("FUN_08287b58");
int lock(char *lock, int time) __asm__("FUN_08e88eec");
int unlock(char *lock) __asm__("FUN_08e88ea8");
void trace(char *trace, const char *format, ...) __asm__("FUN_08e832b0");
void addNextAdvice(const SRouteGuidance *guidance, CAdviceList *list) __asm__("FUN_08289138");
SLanguage *currentLanguage() __asm__("FUN_08edb268");
void limitParts(char *name, int separator) __asm__("FUN_0828837c");
int dropRepeatedPart(char *name, int separator) __asm__("FUN_0828845c");
int markOwnWay(int way, char *name, int mark) __asm__("FUN_082885e4");
int updateRouteAdvice(const SRouteGuidance *guidance) __asm__("FUN_08289500");

static inline void setAdviceChange(unsigned int *changed, int change)
{
    lock(adviceLock, -1);
    *changed |= change;
    unlock(adviceLock);
}

static inline void setDistance(SAdviceDistance *shown, const SRouteGuidance *guidance, int distance)
{
    if (distance < 0)
        shown->m_distance = -1;
    else if (distance <= 1000)
        shown->m_distance = (distance + 5) / 10;
    else
        shown->m_distance = (distance + 55) / 100 * 10;
    shown->m_hasExit = 0;
    shown->m_exit = 0;
    int exit = -1;
    if (guidance->m_exitCount > 0)
        exit = guidance->m_exit;
    if ((unsigned int)exit <= 255) {
        shown->m_hasExit = 1;
        shown->m_exit = exit;
    }
    if (exit == -2)
        shown->m_exit = exit;
}

int updateRouteAdvice(const SRouteGuidance *guidance)
{
    SRouteAdvice advice;
    CNameQuery query;
    int changes;
    SRouteAdvice *shown = &adviceRoute;
    unsigned int *changed = &adviceChanges;
    startAdvice(1);
    memset(&advice, 0, sizeof(advice));
    advice.m_streets[0].m_code = 1;
    advice.m_streets[1].m_code = 1;
    const SRouteManeuver *maneuver = &guidance->m_maneuver;
    int type = guidance->m_type;
    changes = 0;
    advice.m_type = type;
    advice.m_list.m_side = maneuver->m_side;
    switch (maneuver->m_kind) {
    case 0:
    case 1:
    case 4:
        advice.m_list.addStart();
        setAdviceChange(changed, 2);
        break;
    case 3:
        advice.m_list.addStraight();
        setAdviceChange(changed, 2);
        break;
    default:
        if (type == 6) {
            int isShown = 0;
            if (guidance->isShown())
                isShown = 1;
            advice.m_list.addAngle(6, maneuver->m_angle, isShown);
        } else {
            const SRouteStep *step = &maneuver->m_step;
            shown->m_place = step->m_place;
            addNextAdvice(guidance, &advice.m_list);
            setDistance(&advice.m_distance, guidance, maneuver->m_distance);
            query.init(3, currentLanguage());
            query.read(maneuver->m_way, separator, shown->m_streets[0].m_way, shown->m_streets[0].m_code,
                       shown->m_streets[0].m_name, &advice.m_streets[0].m_way, &advice.m_streets[0].m_code,
                       advice.m_streets[0].m_name, sizeof(advice.m_streets[0].m_name));
            limitParts(advice.m_streets[0].m_name, '&');
            dropRepeatedPart(advice.m_streets[0].m_name, '/');
            if (vehicleSettings->m_mode == 2)
                markOwnWay(maneuver->m_way, advice.m_streets[0].m_name, '*');
            else
                markOwnWay(maneuver->m_way, advice.m_streets[0].m_name, '!');
            advice.m_place = step->m_place;
            shown->m_place = advice.m_place;
            query.init(4, currentLanguage());
            query.read(maneuver->m_nextWay, separator, shown->m_streets[1].m_way, shown->m_streets[1].m_code,
                       shown->m_streets[1].m_name, &advice.m_streets[1].m_way, &advice.m_streets[1].m_code,
                       advice.m_streets[1].m_name, sizeof(advice.m_streets[1].m_name));
            limitParts(advice.m_streets[1].m_name, '&');
            dropRepeatedPart(advice.m_streets[1].m_name, '/');
            if (vehicleSettings->m_mode == 2)
                markOwnWay(maneuver->m_nextWay, advice.m_streets[1].m_name, '*');
            else
                markOwnWay(maneuver->m_nextWay, advice.m_streets[1].m_name, '!');
            memcpy(&advice.m_lanes, &guidance->m_lanes, sizeof(advice.m_lanes));
        }
    }
    CAdviceList *list = &advice.m_list;
    if (!list->m_count) {
        list->addStart();
        trace(adviceTrace, noElement);
    }
    lock(adviceLock, -1);
    if (*changed)
        changes = 1;
    if (memcmp(&shown->m_list, list, sizeof(advice.m_list))) {
        *changed |= 16;
        memcpy(&shown->m_list, list, sizeof(advice.m_list));
        changes++;
    }
    if (memcmp(&shown->m_distance, &advice.m_distance, sizeof(advice.m_distance))) {
        *changed |= 32;
        shown->m_distance = advice.m_distance;
        adviceDistance = advice.m_distance.m_distance;
        changes++;
    }
    if (memcmp(&shown->m_streets[0].m_code, &advice.m_streets[0].m_code, 260)
        || advice.m_list.m_side != shown->m_list.m_side) {
        *changed |= 64;
        memcpy(&shown->m_streets[0].m_code, &advice.m_streets[0].m_code, 260);
        shown->m_streets[0].m_way = advice.m_streets[0].m_way;
        shown->m_place = advice.m_place;
        shown->m_list.m_side = advice.m_list.m_side;
        changes++;
        *changed |= 4;
    }
    if (memcmp(&shown->m_streets[1].m_code, &advice.m_streets[1].m_code, 260)) {
        *changed |= 8;
        memcpy(&shown->m_streets[1].m_code, &advice.m_streets[1].m_code, 260);
        shown->m_streets[1].m_way = advice.m_streets[1].m_way;
        shown->m_place = advice.m_place;
        changes++;
    }
    int isChanged = *changed >> 2 & 1;
    if (!isChanged) {
        const SManeuverLanes *lanes = &advice.m_lanes;
        const SManeuverLanes *shownLanes = &shown->m_lanes;
        if (lanes->m_id != shownLanes->m_id || lanes->m_count != shownLanes->m_count)
            isChanged = 1;
        if (memcmp(lanes->m_values, shownLanes->m_values, sizeof(lanes->m_values)))
            isChanged |= 1;
        for (int i = 0; !isChanged && i < lanes->m_count; i++) {
            const SManeuverLane *a = &lanes->m_lanes[i];
            const SManeuverLane *b = &shownLanes->m_lanes[i];
            isChanged = (a->m_kind & 0xffff) != (b->m_kind & 0xffff) || a->m_direction != b->m_direction;
        }
    }
    if (isChanged) {
        *changed |= 4;
        memcpy(&shown->m_lanes, &advice.m_lanes, sizeof(advice.m_lanes));
        changes++;
    }
    unlock(adviceLock);
    return changes != 0;
}
