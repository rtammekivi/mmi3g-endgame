/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CRouteOptionC1EP8SProfile=0x0829b108 _ZN12CRouteOptionD1Ev=0x0829b0ec _ZN11CSignVectorC1Ei=0x082c2638 _ZN11CSignVectorD1Ev=0x0828c6e4 memset=0x0804b7cc */
#pragma interface
#include "rgTrace.h"
#include "segmentPosition.h"

struct SRouteWay;
struct SProfile;

class CRouteOption {
public:
    CRouteOption(SProfile *profile);
    ~CRouteOption();

    int m_0[7];
};

struct SNavOption {
    int m_0;
    unsigned char m_violation;
    char m_5[11];
};

struct SRestrictionRuns {
    int m_length;
    int m_count;
    int m_longest;
};

struct SRouteScan {
    short m_isRunning;
    int m_index;
    int m_isComplete;
    int m_isMotorwayLeft;
    int m_tunnel;
    int m_motorway;
    int m_toll;
    int m_seasonal;
    int m_direction;
    int m_limited;
    SRestrictionRuns m_tunnels;
    SRestrictionRuns m_tolls;
    SRestrictionRuns m_motorways;
    SRestrictionRuns m_seasonals;
    SRestrictionRuns m_directions;
    SRestrictionRuns m_limiteds;
    int m_detourLength;
    int m_detourCount;
    int m_blockedLength;
    int m_blockedCount;
    int m_isLimitedAtEnd;
    unsigned int m_vias;
};

struct SRouteOptions {
    int m_way;
    SRouteScan m_scan;
    SNavOption m_options[19];
};

struct SStreetName {
    char m_text[968];
};

class CSignVector {
public:
    CSignVector(int kind);
    ~CSignVector();

    int read(int vector, int (*filter)(const void *sign)) __asm__("FUN_082c26d0");
    unsigned int count() __asm__("FUN_0828e2f4");
    int readName(unsigned int index, SStreetName *name) __asm__("FUN_082c23ec");

    int m_0[67];
};

class CRoute {
public:
    void open() __asm__("FUN_08ecdb84");
    int seek(int index) __asm__("FUN_08ecccf4");
    int first() __asm__("FUN_08ecd214");
    int next() __asm__("FUN_08ecd2a8");
    int isAtEnd() __asm__("FUN_08eccf7c");

    int m_0[222];
};

struct SRouteGoal {
    int m_0;
    int m_kind;
};

extern const char isPlanning __asm__("d_098749b4");
extern char isAccessKnown __asm__("d_0987498d");
extern char isViaKnown __asm__("d_0987498e");
extern char isAccessChecked __asm__("d_09874999");
extern char isOffroadChecked __asm__("d_0987499a");
extern SRouteOptions routeOptions __asm__("d_09cb7e6c");
extern unsigned int planResult __asm__("d_09cb7e64");
extern SRouteGoal routeGoal __asm__("d_09cb8888");

extern const char s_newWay[] __asm__("s_094639c8");
extern const char s_continue[] __asm__("s_09463a00");
extern const char s_started[] __asm__("s_09463a44");
extern const char s_seasonal[] __asm__("s_09463a70");
extern const char s_direction[] __asm__("s_09463a78");
extern const char s_viaError[] __asm__("s_09463a80");
extern const char s_viaHit[] __asm__("s_09463ab4");
extern const char s_complete[] __asm__("s_09463ad0");
extern const char s_tolls[] __asm__("s_09463b10");
extern const char s_tunnels[] __asm__("s_09463b40");
extern const char s_motorways[] __asm__("s_09463b74");
extern const char s_seasonals[] __asm__("s_09463bb8");
extern const char s_directions[] __asm__("s_09463bf8");
extern const char s_limiteds[] __asm__("s_09463c3c");
extern const char s_yes[] __asm__("s_09463c78");
extern const char s_no[] __asm__("s_09463c7c");
extern const char s_limitedAtEnd[] __asm__("s_09463c80");
extern const char s_blocked[] __asm__("s_09463cb0");
extern const char s_detour[] __asm__("s_09463cd8");
extern const char s_viaFlags[] __asm__("s_09463d10");
extern const char s_viaMissed[] __asm__("s_09463d28");
extern const char s_viaList[] __asm__("s_09463d3c");
extern const char s_noVias[] __asm__("s_09463d54");
extern const char s_warnSeasonal[] __asm__("s_09463d70");
extern const char s_warnDirection[] __asm__("s_09463d80");
extern const char s_warnDestination[] __asm__("s_09463d94");
extern const char s_warnOffroad[] __asm__("s_09463db4");
extern const char s_warnLimited[] __asm__("s_09463924");
extern const char s_warnAvoided[] __asm__("s_09463960");
extern const char s_warnExcluded[] __asm__("s_09463984");

extern "C" void *memset(void *target, int value, unsigned int size);
void updatePlans(int distance) __asm__("FUN_082b30c0");
SRouteWay *routeWay(int kind) __asm__("FUN_08ecfe04");
unsigned int wayFlags(SRouteWay *way) __asm__("FUN_08ecd79c");
void *currentProfile() __asm__("FUN_0829b208");
SProfile *profileData(void *profile) __asm__("FUN_0829b24c");
void describePlan(const unsigned int *flags, const CRouteOption *option, SRouteOptions *plan) __asm__("FUN_082b2d14");
unsigned int planWarnings(int distance, const SRouteOptions *plan, int isFirst) __asm__("FUN_082b2efc");
int updateViolation(int violated, int kind, SNavOption *option) __asm__("FUN_082b2c2c");
int isWarningDue(const char *name, unsigned int threshold, SNavOption *option) __asm__("FUN_082b2c7c");
int currentTable() __asm__("FUN_08ed0ae4");
int countVias(int table) __asm__("FUN_08ed08bc");
int getTableHeader(int table, unsigned int *header) __asm__("FUN_08ed08fc");
int setTableHeader(int table, unsigned int header) __asm__("FUN_08ed0934");
int findVia(unsigned int *vias, int table, const SSegmentPosition *position) __asm__("FUN_08ed0954");
int setPassedVias(unsigned int vias) __asm__("FUN_08ed09e4");
int blockedState(int kind, int twid) __asm__("FUN_08ed200c");
int isRestrictionSign(const void *sign) __asm__("FUN_082b2b6c");
void clearName(SStreetName *name) __asm__("FUN_0828a580");
int isName(const SStreetName *name, const char *text) __asm__("FUN_082b361c");
void scanRouteOptions(int way, int isNew) __asm__("FUN_082b3638");

#define FINISH_RUN(run, runs) \
    if (routeOptions.m_scan.run) { \
        routeOptions.m_scan.runs.m_count++; \
        routeOptions.m_scan.runs.m_length += routeOptions.m_scan.run; \
        if (routeOptions.m_scan.run > routeOptions.m_scan.runs.m_longest) \
            routeOptions.m_scan.runs.m_longest = routeOptions.m_scan.run; \
        routeOptions.m_scan.run = 0; \
    }

static inline int isLimitedAtEnd()
{
    if (routeOptions.m_scan.m_isLimitedAtEnd)
        return 1;
    return 0;
}

static inline unsigned int scanWarnings(SRouteOptions *options)
{
    unsigned int warnings = 0;
    if (isWarningDue(s_warnSeasonal, 16, &options->m_options[12]))
        warnings = 0x10000;
    if (isWarningDue(s_warnDirection, 16, &options->m_options[13]))
        warnings |= 0x20000;
    if (isWarningDue(s_warnAvoided, 32, &options->m_options[16]))
        warnings |= 0x40000000;
    if (isWarningDue(s_warnExcluded, 64, &options->m_options[17]))
        warnings |= 0x80000000;
    if (isAccessChecked && isWarningDue(s_warnDestination, 16, &options->m_options[14]))
        warnings |= 0x100000;
    if (isAccessChecked && isAccessKnown && isWarningDue(s_warnLimited, 16, &options->m_options[10]))
        warnings |= 0x1000;
    if (isOffroadChecked && isWarningDue(s_warnOffroad, 16, &options->m_options[15]))
        warnings |= 0x200000;
    return warnings;
}

void scanRouteOptions(int way, int isNew)
{
    char isPlanned = isPlanning;
    if (isPlanned)
        updatePlans(way);
    if (way != routeOptions.m_way) {
        rgTrace(&traceInfo, s_newWay, routeOptions.m_way, way);
        if (isNew) {
            routeOptions.m_way = way;
            planResult = 1;
            routeOptions.m_scan.m_isComplete = 1;
        } else {
            unsigned int flags = wayFlags(routeWay(3));
            if (flags & 1) {
                if (!isPlanned) {
                    {
                        CRouteOption option(profileData(currentProfile()));
                        describePlan(&flags, &option, &routeOptions);
                    }
                    planResult = planWarnings(way, &routeOptions, 0);
                }
                routeOptions.m_way = way;
            }
            memset(&routeOptions.m_scan, 0, sizeof(routeOptions.m_scan));
        }
    }
    if (isAccessKnown && !routeOptions.m_scan.m_isComplete) {
        int index;
        int next;
        bool hasVias = false;
        unsigned int flags = wayFlags(routeWay(3));
        if (!routeOptions.m_scan.m_isRunning && (flags & 3) == 1) {
            rgTrace(&traceInfo, s_started);
            routeOptions.m_scan.m_isRunning = 1;
            routeOptions.m_scan.m_index = hasVias;
            routeOptions.m_scan.m_vias = hasVias;
        }
        if (countVias(currentTable()) > 0)
            hasVias = true;
        CRoute route;
        route.open();
        index = routeOptions.m_scan.m_index;
        int error = route.seek(index);
        next = route.first();
        while (!error && routeOptions.m_scan.m_isRunning) {
            int twid = next;
            bool isLast = route.isAtEnd() != 0;
            next = route.next();
            SSegmentPosition position;
            error = readPosition(twid, &position);
            CSignVector signs(2);
            bool isSeasonal = false;
            bool isDirection = false;
            if (!error) {
                if (signs.read(twid & 0xffff7ffe, isRestrictionSign)) {
                    for (unsigned int i = 0; i < signs.count(); i++) {
                        SStreetName name;
                        clearName(&name);
                        if (signs.readName(i, &name)) {
                            if (isName(&name, s_seasonal)) {
                                routeOptions.m_scan.m_seasonal += position.m_part.m_length;
                                isSeasonal = true;
                            } else if (isName(&name, s_direction)) {
                                routeOptions.m_scan.m_direction += position.m_part.m_length;
                                isDirection = true;
                            }
                        }
                    }
                }
            }
            if (isLast || !isSeasonal) {
                    FINISH_RUN(m_seasonal, m_seasonals)
                }
            if (isLast || !isDirection) {
                    FINISH_RUN(m_direction, m_directions)
                }
            if (!error) {
                bool isTunnel = ((unsigned int)position.m_part.m_restrictions >> 27) & 1;
                if (isTunnel)
                    routeOptions.m_scan.m_tunnel += position.m_part.m_length;
                if (!isTunnel || isLast) {
                    FINISH_RUN(m_tunnel, m_tunnels)
                }
                int road = position.m_part.m_attributes & 0x1c00;
                bool isMotorway = !road || (road == 0x1400 && routeOptions.m_scan.m_motorway);
                if (isMotorway)
                    routeOptions.m_scan.m_motorway += position.m_part.m_length;
                if (!isMotorway || isLast) {
                    FINISH_RUN(m_motorway, m_motorways)
                }
                bool isToll = ((unsigned int)position.m_part.m_restrictions >> 8) & 1;
                if (isToll)
                    routeOptions.m_scan.m_toll += position.m_part.m_length;
                if (!isToll || isLast) {
                    FINISH_RUN(m_toll, m_tolls)
                }
                bool isLimited = (position.m_part.m_attributes & 7) == 6;
                if (isLimited)
                    routeOptions.m_scan.m_limited += position.m_part.m_length;
                if (!isLimited || isLast) {
                    FINISH_RUN(m_limited, m_limiteds)
                }
                if (isLimited && isLast)
                    routeOptions.m_scan.m_isLimitedAtEnd = 1;
                if (hasVias && isViaKnown) {
                    unsigned int vias = routeOptions.m_scan.m_vias;
                    if (findVia(&routeOptions.m_scan.m_vias, currentTable(), &position))
                        rgTrace(&traceInfo, s_viaError, twid);
                    if (routeOptions.m_scan.m_vias != vias)
                        rgTrace(&traceInfo, s_viaHit, vias, routeOptions.m_scan.m_vias);
                }
            }
            if (blockedState(0, twid) > 0) {
                routeOptions.m_scan.m_blockedLength += position.m_part.m_length;
                routeOptions.m_scan.m_blockedCount++;
            }
            if (blockedState(1, twid) > 1) {
                routeOptions.m_scan.m_detourLength += position.m_part.m_length;
                routeOptions.m_scan.m_detourCount++;
            }
            if (isLast) {
                rgTrace(&traceInfo, s_complete, index);
                rgTrace(&traceInfo, s_tolls, routeOptions.m_scan.m_tolls.m_count, routeOptions.m_scan.m_tolls.m_length, routeOptions.m_scan.m_tolls.m_longest);
                rgTrace(&traceInfo, s_tunnels, routeOptions.m_scan.m_tunnels.m_count, routeOptions.m_scan.m_tunnels.m_length, routeOptions.m_scan.m_tunnels.m_longest);
                rgTrace(&traceInfo, s_motorways, routeOptions.m_scan.m_motorways.m_count, routeOptions.m_scan.m_motorways.m_length, routeOptions.m_scan.m_motorways.m_longest, routeOptions.m_scan.m_isMotorwayLeft);
                rgTrace(&traceInfo, s_seasonals, routeOptions.m_scan.m_seasonals.m_count, routeOptions.m_scan.m_seasonals.m_length, routeOptions.m_scan.m_seasonals.m_longest);
                rgTrace(&traceInfo, s_directions, routeOptions.m_scan.m_directions.m_count, routeOptions.m_scan.m_directions.m_length, routeOptions.m_scan.m_directions.m_longest);
                rgTrace(&traceInfo, s_limiteds, routeOptions.m_scan.m_limiteds.m_count, routeOptions.m_scan.m_limiteds.m_length, routeOptions.m_scan.m_limiteds.m_longest);
rgTrace(&traceInfo, s_limitedAtEnd, routeOptions.m_scan.m_isLimitedAtEnd ? s_yes : s_no);
                rgTrace(&traceInfo, s_blocked, routeOptions.m_scan.m_blockedLength, routeOptions.m_scan.m_blockedCount);
                rgTrace(&traceInfo, s_detour, routeOptions.m_scan.m_detourLength, routeOptions.m_scan.m_detourCount);
                if (isViaKnown) {
                    if (hasVias) {
                        rgTrace(&traceInfo, s_viaFlags, routeOptions.m_scan.m_vias);
                        unsigned int header;
                        error = getTableHeader(currentTable(), &header);
                        unsigned int oldHeader = header;
                        if (!error) {
                            unsigned int bit = 1;
                            for (int i = 0; i < countVias(currentTable()); i++) {
                                if (!(routeOptions.m_scan.m_vias & bit)) {
                                    header |= bit;
                                    rgTrace(&traceInfo, s_viaMissed, i);
                                }
                                bit <<= 1;
                            }
                            setTableHeader(currentTable(), header);
                            rgTrace(&traceInfo, s_viaList, routeOptions.m_scan.m_vias, oldHeader, header);
                        }
                        setPassedVias(routeOptions.m_scan.m_vias);
                    } else {
                        rgTrace(&traceInfo, s_noVias);
                    }
                }
                routeOptions.m_scan.m_index = index;
                routeOptions.m_scan.m_isRunning = 0;
                routeOptions.m_scan.m_isComplete = 1;
                SRouteOptions *options = &routeOptions;
                currentProfile();
                unsigned int violations = updateViolation(routeOptions.m_scan.m_seasonals.m_count, 0, &options->m_options[12]);
                violations |= updateViolation(routeOptions.m_scan.m_directions.m_count, 0, &options->m_options[13]);
                int limitedCount = routeOptions.m_scan.m_limiteds.m_count;
                if (limitedCount)
                    limitedCount -= isLimitedAtEnd();
                violations |= updateViolation(limitedCount, 0, &options->m_options[10]);
                if ((violations >> 5) & 1)
                    options->m_options[16].m_violation = 32;
                if ((violations >> 5) & 1)
                    options->m_options[17].m_violation = 64;
                updateViolation(routeOptions.m_scan.m_isLimitedAtEnd, 0, &options->m_options[14]);
                updateViolation(routeGoal.m_kind == 6, 0, &options->m_options[15]);
                planResult |= scanWarnings(&routeOptions);
                return;
            }
            index++;
            if (!(index & 63)) {
                rgTrace(&traceInfo, s_continue, index);
                routeOptions.m_scan.m_index = index;
                return;
            }
        }
    }
}
