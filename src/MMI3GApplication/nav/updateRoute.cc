/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CTraceIdC1Eii=0x08ed65d0 memset=0x0804b7cc strcpy=0x08048cd0 __movstrSI12_i4=0x0804d180 labs=0x08049574 */

#include "segmentPosition.h"

struct STraceChannel;
struct SRouteSettings;
struct SLaneSender;
struct SGuidanceTask;
struct SGuidanceList;
struct SViaTable;
class CRGRouteList;

struct SRouteOptions {
    int m_0[2];
    int m_isActive;
};

struct SGuidanceState {
    int m_phase;
    int m_status;
    int m_8;
    int m_areaLength;
    int m_areaKind;
    signed char m_rasterCount;
    signed char m_symbolCount;
};

struct SManeuver {
    char m_0[636];
    int m_state;
    int m_640;
    int m_phase;
    char m_648[2684];
    int m_wayId;
};

struct SGuidanceData {
    SManeuver *m_current;
    SManeuver *m_last;
};

struct STargetVectors {
    int m_kind;
    int m_value;
    int m_8[5];
    SNavPoint m_point;
};

struct SWayDescription {
    int m_length;
    int m_wayLength;
    int m_time;
    int m_12[29];
    unsigned short m_count;
    unsigned short m_130[2];
    unsigned short m_layerCount;
    int m_136[18];
};

struct SStreetName {
    char m_text[224];
};

struct SRouteCut {
    int m_isActive;
    int m_nameId;
    char m_name[224];
    int m_nameKind;
    int m_count;
    int m_wayLength;
    int m_time;
    int m_fullLength;
    int m_index;
    int m_twid;
    SNavPoint m_point;
    int m_length;
};

class CRouteHandle {
public:
    void open(int way) __asm__("FUN_08eccb5c");
    void openCurrent() __asm__("FUN_08ecdb84");
    int check() __asm__("FUN_08ecce40");
    int kind() __asm__("FUN_08ecd548");
    int flags() __asm__("FUN_08ecd558");
    int lastTwid() __asm__("FUN_08ecd180");
    int previousTwid() __asm__("FUN_08ecd33c");
    int travelTime(int kind) __asm__("FUN_08ecf7e0");

private:
    int m_0[222];
};

class CSignVector {
public:
    void init(int kind) __asm__("FUN_082c2638");
    void release() __asm__("FUN_0828c6e4");

    int read(int vector, int (*filter)(const void *sign)) __asm__("FUN_082c26d0");
    unsigned int count() __asm__("FUN_0828e2f4");
    const int *at(unsigned int index) __asm__("FUN_0828e308");

    int m_0[67];
};

class CTraceId {
public:
    CTraceId(int kind, int number);

    int value() __asm__("FUN_08ed6644");

private:
    int m_0[4];
};

class CGuidanceLock {
public:
    void open(SGuidanceState *state) volatile __asm__("FUN_082c1e9e");
    void openArea() volatile __asm__("FUN_082c202c");
    void close() volatile __asm__("FUN_082c1eae");

private:
    SGuidanceState *m_state;
};

class CWorkBasket {
public:
    void setState(int state) __asm__("FUN_082cc214");
    int hasDynaps() __asm__("FUN_0829d4fc");
    void setDynaps(int isDynamic) __asm__("FUN_082cc3bc");
    void restart(int state) __asm__("FUN_082cc2c0");
};

class CTmcWayListener {
public:
    int currentEta() __asm__("FUN_082bbe30");
};

extern STraceChannel traceDebug __asm__("d_09cb7b34");
extern STraceChannel traceInfo __asm__("d_09cb7b44");
extern STraceChannel traceSpeech __asm__("d_09cb7b54");
extern STraceChannel traceProblem __asm__("d_09cb7b64");
extern STraceChannel traceError __asm__("d_09cb7b74");
extern STraceChannel traceWarning __asm__("d_09cb7b84");
extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern SGuidanceData guidanceData __asm__("d_09cc74e0");
extern STargetVectors targetVectors __asm__("d_09cb88c0");
extern SRouteCut routeCut __asm__("d_09cb0444");
extern CRouteHandle currentWay __asm__("d_09cb00ac");
extern CWorkBasket routeWork __asm__("d_09cb0424");
extern int positionMode __asm__("d_09cafd3c");
extern SNavPoint currentPoint __asm__("d_09cafd28");
extern int startTwid __asm__("d_09cafe68");
extern signed char startDirection __asm__("d_09cafe64");
extern int currentElement __asm__("d_09cafe60");
extern int currentDistance __asm__("d_09cafe54");
extern int offroadLength __asm__("d_09cb0560");
extern int tracedDistance __asm__("d_09cb0568");
extern int tracedTwid __asm__("d_09cb056c");
extern short scoutFailures __asm__("d_09cb0570");
extern int lastJam __asm__("d_09cb86f8");
extern signed char startLoops __asm__("d_09cb8700");
extern char isRouteLost __asm__("d_09cb8702");
extern char isWayChanged __asm__("d_09cb8703");
extern signed char scoutErrors __asm__("d_09cb88ac");
extern char routeReason __asm__("d_09cb88b0");
extern char mustBeQuiet __asm__("d_09cb88b1");
extern char isOffroad __asm__("d_09cb88b2");
extern char isFerry __asm__("d_09cb88b3");
extern char isTunnel __asm__("d_09cb88b4");
extern int tmcCompareState __asm__("d_09a32d88");
extern int watchedRoute __asm__("d_09a32da8");
extern const char isEveryViaActive __asm__("d_0987498e");

extern const char s_targetReached[] __asm__("s_0945f02c");
extern const char s_wayToPoint[] __asm__("s_0945f03c");
extern const char s_wayPoint[] __asm__("s_0945f044");
extern const char s_onPoint[] __asm__("s_0945f050");
extern const char s_noStreet[] __asm__("s_0945f060");
extern const char s_streetNotOk[] __asm__("s_0945f070");
extern const char s_usePrecalculated[] __asm__("s_0945f080");
extern const char s_copyPrecalculated[] __asm__("s_0945f094");
extern const char s_alreadyCopied[] __asm__("s_0945f0b0");
extern const char s_function[] __asm__("s_0945f0d4");
extern const char s_noOffroadStart[] __asm__("s_0945f0f8");
extern const char s_noStreetStart[] __asm__("s_0945f134");
extern const char s_noWayAtTarget[] __asm__("s_0945f168");
extern const char s_announceTarget[] __asm__("s_0945f184");
extern const char s_turnRoute[] __asm__("s_0945f1a4");
extern const char s_forcePrediction[] __asm__("s_0945f1dc");
extern const char s_bypassScout[] __asm__("s_0945f1fc");
extern const char s_arrows2[] __asm__("s_0945f220");
extern const char s_waitForStreet[] __asm__("s_0945f238");
extern const char s_noTargetVector[] __asm__("s_0945f268");
extern const char s_alreadySlow[] __asm__("s_0945f284");
extern const char s_startVectorFailed[] __asm__("s_0945f294");
extern const char s_goSlow[] __asm__("s_0945f2d0");
extern const char s_noStartVector[] __asm__("s_0945f2ec");
extern const char s_noScout[] __asm__("s_0945f308");
extern const char s_scoutStarted[] __asm__("s_0945f324");
extern const char s_scoutDone[] __asm__("s_0945f330");
extern const char s_illegalManeuver[] __asm__("s_0945f33c");
extern const char s_scoutError[] __asm__("s_0945f370");
extern const char s_fiveErrors[] __asm__("s_0945f38c");
extern const char s_arrows1[] __asm__("s_0945f3a4");
extern const char s_tryAgain[] __asm__("s_0945f3bc");
extern const char s_scoutFailed[] __asm__("s_0945f3cc");
extern const char s_scoutOk[] __asm__("s_0945f3d8");
extern const char s_correctInfos[] __asm__("s_0945f3e0");
extern const char s_unchanged[] __asm__("s_0945f444");
extern const char s_unchangedDetails[] __asm__("s_0945f474");
extern const char s_notAdopted[] __asm__("s_0945f4a0");
extern const char s_copyBack[] __asm__("s_0945f4e0");
extern const char s_adoptAnyway[] __asm__("s_0945f524");
extern const char s_multipleTargets[] __asm__("s_0945f588");
extern const char s_initWay[] __asm__("s_0945f5ac");
extern const char s_activateVias[] __asm__("s_0945f5c0");
extern const char s_checkFailed[] __asm__("s_0945f600");
extern const char s_restartError[] __asm__("s_0945f614");
extern const char s_restartInit[] __asm__("s_0945f638");
extern const char s_nameLevel[] __asm__("s_0945f660");
extern const char s_layerVectors[] __asm__("s_0945f680");
extern const char s_tooFew[] __asm__("s_0945f6a8");
extern const char s_noName[] __asm__("s_0945f6c8");
extern const char s_noNameIds[] __asm__("s_0945f6f0");
extern const char s_nameFound[] __asm__("s_0945f72c");
extern const char s_nameError[] __asm__("s_0945f770");
extern const char s_noNameType[] __asm__("s_0945f7b4");
extern const char s_manyNoNames[] __asm__("s_0945f7e4");
extern const char s_manyNoAreas[] __asm__("s_0945f81c");
extern const char s_noAreaType[] __asm__("s_0945f858");
extern const char s_noNameId[] __asm__("s_0945f898");
extern const char s_otherName[] __asm__("s_0945f8a4");
extern const char s_cutResult[] __asm__("s_0945f8d8");
extern const char s_cutDistance[] __asm__("s_0945f91c");
extern const char s_noTwid[] __asm__("s_0945f938");
extern const char s_cutTarget[] __asm__("s_0945f958");
extern const char s_cutPoint[] __asm__("s_0945f98c");
extern const char s_tmcNotUsed[] __asm__("s_0945f9a8");
extern const char s_tmcNotWanted[] __asm__("s_0945f9d4");
extern const char s_newWayDone[] __asm__("s_0945fa04");
extern const char s_wayOk[] __asm__("s_0945fa20");
extern const char s_restArea[] __asm__("s_0945fa28");
extern const char s_compareTime[] __asm__("s_0945fa68");
extern const char s_compareEta[] __asm__("s_0945fa84");
extern const char s_etaInvalid[] __asm__("s_0945fab4");
extern const char s_noEta[] __asm__("s_0945faec");
extern const char s_watchRoute[] __asm__("s_0945fb1c");
extern const char s_noPrevious[] __asm__("s_0945fb38");
extern const char s_watchTwid[] __asm__("s_0945fb58");
extern const char s_newInProcess[] __asm__("s_0945fb70");
extern const char s_oldVectorFailed[] __asm__("s_0945fb90");
extern const char s_oldInProcess[] __asm__("s_0945fbb8");
extern const char s_areaEntered[] __asm__("s_0945fbd8");
extern const char s_areaQuiet[] __asm__("s_0945fbf4");
extern const char s_noLastTwid[] __asm__("s_0945e76c");
extern const char s_noTwidInfo[] __asm__("s_0945e814");

extern "C" {
void *memset(void *to, int value, unsigned int size);
char *strcpy(char *to, const char *from);
long labs(long value);
}

void rgTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
int traceLevel() __asm__("FUN_082acc14");
int updatePosition(int isForced) __asm__("FUN_0829ce54");
int optimizerState() __asm__("FUN_0829d5f4");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
void setOffroadSymbol(const char *cause, int isOffroad) __asm__("FUN_082b43c0");
void setOffroadEntry(const char *cause, int isOffroad) __asm__("FUN_082b456c");
int databaseState() __asm__("FUN_082b6604");
int isDatabaseReady() __asm__("FUN_082b6670");
int fullScoutState() __asm__("FUN_0829d60c");
void setFullScout(int state) __asm__("FUN_0829d624");
void checkRoute() __asm__("FUN_0829df80");
SRouteOptions *updateOptions() __asm__("FUN_0829a3ec");
int isPrecalculated() __asm__("FUN_082cbf18");
int precalculatedWay() __asm__("FUN_082cbf00");
void usePrecalculated() __asm__("FUN_082cbf30");
void adoptScoutWay(int source, int target, int hasPrediction, int mode) __asm__("FUN_0829d738");
int routeWay(int kind) __asm__("FUN_08ecfe04");
void setWayType(int way, int type) __asm__("FUN_08ecc7a2");
void requestFullGuidance(int full) __asm__("FUN_082b661c");
int isIdleJob() __asm__("FUN_082b6e48");
void breakCorridor(const char *caller, int reason) __asm__("FUN_082b6dfc");
int chooseTouchPoint(SNavPoint *point, int *twid, signed char *direction) __asm__("FUN_082b4400");
int selectStartVector() __asm__("FUN_0829cd70");
SRouteSettings *currentOptions() __asm__("FUN_0829ab84");
int isScenicRoute(SRouteSettings *settings) __asm__("FUN_0829ad00");
int isNetworkLeavingAllowed(SRouteSettings *settings) __asm__("FUN_0829acf0");
int routeOption(SRouteSettings *settings, int option) __asm__("FUN_0829ac84");
int isRouteTwid(STargetVectors *vectors, int twid, signed char direction) __asm__("FUN_0829e664");
int hasNoPoint(const SNavPoint *point) __asm__("FUN_0827c2f0");
void clearPoint(SNavPoint *point) __asm__("FUN_0827c2cc");
void pointOnSegment(const SNavPoint *start, const SNavPoint *end, int length, int distance, SNavPoint *point)
    __asm__("FUN_0827c844");
void announceDestination(short kind) __asm__("FUN_082a86c0");
void set_new_zf_phase(int phase) __asm__("FUN_0829c21c");
SLaneSender *laneSender() __asm__("FUN_082d214c");
int targetDistance(SLaneSender *sender) __asm__("FUN_0829d540");
int querySegment(int twid, int direction, SSegmentPosition *position) __asm__("FUN_0829bd80");
int readVector(int twid, SSegmentPosition *position) __asm__("FUN_0829bdb0");
void clearBlockedWays() __asm__("FUN_082a1854");
int blockWay(int twid) __asm__("FUN_082a186c");
int startOffroad() __asm__("FUN_0829d978");
int zfsage_strassennetzverlassen(int isLeaving) __asm__("FUN_082a6654");
int setTargetVector(int target) __asm__("FUN_082a21c8");
int setStartVector(int twid, int offset, int isPredicted) __asm__("FUN_082a3bb4");
int readNavCdState() __asm__("FUN_082ad094");
void prepareScout(int target) __asm__("FUN_082a1e30");
int zfsc_start_scout(const char *caller, int kind, int isFerry, int mode) __asm__("FUN_082a3080");
int activeScout() __asm__("FUN_082a1ea0");
int isMultipleScout(int scout) __asm__("FUN_082a3938");
int lookForScout(const char *caller) __asm__("FUN_082a3464");
int zfsc_scout_istmc(int scout) __asm__("FUN_082a2db4");
void resetScout(const char *caller) __asm__("FUN_082a2c64");
int netLoaderState() __asm__("FUN_082b6c40");
void setScoutMode(int mode) __asm__("FUN_082b6594");
void clearCounter(int counter) __asm__("FUN_082a20e4");
int readWay(int way, SWayDescription *description) __asm__("FUN_08ecd8e0");
int currentSpeed() __asm__("FUN_0829d4d4");
int copyManeuver(SManeuver *to, const SManeuver *from) __asm__("FUN_0829dbb0");
int startWay(int way, int isDetailed, int id) __asm__("FUN_08ecbf70");
SGuidanceTask *guidanceTask() __asm__("FUN_082d19b8");
void startRoute(SGuidanceTask *task) __asm__("FUN_082d1b08");
SViaTable *currentTable() __asm__("FUN_08ed0ae4");
int countVias(SViaTable *table) __asm__("FUN_08ed08bc");
int setPassedVias(int vias) __asm__("FUN_08ed09e4");
int checkScoutWay(CRouteHandle *way) __asm__("FUN_082a214c");
void locateRouteStart() __asm__("FUN_0829e568");
int initWay() __asm__("FUN_082b931c");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int setRouteValid(CRGRouteList *list, int isValid) __asm__("FUN_08298c28");
int elementId(CRGRouteList *list, int index) __asm__("FUN_08298b58");
int elementWay(CRGRouteList *list, int index) __asm__("FUN_08298b18");
int elementDirection(CRGRouteList *list, int index) __asm__("FUN_08298ae0");
int elementLength(CRGRouteList *list, int index) __asm__("FUN_08298a14");
int isElementKnown(CRGRouteList *list, int index) __asm__("FUN_082987c8");
int targetOffset(CRGRouteList *list) __asm__("FUN_08297408");
int routeId(CRGRouteList *list) __asm__("FUN_082976f8");
int acceptSign(const void *sign) __asm__("FUN_0829d51c");
int nextName(int name, int *next) __asm__("FUN_0829b9a4");
int readNameKind(int name, int *kind) __asm__("FUN_0829b9fc");
int readName(int name, SStreetName *text) __asm__("FUN_0829b92c");
void clearName(SStreetName *name) __asm__("FUN_0828a580");
int assignName(SStreetName *name, const char *text) __asm__("FUN_0828a630");
const char *plainText(const SStreetName *name) __asm__("FUN_08289e2c");
void copyWayPart(int to, int from, int first, int last) __asm__("FUN_08ecea20");
int zfso_reset() __asm__("FUN_0829c4bc");
void applyOptions(SRouteOptions *options) __asm__("FUN_08299a94");
void startTimer(int isDynamic) __asm__("FUN_082b1998");
int isMediumKnown() __asm__("FUN_082a1eb8");
void setDynapsActive(int state) __asm__("FUN_082b1908");
void setDynapsTimer(int time) __asm__("FUN_082b1938");
SGuidanceList *guidanceList() __asm__("FUN_082c4948");
void restartGuidance(SGuidanceList *list) __asm__("FUN_082c6d50");
SRouteSettings *navigationOptions() __asm__("FUN_0829ad48");
void applyNavigation(SRouteSettings *settings) __asm__("FUN_0829b0b8");
int isJamKnown() __asm__("FUN_082b2b54");
int writeWayPosition(CRouteHandle *way) __asm__("FUN_082b04d0");
CTmcWayListener *wayListener() __asm__("FUN_082bbd44");
int previousElement(int offset, int *twid) __asm__("FUN_0829c79c");
int announceNetworkLeft(int kind, int isForced) __asm__("FUN_082a682c");
int sorge_fuer_so_und_route(int isNewRoute) __asm__("FUN_0829ec78");
int updateRoute() __asm__("FUN_0829fbac");

enum {
    NO_NAME = 0x3ffff
};

static inline int hasFlag(int flags, int flag)
{
    return flags & flag;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline void announceTarget()
{
    announceDestination(!mustBeQuiet ? 3 : 2);
}

static inline void traceNewWay()
{
    CTraceId id(3, 1);
    int way = routeWay(3);
    int isDetailed = traceLevel() > 2;
    startWay(way, isDetailed, id.value());
}

static inline void compareWays(int *hasTrace, int *isNewWay)
{
    SWayDescription newWay;
    SWayDescription oldWay;
    readWay(routeWay(3), &newWay);
    if ((guidanceState.m_status == 15 || guidanceState.m_status == 16) && routeCut.m_isActive) {
        rgTrace(&traceInfo, s_correctInfos, newWay.m_count, routeCut.m_count, newWay.m_length, routeCut.m_fullLength,
                newWay.m_wayLength, routeCut.m_wayLength, newWay.m_time, routeCut.m_time);
        newWay.m_wayLength = routeCut.m_wayLength;
        newWay.m_time = routeCut.m_time;
        newWay.m_count = routeCut.m_count;
        newWay.m_length = routeCut.m_fullLength;
    }
    readWay(routeWay(0), &oldWay);
    if (oldWay.m_length == newWay.m_length && oldWay.m_wayLength == newWay.m_wayLength
        && oldWay.m_count == newWay.m_count && oldWay.m_time == newWay.m_time) {
        rgTrace(&traceInfo, s_unchanged);
        rgTrace(&traceInfo, s_unchangedDetails, currentElement, oldWay.m_length, currentSpeed(), offroadLength);
        if (currentElement <= 9
            || oldWay.m_length - currentDistance < (short)currentSpeed() * 10 + offroadLength + 200) {
            rgTrace(&traceInfo, s_notAdopted);
            *hasTrace = 0;
            *isNewWay = 0;
            if (!guidanceData.m_last->m_phase && guidanceData.m_current->m_state == 4
                && guidanceData.m_last->m_wayId == guidanceData.m_current->m_wayId) {
                rgTrace(&traceInfo, s_copyBack);
                copyManeuver(guidanceData.m_last, guidanceData.m_current);
            }
        } else {
            rgTrace(&traceInfo, s_adoptAnyway);
        }
    }
}

static inline int stopCut()
{
    routeCut.m_isActive = 0;
    return -1;
}

static inline void resetCut()
{
    routeCut.m_isActive = 0;
    routeCut.m_nameKind = -1;
    clearPoint(&routeCut.m_point);
}

static inline void cutByName()
{
    int nameId;
    int nameKind;
    int areaId;
    int areaKind;
    SWayDescription description;
    SStreetName name;
    SStreetName areaName;
    SStreetName lastName;
    CSignVector names;
    CSignVector areas;
    int level = targetVectors.m_value;
    int tries;
    int noAreaCount = 0;
    int noNameCount = 0;
    rgTrace(&traceInfo, s_nameLevel, level);
    routeCut.m_nameKind = stopCut();
    clearPoint(&routeCut.m_point);
    readWay(routeWay(3), &description);
    if (description.m_layerCount) {
        rgTrace(&traceInfo, s_layerVectors, description.m_layerCount);
        return;
    }
    if (description.m_count <= 2) {
        rgTrace(&traceInfo, s_tooFew, description.m_count);
        return;
    }
    int index = description.m_count;
    routeCut.m_index = -1;
    routeCut.m_count = index;
    routeCut.m_wayLength = description.m_wayLength;
    routeCut.m_time = description.m_time;
    routeCut.m_fullLength = description.m_length;
    tries = 5;
    while (routeCut.m_nameKind != level) {
        index--;
        tries--;
        int twid = elementId(routeList(), index);
        if (!twid) {
            rgTrace(&traceInfo, s_noTwid, index);
            return;
        }
        names.init(3);
        if (!names.read(twid & 0xffff7ffe, acceptSign) || !names.count()) {
            rgTrace(&traceInfo, s_noNameIds, twid, index);
            names.release();
            return;
        }
        for (unsigned int i = 0; i < names.count(); i++) {
            nameKind = -1;
            int limit = 10;
            nameId = *names.at(i);
            do {
                int error = nextName(nameId, &nameId);
                if (error < 0 || --limit <= 0) {
                    rgTrace(&traceInfo, s_nameError, error, i, twid, index, nameId);
                    break;
                }
                readNameKind(nameId, &nameKind);
            } while (nameKind > level);
            if (nameKind == level) {
                clearName(&name);
                readName(nameId, &name);
                routeCut.m_nameId = nameId;
                routeCut.m_nameKind = nameKind;
                strcpy(routeCut.m_name, plainText(&name));
                rgTrace(&traceInfo, s_nameFound, twid, index, routeCut.m_nameKind, routeCut.m_name);
                break;
            }
        }
        if (isEither(tries <= 0, index <= 1)) {
            rgTrace(&traceInfo, s_noName);
            names.release();
            break;
        }
        names.release();
    }
    if (routeCut.m_nameKind != level) {
        rgTrace(&traceInfo, s_noNameType);
        return;
    }
    int end = routeCut.m_count - 1;
    for (index = description.m_count - 2; index >= 0; index--) {
        int foundId = NO_NAME;
        areaKind = -1;
        int isSame = 0;
        int hasArea = 0;
        if (areBoth(noNameCount > 5, end >= 0)) {
            rgTrace(&traceInfo, s_manyNoNames, noNameCount);
            break;
        }
        if (areBoth(noAreaCount > 5, end >= 0)) {
            rgTrace(&traceInfo, s_manyNoAreas, noAreaCount);
            break;
        }
        int twid = elementId(routeList(), index) & 0xffff7ffe;
        areas.init(3);
        if (!areas.read(twid, acceptSign) || !areas.count()) {
            noNameCount++;
            areas.release();
            continue;
        }
        noNameCount = 0;
        clearName(&name);
        for (unsigned int i = 0; i < areas.count(); i++) {
            areaId = *areas.at(i);
            do {
                nextName(areaId, &areaId);
                if (areaId != NO_NAME)
                    readNameKind(areaId, &areaKind);
                else
                    areaKind = -1;
            } while (areaKind > routeCut.m_nameKind);
            readName(areaId, &name);
            if (areaKind == routeCut.m_nameKind) {
                hasArea = 1;
                foundId = areaId;
                if (areaId == routeCut.m_nameId) {
                    end = index;
                    isSame = 1;
                }
            }
        }
        if (hasArea) {
            noAreaCount = 0;
        } else {
            noAreaCount++;
            rgTrace(&traceInfo, s_noAreaType, twid, index);
        }
        if (!isSame) {
            if (hasArea) {
                clearName(&areaName);
                readName(foundId, &areaName);
                if (foundId == NO_NAME)
                    assignName(&areaName, s_noNameId);
                rgTrace(&traceInfo, s_otherName, twid, index, plainText(&areaName));
                areas.release();
                break;
            }
        }
        areas.release();
    }
    if (end >= 0) {
        routeCut.m_index = end;
        routeCut.m_twid = elementId(routeList(), end);
        routeCut.m_isActive = 1;
        routeCut.m_length = 0;
        for (index = routeCut.m_index; index < routeCut.m_count; index++)
            routeCut.m_length += elementLength(routeList(), index);
        rgTrace(&traceInfo, s_cutResult, routeCut.m_twid, routeCut.m_index, routeCut.m_length);
    }
}

static inline int offsetBehind(int index)
{
    elementId(routeList(), index);
    return targetOffset(routeList());
}

static inline void cutByDistance()
{
    SWayDescription description;
    SSegmentPosition position;
    int distance = targetVectors.m_value;
    rgTrace(&traceInfo, s_cutDistance, distance);
    routeCut.m_nameKind = -1;
    routeCut.m_isActive = 0;
    clearPoint(&routeCut.m_point);
    readWay(routeWay(3), &description);
    if (description.m_layerCount) {
        rgTrace(&traceInfo, s_layerVectors, description.m_layerCount);
        return;
    }
    if (description.m_count <= 2) {
        rgTrace(&traceInfo, s_tooFew, description.m_count);
        return;
    }
    int i;
    i = description.m_count;
    routeCut.m_count = i;
    i--;
    int end = i;
    routeCut.m_length = offsetBehind(i);
    for (i = description.m_count - 2; i >= 0; i--) {
        int length = elementLength(routeList(), i);
        routeCut.m_length += length;
        if (routeCut.m_length >= distance) {
            int rest = routeCut.m_length - distance;
            end = i;
            rest = length - rest;
            int direction = elementDirection(routeList(), i);
            if (readPosition(elementWay(routeList(), i), direction, &position))
                memset(&position, 0, sizeof(position));
            pointOnSegment(&position.m_start, &position.m_part.m_end, position.m_part.m_length, rest,
                           &routeCut.m_point);
            break;
        }
    }
    if (end >= 0) {
        routeCut.m_index = end;
        routeCut.m_twid = elementId(routeList(), end);
        routeCut.m_isActive = 1;
        routeCut.m_length = 0;
        for (i = routeCut.m_index; i < routeCut.m_count; i++)
            routeCut.m_length += elementLength(routeList(), i);
        if (!hasNoPoint(&routeCut.m_point))
            targetVectors.m_point = routeCut.m_point;
        rgTrace(&traceInfo, s_cutTarget, routeCut.m_twid, routeCut.m_index);
        rgTrace(&traceInfo, s_cutPoint, targetVectors.m_point.m_x, targetVectors.m_point.m_y);
    }
}

static inline void openTarget()
{
    SGuidanceState *target = &guidanceState;
    if (target->m_rasterCount > 1 || target->m_symbolCount > 1 || target->m_areaKind == 1) {
        target->m_symbolCount = 0;
        target->m_rasterCount = 0;
        volatile CGuidanceLock lastLock;
        volatile CGuidanceLock lock;
        lock.open(&guidanceState);
        lock.openArea();
        lock.close();
    }
    if (!isEither(target->m_status == 10, target->m_status == 8))
        return;
    int error = 0;
    CRouteHandle way;
    SSegmentPosition position;
    way.open(routeWay(3));
    int twid = way.lastTwid();
    if (!twid) {
        rgTrace(&traceError, s_noLastTwid);
        error = 1;
    }
    int length = 0;
    while (!error) {
        if (readPosition(twid, &position)) {
            rgTrace(&traceProblem, s_noTwidInfo);
            error = 2;
            break;
        }
        if (!hasFlag(position.m_part.m_restrictions, 0x2000))
            break;
        length += position.m_part.m_length;
        twid = way.previousTwid();
        if (!twid) {
            rgTrace(&traceError, s_noLastTwid);
            error = 3;
            break;
        }
    }
    if (length > 0) {
        if (targetOffset(routeList()) > 0)
            length -= targetOffset(routeList());
        length -= 20;
        if (areBoth(!error, length > 0)) {
            if (length != target->m_areaLength) {
                if (length > 250)
                    length = 250;
                target->m_areaLength = length;
                target->m_areaKind = 2;
                rgTrace(&traceInfo, s_restArea, length);
            }
        }
    }
}

static inline void compareTmcTime()
{
    CRouteHandle way;
    rgTrace(&traceInfo, s_compareTime);
    way.openCurrent();
    writeWayPosition(&way);
    if (!way.check()) {
        if (way.travelTime(4) >= 0) {
            int eta = way.travelTime(63);
            int difference = eta - wayListener()->currentEta();
            rgTrace(&traceDebug, s_compareEta, wayListener()->currentEta(), eta);
            int change = labs(difference);
            if (change > routeOption(currentOptions(), 8) * 1000) {
                tmcCompareState = 3;
                setDynapsActive(2);
            } else {
                tmcCompareState = 2;
            }
            tmcCompareState = 0;
        } else {
            rgTrace(&traceDebug, s_etaInvalid);
        }
    } else {
        rgTrace(&traceDebug, s_noEta);
    }
    writeWayPosition(&way);
}

static inline void watchNetwork()
{
    int twid;
    if (!watchedRoute)
        watchedRoute = routeId(routeList());
    if (watchedRoute == routeId(routeList()))
        return;
    rgTrace(&traceInfo, s_watchRoute, watchedRoute, routeId(routeList()));
    watchedRoute = routeId(routeList());
    if (!previousElement(0, &twid)) {
        rgTrace(&traceInfo, s_noPrevious);
        return;
    }
    int current = elementId(routeList(), currentElement);
    rgTrace(&traceInfo, s_watchTwid, twid, current);
    if (elementId(routeList(), currentElement) == twid)
        return;
    if (!isElementKnown(routeList(), currentElement)) {
        rgTrace(&traceInfo, s_newInProcess, isElementKnown(routeList(), currentElement));
        return;
    }
    SSegmentPosition position;
    if (readVector(twid, &position)) {
        rgTrace(&traceInfo, s_oldVectorFailed);
        return;
    }
    rgTrace(&traceInfo, s_oldInProcess, (position.m_part.m_attributes >> 18) & 1);
    if (!hasFlag(position.m_part.m_attributes, 0x40000)) {
        rgTrace(&traceInfo, s_areaEntered);
        if (!mustBeQuiet)
            announceNetworkLeft(1, 1);
        else
            rgTrace(&traceInfo, s_areaQuiet);
    }
}

int updateRoute()
{
    int hasTrace = traceLevel() > 1;
    int isNewWay;
    int state;
    int error;
    int isNewRoute = 0;
    updatePosition(0);
    if (guidanceState.m_phase > 4) {
        setOptimizerState(s_targetReached, 0);
        setOffroadSymbol(s_targetReached, 0);
        return 0;
    }
    if (guidanceState.m_phase == 3) {
        setOptimizerState(s_wayToPoint, 0);
        setOffroadSymbol(s_wayToPoint, 0);
        return 0;
    }
    if (guidanceState.m_phase == 4) {
        setOptimizerState(s_wayPoint, 0);
        return 0;
    }
    if (databaseState() <= 1)
        setFullScout(0);
    if (positionMode == 3) {
        if (optimizerState() > 9)
            setOptimizerState(s_onPoint, 9);
        setOffroadSymbol(s_onPoint, 0);
    }
    int mode = positionMode;
    if (mode == 2) {
        checkRoute();
        setOffroadSymbol(s_noStreet, 1);
        return 0;
    }
    if (mode != 3 && mode != 4) {
        if (optimizerState() > 9)
            setOptimizerState(s_streetNotOk, 9);
        if (positionMode)
            setOffroadSymbol(s_streetNotOk, 1);
        return 0;
    }
    if (fullScoutState() == 2 && mode != 3) {
        if (!isDatabaseReady())
            setFullScout(1);
        else
            setFullScout(0);
    }
    state = 0;
    isNewWay = 1;
    if (optimizerState() == 0) {
        updateOptions();
        if (isPrecalculated()) {
            rgTrace(&traceDebug, s_usePrecalculated);
            setOffroadSymbol(s_usePrecalculated, 0);
            if (precalculatedWay() != 3) {
                rgTrace(&traceInfo, s_copyPrecalculated, precalculatedWay());
                adoptScoutWay(precalculatedWay(), 3, 1, 0);
            } else {
                rgTrace(&traceInfo, s_alreadyCopied);
            }
            setWayType(routeWay(3), 1);
            usePrecalculated();
            isWayChanged = 1;
            requestFullGuidance(2);
            goto newRoute;
        }
        isTunnel = 1;
        if (!isIdleJob() || fullScoutState()) {
            breakCorridor(s_function, 4);
            return 0;
        }
        scoutFailures = state;
        if (positionMode == 3) {
            error = chooseTouchPoint(&currentPoint, &startTwid, &startDirection);
            if (error < 0)
                rgTrace(&traceError, s_noOffroadStart);
        } else {
            error = selectStartVector();
            if (error)
                rgTrace(&traceError, s_noStreetStart);
        }
        int isPredicted = 0;
        if (!isScenicRoute(currentOptions()) && isRouteTwid(&targetVectors, startTwid, startDirection)) {
            if (positionMode == 4) {
                rgTrace(&traceInfo, s_noWayAtTarget);
                setOffroadSymbol(s_noWayAtTarget, 0);
                if (guidanceState.m_status == 6)
                    return 0;
                if (hasNoPoint(&targetVectors.m_point)) {
                    rgTrace(&traceInfo, s_announceTarget);
                    announceTarget();
                    set_new_zf_phase(6);
                    return 0;
                }
                SSegmentPosition position;
                if (targetDistance(laneSender()) > 135 && targetDistance(laneSender()) <= 224
                    && !querySegment(startTwid, startDirection, &position)) {
                    if (!(position.m_part.m_attributes & 24)
                        && isRouteTwid(&targetVectors, startTwid, 1 - startDirection)) {
                        clearBlockedWays();
                        blockWay(startTwid | (startDirection == 1));
                        blockWay(startTwid | (startDirection == 0));
                        setOptimizerState(s_turnRoute, 2);
                        goto started;
                    }
                    if (position.m_part.m_direction + ((position.m_part.m_attributes >> 3) & 3) == 2) {
                        isPredicted = 1;
                        rgTrace(&traceInfo, s_forcePrediction, isPredicted);
                        goto started;
                    }
                }
                clearBlockedWays();
                blockWay(startTwid | (startDirection == 1));
                setOptimizerState(s_bypassScout, 2);
            } else if (positionMode == 3) {
                if (startOffroad()) {
                    rgTrace(&traceInfo, s_arrows2);
                    if (!mustBeQuiet)
                        zfsage_strassennetzverlassen(1);
                }
                return 0;
            } else {
                rgTrace(&traceInfo, s_waitForStreet);
            }
        }
    started:
        if (optimizerState() == 0 && setTargetVector(-2)) {
            rgTrace(&traceSpeech, s_noTargetVector);
            setOffroadSymbol(s_noTargetVector, 1);
            return 0;
        }
        if (optimizerState() == 0 && setStartVector(startTwid | (startDirection == 1), 0, isPredicted)) {
            if (!updateOptions()->m_isActive && startLoops > 1) {
                rgTrace(&traceWarning, s_alreadySlow);
                return 0;
            }
            rgTrace(&traceError, s_startVectorFailed, startTwid, startDirection);
            if (!updateOptions()->m_isActive) {
                if (!startLoops) {
                    startLoops = 6;
                    rgTrace(&traceDebug, s_goSlow);
                } else if (readNavCdState()) {
                    return -12;
                }
                setOffroadSymbol(s_noStartVector, 1);
                return 0;
            }
        }
        startLoops = 0;
        if (optimizerState() == 0) {
            prepareScout(-2);
            if (zfsc_start_scout(s_function, 22, isFerry, 1)) {
                rgTrace(&traceWarning, s_noScout);
                setOffroadSymbol(s_noScout, 1);
                return 0;
            }
            scoutFailures = 0;
            setOptimizerState(s_scoutStarted, 1);
            if (scoutErrors <= 4)
                setOffroadSymbol(s_scoutStarted, 0);
        }
    }
    if (optimizerState() == 1) {
        if (!isMultipleScout(activeScout()))
            isTunnel = 1;
        error = lookForScout(s_function);
        if (error >= 0) {
            switch (activeScout()) {
            case 5:
            case 23:
                return 0;
            case 6:
            case 24:
                setOptimizerState(s_scoutDone, 3);
                break;
            default:
                error = -2;
                break;
            }
        }
        if (activeScout() == 24 && netLoaderState() != 52) {
            CRouteHandle way;
            way.open(routeWay(0));
            if ((way.flags() & 192) == 192) {
                error = -3;
                rgTrace(&traceInfo, s_illegalManeuver);
                setScoutMode(4);
            }
        }
        if (error < 0) {
            if (error == -1 && ++scoutFailures <= 9)
                return 0;
            rgTrace(&traceWarning, s_scoutError, error, scoutErrors);
            if (scoutErrors > 4)
                setOffroadEntry(s_fiveErrors, 1);
            if (isScenicRoute(currentOptions()) && isRouteTwid(&targetVectors, startTwid, startDirection)) {
                if (positionMode == 4) {
                    rgTrace(&traceInfo, s_noWayAtTarget);
                    setOffroadSymbol(s_noWayAtTarget, 0);
                    if (guidanceState.m_status != 6) {
                        rgTrace(&traceInfo, s_announceTarget);
                        announceTarget();
                        set_new_zf_phase(6);
                    }
                    return 0;
                }
                if (positionMode == 3 && startOffroad()) {
                    rgTrace(&traceInfo, s_arrows1);
                    if (!mustBeQuiet)
                        zfsage_strassennetzverlassen(1);
                    return 0;
                }
                rgTrace(&traceInfo, s_waitForStreet);
            }
            clearCounter(0);
            clearCounter(1);
            rgTrace(&traceInfo, s_tryAgain);
            setOptimizerState(s_scoutFailed, 0);
            resetScout(s_scoutFailed);
            return 0;
        }
    }
    activeScout();
    setOffroadSymbol(s_scoutOk, 0);
    setOffroadEntry(s_scoutOk, 0);
    int optimizer = optimizerState();
    if (optimizer == 2) {
        adoptScoutWay(-1, 3, 1, 0);
        setWayType(routeWay(3), 1);
        isWayChanged = 1;
        requestFullGuidance(2);
        isRouteLost = 0;
        state = 2;
        goto newRoute;
    }
    if (optimizer == 3) {
        if (!isMultipleScout(activeScout())) {
            if (!isFerry && !isOffroad)
                compareWays(&hasTrace, &isNewWay);
            if (isNewWay)
                adoptScoutWay(0, 3, 1, 1);
            isWayChanged = 1;
            requestFullGuidance(2);
            isRouteLost = 0;
            state = 2;
            goto newRoute;
        }
        resetScout(s_multipleTargets);
    }
    optimizer = optimizerState();
    if (optimizer == 4) {
        adoptScoutWay(2, 3, 0, 3);
        requestFullGuidance(1);
    } else if (optimizer == 5) {
        adoptScoutWay(2, 3, 0, 3);
    } else {
        goto checkTmc;
    }
newRoute:
    if (hasTrace)
        traceNewWay();
    if (isNewWay)
        startRoute(guidanceTask());
    rgTrace(&traceDebug, s_initWay);
    currentWay.open(routeWay(3));
    if (isEveryViaActive) {
        rgTrace(&traceInfo, s_activateVias);
        int vias = 0;
        int via = 1;
        for (int i = 0; i < countVias(currentTable()); i++) {
            vias |= via;
            via <<= 1;
        }
        setPassedVias(vias);
    } else {
        setPassedVias(currentWay.kind());
    }
    {
        error = checkScoutWay(&currentWay);
        if (error) {
            rgTrace(&traceProblem, s_checkFailed);
            rgTrace(&traceWarning, s_restartError, error);
            return -17;
        }
        locateRouteStart();
        error = (short)initWay();
        if (error) {
            rgTrace(&traceInfo, s_restartInit, error);
            return -17;
        }
        setRouteValid(routeList(), 1);
        routeWork.setState(3);
        if (hasTrace) {
            routeCut.m_isActive = 0;
            if (guidanceState.m_status == 15)
                cutByName();
            else if (guidanceState.m_status == 16)
                cutByDistance();
            if (routeCut.m_isActive) {
                int last = routeCut.m_index;
                int from = routeWay(3);
                copyWayPart(routeWay(3), from, 0, last);
                traceNewWay();
                currentWay.open(routeWay(3));
                locateRouteStart();
                error = (short)initWay();
                if (error)
                    return error;
                routeWork.setState(3);
            }
        }
        currentElement = 0;
        isNewRoute = 1;
        zfso_reset();
        applyOptions(updateOptions());
        updatePosition(0);
        int flags = currentWay.flags();
        if (hasFlag(flags, 1)) {
            if (!hasFlag(flags, 32) && routeWork.hasDynaps()) {
                rgTrace(&traceDebug, s_tmcNotUsed);
                routeWork.setDynaps(0);
                routeWork.restart(3);
            } else if (hasFlag(flags, 32) && !routeWork.hasDynaps()) {
                rgTrace(&traceWarning, s_tmcNotWanted);
            }
        }
        startTimer(routeWork.hasDynaps());
        routeReason = 1;
        if (state && isMediumKnown())
            routeReason = 4;
        else if (state == 1)
            routeReason = 0;
        if (state) {
            if (zfsc_scout_istmc(activeScout()) && !tmcCompareState)
                setDynapsActive(2);
            setDynapsTimer(0);
            resetScout(s_newWayDone);
        }
        setOptimizerState(s_wayOk, 6);
        if (isNewWay) {
            restartGuidance(guidanceList());
            applyNavigation(navigationOptions());
        }
        if (isJamKnown())
            lastJam = -1;
        if (isNewWay)
            openTarget();
        tracedTwid = 0;
        tracedDistance = -1;
    }
checkTmc:
    if (tmcCompareState == 1)
        compareTmcTime();
    if (isNetworkLeavingAllowed(currentOptions()) && optimizerState() == 12)
        watchNetwork();
    state = (short)sorge_fuer_so_und_route(isNewRoute);
    if (state)
        goto newRoute;
    return 0;
}
