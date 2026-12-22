/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN10CRGSegInfoC1ERK5CTwidh=0x082962b0 */
#include "CRGSegInfo.h"

class CRGRouteList;
struct SGuidanceList;
struct SPlannedManeuver;
struct SRoutePlan;
struct SRouteTarget;

struct SWayName {
    CTwid m_twid;
    char m_kind;
};

struct SManeuverEnd {
    int m_twid;
    int m_4[6];
    char m_28[16];
    int m_length;
    char m_48[6];
    signed char m_direction;
};

struct SManeuver {
    char m_0[636];
    int m_route;
    char m_640[20];
    short m_id;
    char m_662[842];
    int m_kind;
    int m_1508[7];
    CRGSegInfo m_next;
    int m_1792;
    SWayName m_way;
    int m_1808[2];
    CRGSegInfo m_previous;
    int m_2072[292];
    int m_arrow;
    char m_isRepeated;
    int m_first;
    int m_3252[3];
    SManeuverEnd m_from;
    int m_3320[2];
    int m_last;
    SManeuverEnd m_to;
    CTwid m_vector;
};

struct SGuidanceData {
    int m_trip;
    SManeuver *m_maneuver;
};

struct SSpeechState {
    short m_request;
    int m_state;
    short m_part;
    short m_kind;
    short m_offset;
    int m_trip;
    short m_hasPart;
    short m_isOffroad;
    int m_24;
    int m_phase;
    int m_symbol;
    int m_flags;
    int m_40[2];
    int m_street;
    int m_52[2];
    int m_nextStreet;
    int m_nextDistance;
    int m_68;
    int m_isTestRoute;
    short m_targetSide;
    int m_80[2];
    short m_hasNoPosition;
    short m_hasNewData;
    int m_92[3];
    int m_element;
};

struct SDatabaseManager {
    int m_kind;
    char m_4[232];
    short m_isUpdated;
};

struct SCountrySettings {
    int m_0[8];
    int m_isSimple;
};

struct SRouteOptions {
    int m_0[2];
    int m_isSimulated;
};

struct SStreetText {
    int m_text[3];
};

struct SManeuverEntry {
    int m_from;
    int m_to;
    SStreetText m_street;
    int m_action;
    int m_symbol;
    unsigned short m_flags;
    short m_id;
    int m_length;
    int m_distance;
    char m_lanes[255];
    char m_laneCount;
};

struct SManeuverMessage {
    unsigned short m_count;
    unsigned short m_isLast;
    SManeuverEntry m_entries[8];
};

class CManeuverCollector {
public:
    void clear() __asm__("FUN_082beb84");
    void add(const SManeuver *maneuver, const SManeuver *next) __asm__("FUN_082bebd8");
};

class CManeuverItem {
public:
    short id() const __asm__("FUN_082a445c");
    void pack(char *target, char *size) const __asm__("FUN_082bdfd4");
};

class CManeuverItems {
public:
    const CManeuverItem *at(unsigned int index) const __asm__("FUN_082a51fc");
};

class CManeuverWidget {
public:
    unsigned int count() const __asm__("FUN_082a4470");
    const CManeuverItems *items() const __asm__("FUN_082a4480");
};

class CManeuverScreen {
public:
    void update(CManeuverCollector *maneuvers) __asm__("FUN_082bf7f0");
};

enum { STATE_ACTIVE = 2, STATE_REPEATED = 3, OPTIMIZER_DRIVING = 11, OPTIMIZER_ARRIVING = 12, ROUTE_LAST = 4 };
enum { LANE_REVERSED = 8, LANE_VECTOR = 16, LANE_LAST = 64, KIND_EXIT = 7, KIND_ROUNDABOUT = 9, KIND_HIDDEN = 30 };

extern SSpeechState speechState __asm__("d_09cb8d9c");
extern SPlannedManeuver plannedManeuvers __asm__("d_09cb8e20");
extern SGuidanceData guidanceData __asm__("d_09cc74e0");
extern SCountrySettings countrySettings __asm__("d_09a5b274");
extern int systemSettings[] __asm__("d_098749e8");
extern SRoutePlan routePlan __asm__("d_09cb8914");
extern CManeuverCollector maneuverCollector __asm__("d_09cb05dc");
extern CManeuverScreen maneuverScreen __asm__("d_09cb3e08");
extern int newestTrip __asm__("d_09cb88b8");
extern signed char newestPart __asm__("d_09cb88b5");
extern char isTestRoute __asm__("d_09cb86f1");
extern char isSymbolShown __asm__("d_098749af");
extern char isRoundaboutHidden __asm__("d_098749a2");
extern char nextRoadKind __asm__("d_09cb89fd");
extern int currentDistance __asm__("d_09cafe54");
extern int currentElement __asm__("d_09cafe60");
extern int optimizerPhase __asm__("d_09cafd3c");
extern int guidancePhase __asm__("d_09cb8888");
extern short hasNoPosition __asm__("d_09cafd40");
extern int hasManeuverList __asm__("d_09a32e44");
extern short repeatCount __asm__("d_09cb3f70");
extern const SStreetText emptyStreet __asm__("d_0943586c");

extern "C" void *memset(void *target, int value, unsigned int size) __asm__("FUN_0804b7cc");
int requestState() __asm__("FUN_082b81c0");
short errorState() __asm__("FUN_082b2154");
int isOffroad() __asm__("FUN_082b2b54");
SRouteTarget *currentTarget() __asm__("FUN_082cbf8c");
int isTargetLeft(SRouteTarget *target) __asm__("FUN_082cc0be");
int isTargetRight(SRouteTarget *target) __asm__("FUN_082cc0d2");
SRouteOptions *routeOptions() __asm__("FUN_0829a3ec");
int optimizerState() __asm__("FUN_0829d5f4");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int elementId(CRGRouteList *list, int index) __asm__("FUN_08298b58");
int drivenDistance(CRGRouteList *list) __asm__("FUN_08297408");
int distanceTo(CRGRouteList *list, int index) __asm__("FUN_0829899c");
int streetOf(SManeuver *maneuver, int kind) __asm__("FUN_0828bed4");
int maneuverArrow(SManeuver *maneuver, int isSimple, int isSpecial) __asm__("FUN_0828c164");
void planManeuver(SManeuver *maneuver, int *distance, SPlannedManeuver *plan) __asm__("FUN_0828c068");
SGuidanceList *guidanceList() __asm__("FUN_082c4948");
int isTripStarted(SGuidanceList *list) __asm__("FUN_082c56a0");
SManeuver *firstManeuver(SGuidanceList *list, int isOpen) __asm__("FUN_082c4a0c");
SManeuver *nextManeuver(SGuidanceList *list, int kind, SManeuver *maneuver) __asm__("FUN_082c498c");
int isOtherName(const SManeuver *maneuver) __asm__("FUN_0828bca8");
const CTwid *shownName(const SManeuver *maneuver) __asm__("FUN_0828bd18");
const CTwid *nameTwid(const SWayName *name) __asm__("FUN_0828b2d8");
unsigned char nameKind(const SWayName *name) __asm__("FUN_082a417c");
int laneAttributes(const SManeuver *maneuver) __asm__("FUN_082a421a");
int hasAttribute(int attributes, int attribute) __asm__("FUN_0828b3e2");
int roadCategoryCode(CRGSegInfo *segment, int isExit) __asm__("FUN_082969c8");
SDatabaseManager *databaseManager() __asm__("FUN_082b6af0");
int databaseState() __asm__("FUN_082b6604");
int publishSpeechState(const SSpeechState *state) __asm__("FUN_082acdf8");
void updateManeuverQueue(int state) __asm__("FUN_082a7188");
int isLast(const SManeuver *maneuver) __asm__("FUN_0828b5bc");
int isActive(const SManeuver *maneuver) __asm__("FUN_0821e930");
const void *maneuverSigns(const SManeuver *maneuver) __asm__("FUN_082a41f8");
const SStreetText *signText(const void *signs) __asm__("FUN_082a4190");
void maneuverSymbol(const SManeuver *maneuver, int *symbol, int *action) __asm__("FUN_0828bf60");
CManeuverWidget *maneuverWidget() __asm__("FUN_082bfadc");
int sendManeuverList(const SManeuverMessage *message) __asm__("FUN_08f2d988");
int refreshGuidance(const SSpeechState *state, const SRoutePlan *plan) __asm__("FUN_082b649c");
void updateGuidanceOutput(int state, short kind, short part) __asm__("FUN_082a7330");

void updateGuidanceOutput(int state, short kind, short part)
{
    speechState.m_state = state;
    speechState.m_request = requestState();
    speechState.m_offset = errorState();
    speechState.m_trip = newestTrip;
    speechState.m_hasPart = newestPart > 0;
    speechState.m_isOffroad = isOffroad() != 0;
    speechState.m_part = part;
    speechState.m_kind = kind;
    if (isTargetLeft(currentTarget()))
        speechState.m_targetSide = 1;
    else if (isTargetRight(currentTarget()))
        speechState.m_targetSide = 2;
    else
        speechState.m_targetSide = 0;
    speechState.m_isTestRoute = isTestRoute != 0;
    speechState.m_street = -1;
    speechState.m_element = 0;
    if ((routeOptions()->m_isSimulated || optimizerState() == OPTIMIZER_DRIVING || optimizerState() == OPTIMIZER_ARRIVING) &&
        guidanceData.m_maneuver->m_route == ROUTE_LAST)
        speechState.m_element = elementId(routeList(), currentElement);
    if (state == STATE_ACTIVE && (optimizerState() == OPTIMIZER_DRIVING || optimizerState() == OPTIMIZER_ARRIVING)) {
        if (guidanceData.m_maneuver->m_route == ROUTE_LAST) {
            speechState.m_street = streetOf(guidanceData.m_maneuver, 0);
            if (speechState.m_street < 0)
                speechState.m_street = -1;
            if (isSymbolShown) {
                if (!speechState.m_phase)
                    speechState.m_phase = 1;
                int isSpoken = speechState.m_phase == 1 || speechState.m_phase == 42;
                if (isSpoken || speechState.m_phase == 46) {
                    int distance = currentDistance;
                    guidanceData.m_maneuver->m_arrow = maneuverArrow(guidanceData.m_maneuver, 0, 1);
                    planManeuver(guidanceData.m_maneuver, &distance, &plannedManeuvers);
                }
            }
            if (isRoundaboutHidden && guidanceData.m_maneuver->m_kind == KIND_ROUNDABOUT)
                speechState.m_street = -1;
        } else if (isTripStarted(guidanceList())) {
            speechState.m_street = currentDistance - drivenDistance(routeList());
        }
    }
    if ((speechState.m_phase == 1 && speechState.m_symbol != 40) || state != STATE_ACTIVE ||
        (optimizerState() != OPTIMIZER_ARRIVING && optimizerState() != OPTIMIZER_DRIVING) ||
        guidanceData.m_maneuver->m_route != ROUTE_LAST) {
        speechState.m_nextStreet = 0;
        speechState.m_nextDistance = 0;
    }
    if (state == STATE_ACTIVE && optimizerState() == OPTIMIZER_ARRIVING) {
        SManeuver *maneuver = guidanceData.m_maneuver;
        if (isOtherName(maneuver)) {
            speechState.m_nextStreet = nameTwid(&maneuver->m_way)->m_id;
            nextRoadKind = nameKind(&maneuver->m_way);
        }
        if (hasAttribute(laneAttributes(maneuver), LANE_VECTOR) && maneuver->m_vector.m_id &&
            maneuver->m_vector.m_direction > shownName(maneuver)->m_direction) {
            speechState.m_nextStreet = maneuver->m_vector.m_id;
            CRGSegInfo info(maneuver->m_vector, (unsigned char)maneuver->m_to.m_28[0]);
            nextRoadKind = roadCategoryCode(&info, maneuver->m_kind == KIND_EXIT);
        }
    }
    if (optimizerPhase == 3 || guidancePhase == 3)
        speechState.m_kind = 0;
    speechState.m_hasNoPosition = hasNoPosition;
    int isTurned = speechState.m_phase == 45 || speechState.m_phase == 47;
    if (isTurned || speechState.m_phase == 3) {
        if (hasAttribute(laneAttributes(guidanceData.m_maneuver), LANE_REVERSED))
            speechState.m_hasNoPosition = 1 - speechState.m_hasNoPosition;
    }
    speechState.m_hasNewData = 0;
    SDatabaseManager *manager = databaseManager();
    if (manager->m_isUpdated && (manager->m_kind != 52 || databaseState() > 1))
        speechState.m_hasNewData = 1;
    publishSpeechState(&speechState);
    if (systemSettings[4] != 1)
        updateManeuverQueue(state);

    SManeuverMessage message;
    memset(&message, 0, sizeof(message));
    SManeuver *maneuver = firstManeuver(guidanceList(), 1);
    if (maneuver && (state == STATE_ACTIVE || state == STATE_REPEATED)) {
        int distance = currentDistance;
        unsigned int count = 0;
        int offset = 0;
        SManeuverEntry *entry = message.m_entries;
        maneuverCollector.clear();
        if (isLast(maneuver) || hasAttribute(laneAttributes(maneuver), LANE_LAST)) {
            message.m_isLast = 1;
            count = 1;
        }
        while (maneuver && isActive(maneuver) && !isLast(maneuver) && !hasAttribute(laneAttributes(maneuver), LANE_LAST) &&
               count <= 7) {
            int isFromReversed = maneuver->m_from.m_direction == 1;
            entry->m_from = maneuver->m_from.m_twid | isFromReversed;
            int isToReversed = maneuver->m_to.m_direction == 1;
            entry->m_to = maneuver->m_to.m_twid | isToReversed;
            if (countrySettings.m_isSimple == 1)
                entry->m_street = emptyStreet;
            else
                entry->m_street = *signText(maneuverSigns(maneuver));
            if (!(maneuver->m_id & 0xff))
                offset = 1;
            entry->m_id = maneuver->m_id + offset;
            int start = distanceTo(routeList(), maneuver->m_first);
            entry->m_distance = distance - start;
            distance = distanceTo(routeList(), maneuver->m_last) + maneuver->m_to.m_length;
            entry->m_length = start - distance;
            maneuverSymbol(maneuver, &entry->m_symbol, &entry->m_action);
            entry->m_flags = maneuver->m_kind == KIND_ROUNDABOUT;
            if (maneuver->m_isRepeated)
                entry->m_flags |= 4;
            SManeuverEntry *last = entry;
            if (maneuver->m_kind != KIND_HIDDEN) {
                count++;
                entry++;
                maneuverCollector.add(maneuver, nextManeuver(guidanceList(), 0, maneuver));
            }
            maneuver = nextManeuver(guidanceList(), 0, maneuver);
            if (!maneuver)
                break;
            if (isLast(maneuver) || hasAttribute(laneAttributes(maneuver), LANE_LAST))
                last->m_flags |= 2;
        }
        message.m_count = count;
        if (count) {
            hasManeuverList = 1;
            maneuverScreen.update(&maneuverCollector);
            CManeuverWidget *widget = maneuverWidget();
            if (message.m_count == widget->count()) {
                for (unsigned int i = 0; i < message.m_count; i++) {
                    if (message.m_entries[i].m_id == widget->items()->at(i)->id()) {
                        memset(message.m_entries[i].m_lanes, 0, sizeof(message.m_entries[i].m_lanes));
                        widget->items()->at(i)->pack(message.m_entries[i].m_lanes, &message.m_entries[i].m_laneCount);
                    }
                }
            }
        }
    }
    if (hasManeuverList)
        sendManeuverList(&message);
    refreshGuidance(&speechState, &routePlan);
    repeatCount = 0;
    memset(&speechState.m_flags, 0, sizeof(speechState.m_flags));
}
