/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc memcpy=0x08049910 strcpy=0x08048cd0 strtol=0x0804a400 */
#include "mmiMostJob.h"

typedef struct SMostStart {
    int m_0[4];
    int m_state;
    STmcPosition m_position;
    int m_segment;
} SMostStart;

typedef struct SMostRoute {
    int m_id;
    int m_4;
    int m_8;
    int m_handle;
    int m_16;
    STmcPosition m_position;
    int m_32;
    int m_36;
    short m_40;
    STmcPosition m_startPosition;
    short m_56;
    short m_58;
    short m_isStarted;
    int m_options;
    short m_serial;
    int m_trip;
    int m_segment;
    int m_flags;
    int m_84;
    char m_88;
    char m_89;
    short m_90;
    int m_92;
} SMostRoute;

typedef struct SMostBasket {
    unsigned short m_serial;
    int m_kind;
    int m_value;
    int m_12;
} SMostBasket;

typedef struct SMostGuidanceState {
    short m_serial;
    int m_state;
    short m_isActive;
    short m_10;
    short m_answered;
    char m_14[8];
    short m_isJammed;
    char m_24[48];
    int m_details[60];
} SMostGuidanceState;

typedef struct SMostRouteTarget {
    char m_0[28];
    STmcPosition m_position;
    char m_40[40];
} SMostRouteTarget;

typedef struct SMostRouteLink {
    int m_values[4];
} SMostRouteLink;

typedef struct SMostLinkPosition {
    STmcPosition m_position;
    int m_12;
    STmcPosition m_end;
    int m_28[9];
    short m_heading;
    short m_66;
} SMostLinkPosition;

typedef struct SMostRouteHandle {
    int m_values[222];
} SMostRouteHandle;

typedef struct SMostPositionBasket {
    int m_state;
    STmcPosition m_position;
    char m_16[14];
    short m_heading;
    char m_32[60];
} SMostPositionBasket;

typedef struct SCurrentCountry {
    int m_0[5];
    int m_heading;
    int m_distance;
} SCurrentCountry;

typedef struct SMostProgress {
    int m_id;
    int m_type;
    int m_8;
    int m_handle;
    int m_distance;
    int m_targetDistance;
    int m_time;
    int m_direction;
    int m_32[2];
} SMostProgress;

typedef struct SMostLinkInfo {
    int m_values[13];
} SMostLinkInfo;

typedef struct SChunkList {
    int m_values[17];
} SChunkList;

typedef struct SMostSegment {
    int m_0[2];
    int m_kind;
    int m_12;
    char m_text[128];
} SMostSegment;

typedef struct SMostLinesOrder {
    int m_handle;
    int m_kinds[40];
    int m_amount;
    int m_first;
    int m_172[3];
} SMostLinesOrder;

typedef struct SMostLines {
    int m_id;
    int m_type;
    int m_handle;
    SMostTextList m_texts;
    int m_first;
    int m_amount;
    int m_924[4];
} SMostLines;

typedef struct SMostDetailPage SMostDetailPage;

typedef struct SNavConfiguration {
    int m_0[8];
    int m_loadKind;
} SNavConfiguration;

enum { START_KNOWN = 2, ATTEMPTS = 50, GUIDANCE_BASKET = 5, BASKET_ROUTE = 100, BASKET_JAM = 105 };
enum { STATE_IDLE = 1, STATE_GUIDING, STATE_ARRIVED, STATE_FAILED };
enum { LOAD_NOTHING = 1, LOAD_AREA, LOAD_DESTINATION };
enum { STATE_BASKET = 7, NO_NAME = 0x3ffff, SEGMENT_MASK = 0xffff7ffe, START_LIST = 60 };
enum ERouteChange { CHANGED_INFORMATION = 1, REMOVED_DETAIL, ADDED_DETAIL, CHANGED_ROUTE };

extern short basketSerial __asm__("d_09a605a0");
extern short stopSerial __asm__("d_09a60598");
extern unsigned waitingAmount __asm__("d_09a6059c");
extern short pendingChanges __asm__("d_09da0cf8");
extern const char s_active[] __asm__("s_09a21ae0");
extern const char s_inactive[] __asm__("s_09a21ae4");
extern const char s_predefined[] __asm__("s_09a21ae8");
extern const char s_coloured[] __asm__("s_09a21b08");
extern const char s_cannotStop[] __asm__("s_09a21b28");
extern const char s_stopped[] __asm__("s_09a21b44");
extern const char s_context[] __asm__("s_09a21b60");
extern const char s_file[] __asm__("s_09a21b6c");
extern const char s_jam[] __asm__("s_09a21bd0");
extern const char s_eventAmount[] __asm__("s_09a21be0");
extern const char s_newRoute[] __asm__("s_09a21bf4");
extern const char s_event[] __asm__("s_09a21c04");
extern const char s_addedDetail[] __asm__("s_09a21c14");
extern const char s_removedDetail[] __asm__("s_09a21c2c");
extern const char s_changedInformation[] __asm__("s_09a21c48");
extern const char s_calculation[] __asm__("s_09a21c64");
extern const char s_started[] __asm__("s_09a21c78");
extern const char s_updatePage[] __asm__("s_09a21c80");
extern const char s_watchPage[] __asm__("s_09a21c8c");
extern const char s_line[] __asm__("s_09a21c9c");
extern const char s_full[] __asm__("s_09a21d0c");
extern const char s_lines[] __asm__("s_09a21d24");
extern const char s_lineIndex[] __asm__("s_09a21db4");
extern const char s_number[] __asm__("s_09a21dc4");
extern const char s_separator[] __asm__("s_09a21dc8");
extern const char s_lineName[] __asm__("s_09a21dcc");
extern const char s_status[] __asm__("s_09a21d38");
extern const char s_owner[] __asm__("s_09a21ddc");
extern const char s_noDestination[] __asm__("s_09a21de4");
extern const char s_startTimer[] __asm__("s_09a21e34");
extern const char s_localArea[] __asm__("s_09a21e44");
extern const char s_loadDestination[] __asm__("s_09a21e50");
extern const char s_notLoaded[] __asm__("s_09a21e5c");
extern const char s_startAvailable[] __asm__("s_09a21e84");
extern const char s_startCalculated[] __asm__("s_09a21ea0");
extern const char s_noStart[] __asm__("s_09a21ec0");
extern const char s_nameKinds[] __asm__("s_09a21ed4");
extern const char s_unknown[] __asm__("s_09a21eec");
extern const char s_demoStart[] __asm__("s_09a21ef8");
extern const char s_notTracked[] __asm__("s_09a21f18");
extern const char s_noDemo[] __asm__("s_09a21f2c");
extern const char s_demoOn[] __asm__("s_09a21f40");
extern const char s_demoAnswer[] __asm__("s_09a21f4c");
extern const char s_demoActivated[] __asm__("s_09a21f60");
extern const char s_wrongSegment[] __asm__("s_09a2207c");
extern const char s_noTarget[] __asm__("s_09a22130");
extern const char s_alreadyStopped[] __asm__("s_09a222c8");
extern const char s_stopTimer[] __asm__("s_09a222ec");
extern const char s_notRunning[] __asm__("s_09a222f8");
extern const char s_waited[] __asm__("s_09a22310");
extern const char s_notProcessed[] __asm__("s_09a22324");
extern const char s_requestsFull[] __asm__("s_09a2234c");
extern const char s_demoOff[] __asm__("s_09a22368");
extern const char s_demoOffAnswer[] __asm__("s_09a22374");
extern const char s_demoDeactivated[] __asm__("s_09a2238c");
extern const char s_mainPage[] __asm__("s_09a223ac");
extern const char s_initFailed[] __asm__("s_09a223b8");
extern const char s_invalidSegment[] __asm__("s_09a223d0");
extern const char s_onlyPosition[] __asm__("s_09a223ec");
extern const char s_noPosition[] __asm__("s_09a22428");
extern const char s_noStartVector[] __asm__("s_09a22460");
extern const char s_noDestinationPosition[] __asm__("s_09a22478");
extern const char s_segment[] __asm__("s_09a22494");
extern const char s_processSegment[] __asm__("s_09a2249c");
extern const char s_text[] __asm__("s_09a224ac");
extern const char s_unknownKind[] __asm__("s_09a224b0");
extern const char s_state[] __asm__("s_09a224d0");
extern const char s_noRoute[] __asm__("s_09a224d8");
extern const char s_arrived[] __asm__("s_09a224ec");
extern const char s_leaveState[] __asm__("s_09a22504");
extern const char s_clearStart[] __asm__("s_09a22534");
extern const char s_guidanceTimer[] __asm__("s_09a2254c");
extern const char s_killIgnored[] __asm__("s_09a225d4");
extern const char s_killDelayed[] __asm__("s_09a22608");
extern const char s_killRoute[] __asm__("s_09a2263c");
extern const char s_alreadyKilled[] __asm__("s_09a22678");
extern const char s_killStops[] __asm__("s_09a22690");
extern const char s_stillWorking[] __asm__("s_09a226e0");
extern const char s_stopNow[] __asm__("s_09a22700");
extern const char s_newTrip[] __asm__("s_09a2271c");
extern const char s_startWhileRunning[] __asm__("s_09a22758");
extern const char s_startWhileStopping[] __asm__("s_09a2278c");
extern const char s_newHandle[] __asm__("s_09a227b8");
extern const char s_secondStart[] __asm__("s_09a227ec");
extern const char s_stateChange[] __asm__("s_09a22818");
extern const char s_changeIgnored[] __asm__("s_09a2285c");
extern const char s_changeHandled[] __asm__("s_09a2289c");
extern const char s_wrongOrder[] __asm__("s_09a21f80");
extern const char s_invalidHandle[] __asm__("s_09a21f8c");
extern const char s_noHandleTrip[] __asm__("s_09a21fa4");
extern const char s_emptyTrip[] __asm__("s_09a21fc0");
extern const char s_incompleteTrip[] __asm__("s_09a21fd8");
extern const char s_invalidTrip[] __asm__("s_09a22000");
extern const char s_noTripSegment[] __asm__("s_09a22018");
extern const char s_on[] __asm__("s_09a22030");
extern const char s_off[] __asm__("s_09a22034");
extern const char s_demoMode[] __asm__("s_09a22038");
extern const char s_noCurrentTrip[] __asm__("s_09a22048");
extern const char s_noRestart[] __asm__("s_09a22064");
extern const char s_noCurrentSegment[] __asm__("s_09a22090");
extern const char s_continueGuidance[] __asm__("s_09a220c4");
extern const char s_tripChanged[] __asm__("s_09a220d8");
extern const char s_preventRestart[] __asm__("s_09a22108");
extern const char s_positionAvailable[] __asm__("s_09a2214c");
extern const char s_segmentAvailable[] __asm__("s_09a22168");
extern const char s_useCurrentStart[] __asm__("s_09a22180");
extern const char s_unknownStart[] __asm__("s_09a2219c");
extern const char s_onlySegment[] __asm__("s_09a221b4");
extern const char s_positionCalculated[] __asm__("s_09a221d4");
extern const char s_cannotCalculate[] __asm__("s_09a221f8");
extern const char s_onlyStartPosition[] __asm__("s_09a22224");
extern const char s_startSegment[] __asm__("s_09a22250");
extern const char s_startPosition[] __asm__("s_09a2226c");
extern const char s_startJob[] __asm__("s_09a22290");
extern const char s_noJob[] __asm__("s_09a2229c");
extern const char s_loadPosition[] __asm__("s_09a222ac");
extern const char s_route[] __asm__("s_09a22558");
extern const char s_reached[] __asm__("s_09a22564");
extern const char s_leaveIdle[] __asm__("s_09a22578");
extern const char s_nextDestination[] __asm__("s_09a2259c");
extern const char s_restartTimer[] __asm__("s_09a225bc");
extern const SMostDetailPage detailPage __asm__("s_09a22c0c");
extern unsigned systemState __asm__("d_09d11b3c");
extern const SNavConfiguration navConfiguration __asm__("d_098749ac");

void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
char *strcpy(char *target, const char *source);
long strtol(const char *text, char **end, int base);
int assertFailed(const char *condition, const char *file, int level, int line) __asm__("FUN_08e787bc");
short readCurrentPosition(int *segment, STmcPosition *position, int caller, int timeout) __asm__("FUN_08eabf00");
int stopGuidance(void) __asm__("FUN_081fcd30");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");
void mostSendTripInfo(SMostOwner *owner, int first, int second, int third, int fourth) __asm__("FUN_08ef5dd8");
int writeBasket(int basket, const void *data, unsigned size) __asm__("FUN_08e82b04");
int updateRouteLines(int mode) __asm__("FUN_08ed22d4");
int stopTimer(SMostOwner *owner, SMostEvent *event, const char *name) __asm__("FUN_0938d0a4");
int startTimer(SMostOwner *owner, SMostEvent *event, const char *name, int time, int value) __asm__("FUN_0938d140");
SMostRoute *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
int readUsage(int number, int *usage) __asm__("FUN_08ecc86c");
int loadColouredLists(void) __asm__("FUN_08ef7320");
int journeyId(void) __asm__("FUN_08ed611c");
int linkDestinations(int from, int to, int option) __asm__("FUN_08ed099c");
int currentTripIndex(void) __asm__("FUN_08ed1008");
int currentTrip(void) __asm__("FUN_08ed0fb8");
int segmentCount(int trip) __asm__("FUN_08ed1098");
void startGuidance(unsigned short handle, unsigned char segment, unsigned short mode) __asm__("FUN_081fccf0");
unsigned takeChanges(short *added, short *removed, short *unread) __asm__("FUN_08ed2c64");
int getRouteLineRange(short *count, short *first) __asm__("FUN_08ed2080");
void mostSendAnswer(SMostOwner *owner, int first, int second) __asm__("FUN_08ef6298");
void *createNameTable(int type, int size) __asm__("FUN_08edb474");
short stepRouteLine(short line, int step) __asm__("FUN_08ed20bc");
int getRouteLine(short line, int *distance, short *flags) __asm__("FUN_08ed2cb0");
int getRouteLineName(short line, char *text, void *table, int size, int a, int b, int c, const char *separator, int d, int e,
    const char *unknown) __asm__("FUN_08ed2d3c");
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int setUserState(int state) __asm__("FUN_08ef9fa0");
int readBasket(int basket, void *data, unsigned size) __asm__("FUN_08e82bdc");
int getBasketCounter(int basket) __asm__("FUN_08e82c70");
int navigationState(void) __asm__("FUN_082b9448");
void initDetails(void *details) __asm__("FUN_082083f4");
int readTarget(int number, SMostRouteTarget *target) __asm__("FUN_08ecb728");
unsigned nearestTarget(int number, const STmcPosition *position) __asm__("FUN_08ecbb20");
int readSegmentLink(unsigned segment, unsigned direction, SMostRouteLink *link) __asm__("FUN_082731a4");
int getLinkDistance(const SMostRouteLink *link, SMostLinkInfo *info, const STmcPosition *position, STmcPosition *nearest)
    __asm__("FUN_08ed8e64");
int isValidId(int id) __asm__("FUN_08282790");
int readSegmentName(unsigned segment, const char *kinds, int fallback, int *name) __asm__("FUN_08274c50");
int readFullName(int name, char *text) __asm__("FUN_08279de8");
int storeTwids(int number, int count, const int *twids) __asm__("FUN_08ed3c84");
int startSegment(int trip, int segment, int isActivated) __asm__("FUN_08ed0eac");
int kdvVersion(void) __asm__("FUN_08ed5fd8");
int resetTargets(void) __asm__("FUN_08ed20ec");
int deleteTarget(int number) __asm__("FUN_08ecb8b0");
void waitForStart(int seconds) __asm__("FUN_08ed6000");
const char *getModemText(const char *text, int size) __asm__("FUN_08e8542c");
int showDetail(SMostOwner *owner, const SMostDetailPage *page) __asm__("FUN_0938d238");
void mostPrepareJob(int options, int (*onWaiting)(void)) __asm__("FUN_09392440");
int mostKillRoute(SMostOwner *owner, int handle, int id) __asm__("FUN_09394000");
int mostChangeTrip(SMostOwner *owner) __asm__("FUN_0939407c");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
int mostStartTargetSearch(SMostOwner *owner, SMostEvent *event, const char *name, int size, int isShort) __asm__("FUN_08ef9c4c");
int mostStartCheck(SMostOwner *owner, SMostEvent *event, const char *name) __asm__("FUN_08ef9da0");

unsigned atomic_set_value(unsigned *value, unsigned bits) __asm__("FUN_0804b36c");
int getArea(int x, int y) __asm__("FUN_0827fe68");
void initChunkList(SChunkList *list, int chunk) __asm__("FUN_08ea9080");
int getChunkCount(const SChunkList *list) __asm__("FUN_08ea92a0");
const short *getChunks(const SChunkList *list) __asm__("FUN_08ea92d4");
int areChunksLoaded(int group, int count, const short *chunks) __asm__("FUN_08ebdb94");
int isTripAvailable(int trip) __asm__("FUN_08ed12e8");

void openRoute(SMostRouteHandle *handle) __asm__("FUN_08ecdb84");
int isRouteInvalid(SMostRouteHandle *handle) __asm__("FUN_08ecce40");
int getRouteTime(SMostRouteHandle *handle) __asm__("FUN_08ecf7fc");
int getRouteDistance(SMostRouteHandle *handle) __asm__("FUN_08ecf904");
int getPointDistance(const STmcPosition *first, const STmcPosition *second) __asm__("FUN_0827c6ac");
int projectOnSegment(const STmcPosition *start, const STmcPosition *end, const STmcPosition *position, STmcPosition *nearest,
    int *offset) __asm__("FUN_0827c870");
void getWayEnd(const STmcPosition *from, const STmcPosition *to, int *distance, unsigned short *heading) __asm__("FUN_0827c708");
int readSegment(unsigned segment, unsigned direction, SMostLinkPosition *link) __asm__("FUN_082731d4");
int relativeAngle(short angle, short heading) __asm__("FUN_08e80df8");
const SCurrentCountry *getCurrentCountry(void) __asm__("FUN_08ed0858");

int setModemLines(int lines) __asm__("FUN_0939a5b0");
int clearModemLines(int lines) __asm__("FUN_0939a5dc");
int findStartSegment(const STmcPosition *position) __asm__("FUN_0939a660");
int mostReadStart(const SMostStart *start, int *segment, STmcPosition *position) __asm__("FUN_0939a608");
unsigned short nextBasketSerial(void) __asm__("FUN_0939a678");
void mostStartGuidance(SMostOwner *owner, SMostEvent *event, int options) __asm__("FUN_0939a6a0");
int mostStopGuidance(void) __asm__("FUN_0939a814");
int mostSetJam(SMostOwner *owner, SMostRoute *route, int length) __asm__("FUN_0939a88c");
int mostSendRouteInfo(SMostOwner *owner) __asm__("FUN_0939a940");
int mostInitRoute(SMostOwner *owner, SMostEvent *event, int isNew) __asm__("FUN_0939aa8c");
int mostUpdateRouteInfo(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939ab5c");
int mostSendRouteLines(SMostOwner *owner) __asm__("FUN_0939ac8c");
int mostOnJobsReady(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_0939b01c");
int mostLoadDestination(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939b16c");
int mostOnStartSegment(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_0939b220");
int mostStartRoute(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939b414");
int mostStopRoute(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939ba50");
int mostAnswerStop(SMostOwner *owner) __asm__("FUN_0939bb34");
int mostLeaveGuidance(SMostOwner *owner, SMostEvent *event, int isLast) __asm__("FUN_0939bbb0");
int mostStartNextSegment(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939be7c");
int mostSendDestinationPosition(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939c1f4");
int mostSetDeviation(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939c3a8");
int mostUpdateProgress(SMostOwner *owner, SMostEvent *event, const SMostGuidanceState *state) __asm__("FUN_0939c578");
int mostCheckGuidance(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939c6c8");
int mostSendProgress(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939c89c");
int mostOnKillRoute(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939d098");
int mostCheckStop(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939d1c4");
int mostOnNewTrip(SMostOwner *owner) __asm__("FUN_0939d240");
int mostRestartGuidance(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939d2bc");
int mostOnStateChange(SMostOwner *owner) __asm__("FUN_0939d3c4");

static inline int isInformationChanged(unsigned changes)
{
    return (changes >> CHANGED_INFORMATION) & 1;
}

static inline int isDetailRemoved(unsigned changes)
{
    return (changes >> REMOVED_DETAIL) & 1;
}

static inline int isDetailAdded(unsigned changes)
{
    return (changes >> ADDED_DETAIL) & 1;
}

static inline int isRouteChanged(unsigned changes)
{
    return (changes >> CHANGED_ROUTE) & 1;
}

static inline int isDemo(unsigned options)
{
    return (options >> 1) & 1;
}

int mostReadStart(const SMostStart *start, int *segment, STmcPosition *position)
{
    if (start->m_state == START_KNOWN && (start->m_position.m_x || start->m_position.m_y)) {
        if (position)
            *position = start->m_position;
        if (segment)
            *segment = start->m_segment;
        return 3;
    }
    return readCurrentPosition(segment, position, 0, 50);
}

unsigned short nextBasketSerial(void)
{
    basketSerial++;
    if (basketSerial < 0)
        basketSerial = 0;
    return basketSerial;
}

void mostStartGuidance(SMostOwner *owner, SMostEvent *event, int options)
{
    int usage;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    int isPredefined = 0;
    int isKnown = route->m_16 != 0;
    if (!readUsage(4, &usage))
        isPredefined = usage == 3;
    navTrace(&mostInfo, s_predefined, isPredefined ? s_active : s_inactive);
    if (options != -1) {
        if (!loadColouredLists())
            navTrace(&mostInfo, s_coloured);
        if (mostGlobals.m_memory->m_434664 != journeyId()) {
            options &= ~1;
            mostGlobals.m_memory->m_434664 = journeyId();
        }
        linkDestinations(-2, -2, -1);
        route->m_options = options;
    } else {
        options = route->m_options;
    }
    int mode;
    mostGlobals.m_memory->m_434640 = mostGlobals.m_memory->m_state;
    mode = 0;
    if (options & 1)
        mode = 1;
    if (isKnown)
        mode |= 2;
    if (currentTripIndex() < segmentCount(currentTrip()) - 1)
        mode |= 4;
    if (isDemo(options))
        mode |= 8;
    if (isPredefined)
        mode |= 16;
    startGuidance(route->m_handle, currentTripIndex(), mode);
    route->m_isStarted = 1;
}

int mostStopGuidance(void)
{
    int attempts = 0;
    int serial;
    do {
        attempts++;
        serial = stopGuidance();
        navSleep(2);
    } while (serial < 0 && attempts < ATTEMPTS);
    if (serial < 0) {
        navTrace(&mostWarning, s_cannotStop);
        return -1;
    }
    navTrace(&mostInfo, s_stopped, attempts);
    stopSerial = serial;
    return 0;
}

int mostSetJam(SMostOwner *owner, SMostRoute *route, int length)
{
    SMostBasket basket;
    if (!route)
        assertFailed(s_context, s_file, 0, 1021);
    route->m_flags |= 2;
    mostSendTripInfo(owner, route->m_trip, route->m_flags, route->m_segment, route->m_84);
    basket.m_serial = route->m_serial = nextBasketSerial();
    navTrace(&mostInfo, s_jam, length);
    if (length > 0) {
        basket.m_kind = BASKET_JAM;
        basket.m_value = length * 10;
    } else {
        basket.m_kind = BASKET_ROUTE;
        basket.m_value = 0;
    }
    writeBasket(GUIDANCE_BASKET, &basket, sizeof(basket));
    return 0;
}

int mostSendRouteInfo(SMostOwner *owner)
{
    short count;
    if (owner) {
        int answer = 0;
        unsigned changes = takeChanges(0, 0, 0);
        if (isRouteChanged(changes) || isRouteChanged(pendingChanges)) {
            getRouteLineRange(&count, 0);
            if (count > 0) {
                navTrace(&mostInfo, s_eventAmount, s_newRoute, count);
                pendingChanges &= ~(1 << CHANGED_ROUTE);
                answer = 128;
            } else {
                pendingChanges |= 1 << CHANGED_ROUTE;
            }
        }
        if (isDetailAdded(changes)) {
            navTrace(&mostInfo, s_event, s_addedDetail);
            answer |= 64;
        }
        if (isDetailRemoved(changes)) {
            navTrace(&mostInfo, s_event, s_removedDetail);
            answer |= 64;
        }
        if (isInformationChanged(changes) || isInformationChanged(pendingChanges)) {
            getRouteLineRange(&count, 0);
            if (count > 0) {
                navTrace(&mostInfo, s_eventAmount, s_changedInformation, count);
                answer |= 32;
                pendingChanges &= ~(1 << CHANGED_INFORMATION);
            } else {
                pendingChanges |= 1 << CHANGED_INFORMATION;
            }
        }
        if (answer)
            mostSendAnswer(owner, answer, 1);
    } else {
        pendingChanges = 1 << CHANGED_ROUTE;
    }
    return 0;
}

int mostInitRoute(SMostOwner *owner, SMostEvent *event, int isNew)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    route->m_startPosition = tmcNoPosition;
    route->m_58 = -1;
    route->m_36 = -1;
    route->m_40 = -1;
    route->m_isStarted = 0;
    route->m_flags = 1;
    route->m_84 = 1;
    route->m_options = 0;
    route->m_trip = 0;
    route->m_segment = 0;
    route->m_88 = 0;
    mostSendRouteInfo(0);
    if (isNew) {
        route->m_id = context->m_order->m_id;
        route->m_4 = 0;
        route->m_90 = 0;
        route->m_8 = 0;
        route->m_89 = 0;
        route->m_handle = context->m_order->m_values[0];
        route->m_92 = -1;
        route->m_position = tmcNoPosition;
        route->m_32 = 0;
        route->m_16 = 0;
    }
    return 0;
}

int mostUpdateRouteInfo(SMostOwner *owner, SMostEvent *event)
{
    int state = updateRouteLines(1);
    if (state) {
        navTrace(&mostInfo, s_calculation, s_started);
        stopTimer(owner, event, s_updatePage);
        startTimer(owner, event, s_watchPage, 100, 0);
    } else if (++waitingAmount >= mostGlobals.m_40) {
        waitingAmount = 0;
        mostSendRouteInfo(owner);
    }
    return 0;
}

int mostSendRouteLines(SMostOwner *owner)
{
    short count;
    short first;
    short flags;
    char text[224];
    int distance;
    SMostTextList *texts;
    SMostContext *context = owner->m_context;
    SMostText *previous = 0;
    const SMostLinesOrder *order = (const SMostLinesOrder *)context->m_order->m_values;
    SMostOrder *request = context->m_order;
    SMostLines *result = (SMostLines *)mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 1180, s_full);
        return -4;
    }
    result->m_type = 62;
    result->m_id = context->m_order->m_id;
    texts = &result->m_texts;
    texts->m_flags = 0;
    texts->m_amount = 0;
    getRouteLineRange(&count, &first);
    result->m_first = first;
    result->m_amount = count;
    result->m_handle = request->m_values[0];
    memcpy(result->m_924, &order->m_first, sizeof(result->m_924));
    navTrace(&mostInfo, s_lines, order->m_first);
    if (order->m_first - first >= count) {
        if (order->m_first)
            navTrace(&mostError, s_status, 1203, order->m_first);
    } else if (order->m_first >= first) {
        int i;
        void *table = createNameTable(5, sizeof(text));
        int amount = 40;
        if (order->m_amount < amount)
            amount = order->m_amount;
        short line = stepRouteLine(first, (short)(order->m_first - first));
        navTrace(&mostInfo, s_lineIndex, line);
        for (i = 0, previous = 0; i < amount; i++) {
            switch (order->m_kinds[i]) {
            case 1:
                if (getRouteLine(line, &distance, &flags)) {
                    navTrace(&mostError, s_status, 1223, line);
                    distance = 0;
                }
                distance = (distance + 5) / 10;
                formatText(text, sizeof(text), s_number, distance);
                previous = mostAddText(texts, text, 1, distance, previous);
                previous->m_flags = flags;
                break;
            case 2:
                if (getRouteLineName(line, text, table, sizeof(text), 0, 0, 1, s_separator, 0, 0, 0)) {
                    navTrace(&mostError, s_status, 1237, line);
                    text[0] = 0;
                }
                previous = mostAddText(texts, text, 2, 0, previous);
                navTrace(&mostInfo, s_lineName, text);
                break;
            default:
                navTrace(&mostError, s_status, 1248, order->m_kinds[i]);
            }
        }
    }
    mostSendResult(owner);
    return 0;
}

int mostLoadDestination(SMostOwner *owner, SMostEvent *event)
{
    int error;
    switch (navConfiguration.m_loadKind) {
    case LOAD_NOTHING:
        return mostOnJobsReady(owner, event, 0);
    case LOAD_AREA:
        return mostStartCheck(owner, event, s_localArea);
    case LOAD_DESTINATION:
        error = mostStartTargetSearch(owner, event, s_loadDestination, 72, 1);
        if (error) {
            navTrace(&mostNotice, s_notLoaded, error);
            return mostOnJobsReady(owner, event, 0);
        }
        return 0;
    default:
        return 0;
    }
}

int mostOnStartSegment(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    char text[224];
    int name;
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    name = NO_NAME;
    if (answer) {
        switch (mostCheckAnswer(owner, answer)) {
        default:
            return -4;
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            return 1;
        }
    }
    if (route->m_32) {
        navTrace(&mostInfo, s_startAvailable, route->m_32);
    } else {
        route->m_32 = findStartSegment(&route->m_position);
        if (route->m_32) {
            navTrace(&mostInfo, s_startCalculated, route->m_32);
        } else {
            navTrace(&mostWarning, s_noStart);
            return -3;
        }
    }
    if (!isValidId(name) && readSegmentName(route->m_32 & SEGMENT_MASK, s_nameKinds, NO_NAME, &name)) {
        navTrace(&mostWarning, s_status, 1482, name);
        name = NO_NAME;
    }
    if (isValidId(name)) {
        if (readFullName(name, text)) {
            navTrace(&mostNotice, s_status, 1487, name);
            strcpy(text, s_unknown);
        }
        navTrace(&mostInfo, s_demoStart, 0, text);
    }
    storeTwids(START_LIST, 1, &route->m_32);
    if (!context->m_isTracked) {
        navTrace(&mostInfo, s_notTracked);
        context->m_isTracked = 1;
        if (!route->m_16) {
            navTrace(&mostInfo, s_noDemo);
            route->m_16 = START_KNOWN;
            setModemLines(8);
            navTrace(&mostInfo, s_demoAnswer, getModemText(s_demoOn, 0));
            navTrace(&mostInfo, s_demoActivated);
        }
    }
    return mostLoadDestination(owner, event);
}

static inline short isDemoMode(int state)
{
    return (atomic_set_value(&systemState, 0) & state) != 0;
}

static inline int isFlagClear(unsigned flags, int flag)
{
    return !((flags >> flag) & 1);
}

int mostStartRoute(SMostOwner *owner, SMostEvent *event)
{
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    SMostContext *context = owner->m_context;
    if (mostInitRoute(owner, event, 1)) {
        navTrace(&mostError, s_line, 619, s_wrongOrder);
        return -3;
    }
    if (route->m_handle <= 0 || (route->m_handle & 0xff) > 8) {
        navTrace(&mostError, s_line, 628, s_invalidHandle);
        return -3;
    }
    if (!mostGlobals.m_memory->m_tripStates[(route->m_handle & 0xff) - 1]) {
        navTrace(&mostError, s_line, 631, s_noHandleTrip);
        return -3;
    }
    mostGlobals.m_memory->m_state = route->m_handle & 0xff;
    int trip = (mostGlobals.m_memory->m_state & 0xff) - 1;
    if (mostGlobals.m_memory->m_trips[trip].m_amount <= 0) {
        navTrace(&mostError, s_line, 639, s_emptyTrip);
        return -3;
    }
    if (!mostIsTripComplete(&mostGlobals.m_memory->m_trips[trip])) {
        navTrace(&mostError, s_line, 642, s_incompleteTrip);
        return -3;
    }
    if (!isTripAvailable(trip)) {
        navTrace(&mostError, s_line, 644, s_invalidTrip);
        return -3;
    }
    if (segmentCount(trip) <= 0) {
        navTrace(&mostError, s_line, 646, s_noTripSegment);
        return -3;
    }
    route->m_16 = isDemoMode(8) != 0;
    navTrace(&mostInfo, s_demoMode, route->m_16 ? s_on : s_off);
    route->m_serial = -1;
    if (currentTrip() < 0) {
        navTrace(&mostInfo, s_noCurrentTrip);
        if (isFlagClear(context->m_6948, 0)) {
            navTrace(&mostNotice, s_noRestart);
            context->m_6948 |= 1;
        }
        if (startSegment(trip, 0, 1)) {
            navTrace(&mostError, s_line, 663, s_wrongSegment);
            return -3;
        }
    } else if (currentTripIndex() < 0) {
        navTrace(&mostInfo, s_noCurrentSegment);
        if (isFlagClear(context->m_6948, 0)) {
            navTrace(&mostNotice, s_noRestart);
            context->m_6948 |= 1;
        }
        if (startSegment(trip, 0, 1)) {
            navTrace(&mostError, s_line, 678, s_wrongSegment);
            return -3;
        }
    } else if (currentTrip() == trip) {
        navTrace(&mostInfo, s_continueGuidance);
    } else {
        navTrace(&mostInfo, s_tripChanged);
        if (isFlagClear(context->m_6948, 0)) {
            navTrace(&mostInfo, s_preventRestart);
            context->m_6948 |= 1;
        }
        if (startSegment(trip, 0, 1)) {
            navTrace(&mostError, s_line, 695, s_wrongSegment);
            return -3;
        }
    }
    mostGetProgress(&mostGlobals.m_memory->m_trips[trip], &route->m_trip, &route->m_segment);
    mostSendTripInfo(owner, route->m_trip, route->m_flags, route->m_segment, route->m_84);
    if (route->m_trip <= 0) {
        navTrace(&mostError, s_line, 705, s_noTarget);
        return -4;
    }
    if (!route->m_16 && isFlagClear(context->m_6948, 0))
        return mostOnJobsReady(owner, event, 0);
    resetTargets();
    deleteTarget(START_LIST);
    waitForStart(60);
    clearModemLines(128);
    setModemLines(2);
    if (!context->m_isTracked) {
        if (context->m_startPosition.m_x || context->m_startPosition.m_y) {
            navTrace(&mostInfo, s_positionAvailable);
            route->m_position = context->m_startPosition;
        }
        if (context->m_startSegment & 0x7ffe) {
            navTrace(&mostInfo, s_segmentAvailable);
            route->m_32 = context->m_startSegment;
        }
    }
    if (route->m_16 && !route->m_position.m_x && !route->m_position.m_y) {
        SMostLinkPosition link;
        navTrace(&mostInfo, s_useCurrentStart);
        switch (mostReadStart((const SMostStart *)route, &route->m_32, &route->m_position) & 3) {
        default:
            navTrace(&mostWarning, s_unknownStart);
            route->m_position = tmcNoPosition;
            route->m_32 = 0;
            break;
        case 1:
            navTrace(&mostNotice, s_onlySegment, route->m_32);
            if (!readSegmentLink(route->m_32 & SEGMENT_MASK, route->m_32 & 1, (SMostRouteLink *)&link)) {
                route->m_position = link.m_position;
                navTrace(&mostInfo, s_positionCalculated, route->m_position.m_x, route->m_position.m_y);
            } else {
                route->m_position = tmcNoPosition;
                navTrace(&mostWarning, s_cannotCalculate, route->m_32);
            }
            break;
        case 2:
            navTrace(&mostInfo, s_onlyStartPosition, route->m_position.m_x, route->m_position.m_y);
            route->m_32 = 0;
            break;
        case 3:
            navTrace(&mostInfo, s_startSegment, route->m_32);
            navTrace(&mostInfo, s_startPosition, route->m_position.m_x, route->m_position.m_y);
            break;
        }
    }
    if (route->m_position.m_x || route->m_position.m_y) {
        SChunkList list;
        SMostJob job;
        const STmcPosition *position = &route->m_position;
        initChunkList(&list, getArea(position->m_x, position->m_y));
        int count = getChunkCount(&list);
        if (areChunksLoaded(-1, count, getChunks(&list)) != 1) {
            initJob(&job, owner, event, s_startJob, 4, 2);
            memcpy(&job.m_position, position, sizeof(STmcPosition));
            job.m_hasPosition = 1;
            job.m_84 = 392;
            job.m_88 = 5080;
            if (startJob(jobQueue, &job) != 1) {
                navTrace(&mostError, s_status, 789, s_noJob);
                return -3;
            }
            navTrace(&mostInfo, s_loadPosition, route->m_position.m_x, route->m_position.m_y);
            return 0;
        }
        return mostOnStartSegment(owner, event, 0);
    }
    return mostLoadDestination(owner, event);
}

int mostStopRoute(SMostOwner *owner, SMostEvent *event)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    if (route->m_4) {
        mostSendText(owner, 202, context->m_order->m_id, -1, s_alreadyStopped);
    } else {
        if (navigationState() == 5)
            context->m_6948 &= ~1;
        int error = mostStopGuidance();
        if (error)
            navTrace(&mostError, s_status, 1537, 0);
        route->m_isStarted = 0;
        route->m_4 = context->m_order->m_id;
        route->m_90 = 0;
        startTimer(owner, event, s_stopTimer, 100, 0);
    }
    return 0;
}

int mostAnswerStop(SMostOwner *owner)
{
    SMostContext *context = owner->m_context;
    SMostOrder *result = mostOpenResult(owner);
    if (result) {
        navTrace(&mostNotice, s_notRunning);
        result->m_type = 203;
        result->m_id = context->m_order->m_id;
        result->m_values[0] = 0;
        mostSendResult(owner);
    } else {
        navTrace(&mostError, s_full);
    }
    return 0;
}

static inline int waitForStop(void)
{
    SMostGuidanceState state;
    int attempts = 0;
    if (stopSerial != -1) {
        initDetails(state.m_details);
        do {
            if (readBasket(STATE_BASKET, &state, sizeof(state)) <= 0)
                navTrace(&mostNotice, s_status, 997, 0);
            else if (state.m_state == STATE_IDLE || (unsigned short)stopSerial == state.m_serial)
                break;
            attempts++;
            navSleep(10);
        } while (attempts < ATTEMPTS);
        if (attempts > 0)
            navTrace(&mostNotice, s_waited, attempts * 100);
    }
    if (attempts >= ATTEMPTS)
        navTrace(&mostWarning, s_notProcessed, (unsigned short)stopSerial);
    stopSerial = -1;
    return 0;
}

int mostLeaveGuidance(SMostOwner *owner, SMostEvent *event, int isLast)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    if (route->m_id) {
        SMostOrder *result = mostOpenResult(owner);
        if (!result) {
            navTrace(&mostError, s_line, 1598, s_full);
            return -4;
        }
        result->m_type = 201;
        result->m_id = route->m_id;
        result->m_values[0] = 0;
        mostSendResult(owner);
    }
    if (route->m_isStarted) {
        if (navigationState() == 5)
            context->m_6948 &= ~1;
        if (mostStopGuidance())
            navTrace(&mostError, s_status, 1615, 0);
    }
    waitForStop();
    mostPrepareJob(0, mostStopGuidance);
    SMostOrder *request = mostOpenRequest(owner);
    if (request) {
        memset(request, 0xff, 40);
        request->m_id = 0;
        request->m_type = 268;
        request->m_values[0] = 0;
        request->m_values[1] = route->m_handle;
        mostSendRequest(owner, request);
    } else {
        navTrace(&mostError, s_requestsFull);
    }
    if (isLast) {
        mostSendTripInfo(owner, 0, 0, 0, 0);
        if (route->m_16 == START_KNOWN) {
            navTrace(&mostInfo, s_demoOffAnswer, getModemText(s_demoOff, 0));
            clearModemLines(8);
            navTrace(&mostInfo, s_demoDeactivated);
        }
    }
    mostSendAnswer(owner, 1, 1);
    if (route->m_4) {
        SMostOrder *result = mostOpenResult(owner);
        if (!result) {
            navTrace(&mostError, s_line, 1661, s_full);
            return -4;
        }
        result->m_type = 203;
        result->m_id = route->m_4;
        result->m_values[0] = 0;
        mostSendResult(owner);
    }
    if (route->m_89)
        mostKillRoute(owner, route->m_handle, route->m_8);
    mostGlobals.m_memory->m_434640 = mostGlobals.m_memory->m_state;
    mostGlobals.m_memory->m_state = 0;
    return 0;
}

int mostStartNextSegment(SMostOwner *owner, SMostEvent *event)
{
    char text[224];
    int name;
    int result;
    int trip;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    name = NO_NAME;
    int state = mostGlobals.m_memory->m_state & 0xff;
    trip = state - 1;
    int segment = currentTripIndex() + 1;
    if (segment >= segmentCount(trip)) {
        startSegment(trip, segment, 0);
        openPage(owner, 0, s_mainPage);
        return 0;
    }
    if (mostInitRoute(owner, event, 0)) {
        navTrace(&mostError, s_line, 1708, s_initFailed);
        return -3;
    }
    if (segment < 0) {
        navTrace(&mostError, s_line, 1710, s_invalidSegment);
        return -3;
    }
    if (startSegment(trip, segment, 1)) {
        navTrace(&mostError, s_line, 1712, s_wrongSegment);
        return -3;
    }
    result = mostLeaveGuidance(owner, event, 0);
    mostGlobals.m_memory->m_state = state;
    if (!result) {
        if (kdvVersion() == -1) {
            navTrace(&mostError, s_line, 1724, s_noDestination);
            return -3;
        }
        resetTargets();
        deleteTarget(START_LIST);
        waitForStart(60);
        if (route->m_16) {
            unsigned known = mostReadStart((const SMostStart *)route, &route->m_32, &route->m_position);
            if (known & 1) {
                storeTwids(START_LIST, 1, &route->m_32);
            } else if (isDemo(known)) {
                navTrace(&mostNotice, s_onlyPosition);
                route->m_32 = findStartSegment(&route->m_position);
            } else {
                navTrace(&mostWarning, s_noPosition);
                return -3;
            }
            if (!route->m_32) {
                navTrace(&mostWarning, s_noStartVector);
                return -3;
            }
            if (!isValidId(name) && readSegmentName(route->m_32 & SEGMENT_MASK, s_nameKinds, NO_NAME, &name)) {
                navTrace(&mostWarning, s_status, 1758, name);
                name = NO_NAME;
            }
            if (isValidId(name)) {
                if (readFullName(name, text)) {
                    navTrace(&mostNotice, s_status, 1763, name);
                    strcpy(text, s_unknown);
                }
                navTrace(&mostInfo, s_demoStart, segment, text);
            }
        }
        mostStartGuidance(owner, event, 3);
        mostGetProgress(&mostGlobals.m_memory->m_trips[trip], &route->m_trip, &route->m_segment);
        startTimer(owner, event, s_startTimer, 50, 0);
    }
    mostSendTripInfo(owner, route->m_trip, route->m_flags, route->m_segment, route->m_84);
    if (route->m_trip <= 0) {
        navTrace(&mostError, s_line, 1780, s_noTarget);
        return -4;
    }
    return result;
}

int mostSendDestinationPosition(SMostOwner *owner, SMostEvent *event)
{
    SMostRouteTarget target;
    STmcPosition position;
    STmcPosition start;
    SMostRouteLink link;
    SMostLinkInfo info;
    if (!owner)
        assertFailed(s_owner, s_file, 0, 1788);
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    int distance = -1;
    position = tmcNoPosition;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 1799, s_full);
        return -4;
    }
    readTarget(-2, &target);
    if (target.m_position.m_x || target.m_position.m_y) {
        position = target.m_position;
    } else if (isDemo(mostReadStart((const SMostStart *)route, 0, &start))) {
        unsigned way = nearestTarget(-2, &start);
        if (readSegmentLink(way & SEGMENT_MASK, way & 1, &link))
            navTrace(&mostError, s_status, 1817, way);
        distance = getLinkDistance(&link, &info, &start, &position);
    }
    if (distance < 0)
        navTrace(&mostError, s_status, 1836, distance);
    result->m_id = owner->m_context->m_order->m_id;
    result->m_type = 47;
    if (position.m_x || position.m_y) {
        mostAddPosition(&result->m_texts, &position, 0);
    } else {
        mostClearTexts(&result->m_texts);
        navTrace(&mostWarning, s_noDestinationPosition);
    }
    mostSendResult(owner);
    return 0;
}

static inline int processSegment(SMostOwner *owner, SMostRoute *route, const SMostSegment *segment)
{
    int result;
    char *end;
    if (!segment)
        assertFailed(s_segment, s_file, 0, 1860);
    navTrace(&mostInfo, s_processSegment);
    result = 0;
    if (segment->m_kind == 1) {
        int length = strtol(segment->m_text, &end, 10);
        if (end == segment->m_text || *end) {
            navTrace(&mostNotice, s_status, 1874, 0);
            navTrace(&mostNotice, s_text, segment->m_text);
            result = -1;
        }
        if (length < 0) {
            navTrace(&mostError, s_status, 1876, length);
            length = 0;
            result = -1;
        }
        mostSetJam(owner, route, length);
    } else {
        navTrace(&mostWarning, s_unknownKind);
    }
    return result;
}

int mostSetDeviation(SMostOwner *owner, SMostEvent *event)
{
    if (!owner)
        assertFailed(s_owner, s_file, 0, 1892);
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    int handle = context->m_order->m_values[2];
    switch (context->m_order->m_values[3]) {
    case 2:
        if (processSegment(owner, route, (const SMostSegment *)&owner->m_context->m_order->m_values[4]))
            handle = 0;
        break;
    case 1:
        mostSetJam(owner, route, context->m_order->m_values[4]);
        break;
    case 0:
        mostSetJam(owner, route, 0);
        break;
    default:
        navTrace(&mostError, s_status, 1917, context->m_order->m_values[3]);
    }
    SMostOrder *result = mostOpenResult(owner);
    if (result) {
        result->m_type = 60;
        result->m_id = context->m_order->m_id;
        result->m_values[2] = handle;
        mostSendResult(owner);
    } else {
        navTrace(&mostError, s_full);
    }
    return 0;
}

int mostUpdateProgress(SMostOwner *owner, SMostEvent *event, const SMostGuidanceState *const state)
{
    int trip;
    int segment;
    if (!state)
        assertFailed(s_state, s_file, 0, 1944);
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    int flags = 0;
    int isIdle;
    int number = (mostGlobals.m_memory->m_state & 0xff) - 1;
    mostGetProgress(&mostGlobals.m_memory->m_trips[number], &trip, &segment);
    if (state->m_state == STATE_ARRIVED || route->m_88)
        flags = 4;
    if (route->m_serial < 0) {
        if (state->m_isJammed)
            flags |= 2;
    } else {
        flags |= 2;
        if (route->m_serial == state->m_answered)
            route->m_serial = -1;
    }
    isIdle = 1;
    if (state->m_state) {
        isIdle = 0;
        if (state->m_isActive)
            isIdle = 1;
    }
    if (trip != route->m_trip || segment != route->m_segment || flags != route->m_flags || isIdle != route->m_84) {
        route->m_trip = trip;
        route->m_segment = segment;
        route->m_flags = flags;
        route->m_84 = isIdle;
        mostSendTripInfo(owner, trip, flags, segment, isIdle);
        if (route->m_trip <= 0) {
            navTrace(&mostError, s_line, 1982, s_noTarget);
            return -4;
        }
    }
    return 0;
}

int mostCheckGuidance(SMostOwner *owner, SMostEvent *event)
{
    SMostGuidanceState state;
    if (!owner)
        assertFailed(s_owner, s_file, 0, 1991);
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    int counter = getBasketCounter(STATE_BASKET);
    if (route->m_58 != counter) {
        initDetails(state.m_details);
        route->m_58 = counter;
        readBasket(STATE_BASKET, &state, sizeof(state));
        mostUpdateProgress(owner, event, &state);
        switch (state.m_state) {
        case STATE_FAILED:
            navTrace(&mostWarning, s_noRoute);
            route->m_isStarted = 0;
            openPage(owner, 0, s_mainPage);
            break;
        case STATE_ARRIVED:
            navTrace(&mostNotice, s_arrived);
            route->m_88 = 1;
            route->m_isStarted = 0;
            stopSerial = -1;
            break;
        case STATE_IDLE:
            if (route->m_4) {
                navTrace(&mostInfo, s_leaveState);
                openPage(owner, 0, s_mainPage);
            } else if (route->m_88) {
                route->m_88 = 0;
                showDetail(owner, &detailPage);
            }
            break;
        case STATE_GUIDING:
            if (!owner->m_context->m_isTracked && (owner->m_context->m_startPosition.m_x || owner->m_context->m_startPosition.m_y)) {
                navTrace(&mostInfo, s_clearStart);
                owner->m_context->m_startPosition = tmcNoPosition;
            }
            stopTimer(owner, event, s_startTimer);
            startTimer(owner, event, s_guidanceTimer, 100, 0);
            break;
        }
    }
    return 0;
}

static inline int toDirection(int angle)
{
    return (angle * 256 + 180) / 360 & 0xff;
}

static inline void updateDemoDistance(SMostRoute *route)
{
    STmcPosition position;
    if (!route)
        assertFailed(s_route, s_file, 0, 2070);
    if (isDemo(mostReadStart((const SMostStart *)route, 0, &position))
        && (route->m_36 < 0 || position.m_x != route->m_startPosition.m_x || position.m_y != route->m_startPosition.m_y)) {
        unsigned short heading;
        SMostRouteTarget target;
        SMostLinkPosition link;
        STmcPosition nearest;
        int distance = -1;
        int offset;
        int segment;
        heading = -1;
        route->m_startPosition = position;
        readTarget(-2, &target);
        if (target.m_position.m_x || target.m_position.m_y) {
            getWayEnd(&target.m_position, &position, &distance, &heading);
        } else {
            unsigned way = nearestTarget(-2, &position);
            if (!readSegmentLink(way & SEGMENT_MASK, way & 1, (SMostRouteLink *)&link)) {
                int length = getPointDistance(&link.m_position, &link.m_end);
                int along = projectOnSegment(&link.m_position, &link.m_end, &position, &nearest, &offset);
                if (along < 0)
                    getWayEnd(&link.m_position, &position, &distance, &heading);
                else if (along > length)
                    getWayEnd(&link.m_end, &position, &distance, &heading);
                else
                    getWayEnd(&nearest, &position, &distance, &heading);
            }
        }
        if (heading < 360 && distance > 0) {
            if (mostReadStart((const SMostStart *)route, &segment, &position) & 1) {
                if (readSegment(segment & SEGMENT_MASK, segment & 1, &link))
                    route->m_40 = -1;
                int angle = relativeAngle(heading, link.m_heading);
                heading = angle;
                route->m_40 = toDirection(angle);
            } else {
                route->m_40 = -1;
            }
        } else {
            route->m_40 = -1;
        }
        if (distance > 0)
            route->m_36 = distance;
        else
            route->m_36 = -1;
    }
}

static inline void updateDistance(SMostRoute *route)
{
    STmcPosition position;
    int distance;
    if (!route)
        assertFailed(s_route, s_file, 0, 2169);
    int counter = getBasketCounter(4);
    distance = -1;
    if (route->m_56 != counter) {
        SMostPositionBasket basket;
        route->m_56 = counter;
        if (readBasket(4, &basket, sizeof(basket)) > 0 && basket.m_state > 2) {
            SMostLinkPosition link;
            unsigned short heading;
            SMostRouteTarget target;
            STmcPosition nearest;
            int offset;
            int segment;
            heading = -1;
            readTarget(-2, &target);
            int version = kdvVersion();
            if (version >= 65 && version <= 114) {
                const SCurrentCountry *country = getCurrentCountry();
                distance = country->m_distance;
                route->m_40 = heading = toDirection(country->m_heading);
            } else if (target.m_position.m_x || target.m_position.m_y) {
                getWayEnd(&target.m_position, &basket.m_position, &distance, &heading);
            } else {
                unsigned way = nearestTarget(-2, &basket.m_position);
                if (!readSegmentLink(way & SEGMENT_MASK, way & 1, (SMostRouteLink *)&link)) {
                    int length = getPointDistance(&link.m_position, &link.m_end);
                    int along = projectOnSegment(&link.m_position, &link.m_end, &basket.m_position, &nearest, &offset);
                    if (along < 0)
                        getWayEnd(&link.m_position, &basket.m_position, &distance, &heading);
                    else if (along > length)
                        getWayEnd(&link.m_end, &basket.m_position, &distance, &heading);
                    else
                        getWayEnd(&nearest, &basket.m_position, &distance, &heading);
                }
            }
            if (heading < 360 && distance > 0) {
                mostReadStart((const SMostStart *)route, &segment, &basket.m_position);
                if (basket.m_state > 2) {
                    int angle = relativeAngle(heading, basket.m_heading);
                    heading = angle;
                    route->m_40 = toDirection(angle);
                } else {
                    route->m_40 = -1;
                }
            } else {
                route->m_40 = -1;
            }
        }
    } else {
        distance = route->m_36;
    }
    if (isDemo(mostReadStart((const SMostStart *)route, 0, &position))
        && (position.m_x != route->m_startPosition.m_x || position.m_y != route->m_startPosition.m_y)) {
        SMostRouteTarget target;
        SMostLinkPosition link;
        route->m_startPosition = position;
        readTarget(-2, &target);
        if (target.m_position.m_x || target.m_position.m_y) {
            distance = getPointDistance(&target.m_position, &position);
        } else {
            unsigned way = nearestTarget(-2, &position);
            if (!readSegmentLink(way & SEGMENT_MASK, way & 1, (SMostRouteLink *)&link))
                distance = getLinkDistance((SMostRouteLink *)&link, (SMostLinkInfo *)&link.m_end, &position, 0);
        }
    }
    if (distance > 0)
        route->m_36 = distance;
    else
        route->m_36 = -1;
}

int mostSendProgress(SMostOwner *owner, SMostEvent *event)
{
    SMostRouteHandle handle;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    int time = -1;
    int distance = -1;
    int isMoving = route->m_16 != 0;
    openRoute(&handle);
    if (!isRouteInvalid(&handle)) {
        time = getRouteTime(&handle);
        distance = getRouteDistance(&handle);
    }
    if (isMoving)
        updateDemoDistance(route);
    else
        updateDistance(route);
    int counter = getBasketCounter(STATE_BASKET);
    if (route->m_58 != counter) {
        SMostGuidanceState state;
        initDetails(state.m_details);
        route->m_58 = counter;
        readBasket(STATE_BASKET, &state, sizeof(state));
        mostUpdateProgress(owner, event, &state);
        switch (state.m_state) {
        case STATE_FAILED:
            navTrace(&mostWarning, s_noRoute);
            openPage(owner, 0, s_mainPage);
            break;
        case STATE_ARRIVED:
            navTrace(&mostInfo, s_reached);
            route->m_88 = 1;
            route->m_isStarted = 0;
            stopSerial = -1;
            break;
        case 0:
        case STATE_IDLE:
            stopTimer(owner, event, s_guidanceTimer);
            stopTimer(owner, event, s_updatePage);
            stopTimer(owner, event, s_watchPage);
            if (route->m_4) {
                navTrace(&mostInfo, s_leaveIdle);
                openPage(owner, 0, s_mainPage);
                return 0;
            }
            if (route->m_88) {
                navTrace(&mostInfo, s_nextDestination);
                route->m_88 = 0;
                showDetail(owner, &detailPage);
            } else {
                navTrace(&mostNotice, s_restartTimer);
                startTimer(owner, event, s_startTimer, 50, 0);
            }
            break;
        case STATE_GUIDING:
            break;
        }
    }
    SMostProgress *request = (SMostProgress *)mostOpenRequest(owner);
    if (request) {
        memset(request, 255, sizeof(SMostProgress));
        request->m_id = 0;
        request->m_type = 268;
        request->m_8 = 0;
        request->m_handle = route->m_handle;
        request->m_time = time;
        request->m_distance = distance;
        request->m_targetDistance = route->m_36;
        request->m_direction = route->m_40;
        if (request->m_time < -1)
            request->m_time = -1;
        if (request->m_distance < -1)
            request->m_distance = -1;
        if (request->m_targetDistance < -1)
            request->m_targetDistance = -1;
        mostSendRequest(owner, (SMostOrder *)request);
    } else {
        navTrace(&mostError, s_requestsFull);
    }
    return 0;
}

int mostOnKillRoute(SMostOwner *owner, SMostEvent *event)
{
    if (!owner)
        assertFailed(s_owner, s_file, 0, 2512);
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    int handle = route->m_handle;
    if (owner->m_context->m_order->m_values[0] > 0) {
        if (handle != owner->m_context->m_order->m_values[0]) {
            mostKillRoute(owner, owner->m_context->m_order->m_values[0], owner->m_context->m_order->m_id);
            return 0;
        }
    } else {
        navTrace(&mostNotice, s_killIgnored);
        return 0;
    }
    navTrace(&mostNotice, s_killDelayed);
    navTrace(&mostNotice, s_killRoute, owner->m_context->m_order->m_type, owner->m_context->m_order->m_id);
    if (route->m_89) {
        navTrace(&mostNotice, s_alreadyKilled);
        int id = owner->m_context->m_order->m_id;
        if (id)
            mostSendText(owner, owner->m_context->m_order->m_type, id, -1, s_alreadyKilled);
    } else {
        route->m_89 = 1;
        route->m_8 = owner->m_context->m_order->m_id;
        navTrace(&mostInfo, s_killStops);
        openPage(owner, 0, s_mainPage);
    }
    return 0;
}

int mostCheckStop(SMostOwner *owner, SMostEvent *event)
{
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    navTrace(&mostNotice, s_stillWorking, route->m_90);
    if (route->m_90++ >= 5) {
        navTrace(&mostWarning, s_stopNow);
        openPage(owner, 0, s_mainPage);
    }
    return 1;
}

int mostOnNewTrip(SMostOwner *owner)
{
    if (!owner)
        assertFailed(s_owner, s_file, 0, 2596);
    navTrace(&mostNotice, s_newTrip, owner->m_context->m_order->m_type, owner->m_context->m_order->m_id);
    if (mostChangeTrip(owner))
        return 0;
    openPage(owner, 0, s_mainPage);
    return 1;
}

int mostRestartGuidance(SMostOwner *owner, SMostEvent *event)
{
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    SMostContext *context = owner->m_context;
    navTrace(&mostInfo, s_startWhileRunning);
    if (route->m_4) {
        navTrace(&mostNotice, s_startWhileStopping);
        return 1;
    }
    if (route->m_handle != context->m_order->m_values[0]) {
        navTrace(&mostNotice, s_newHandle, context->m_order->m_values[0], route->m_handle);
        return 1;
    }
    navTrace(&mostInfo, s_secondStart);
    mostStartGuidance(owner, event, -1);
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 2644, s_full);
        return -4;
    }
    result->m_type = 201;
    result->m_id = context->m_order->m_id;
    result->m_values[0] = route->m_handle;
    mostSendResult(owner);
    mostSendAnswer(owner, 128, 1);
    return 0;
}

int mostOnStateChange(SMostOwner *owner)
{
    if (!owner)
        assertFailed(s_owner, s_file, 0, 2660);
    navTrace(&mostInfo, s_stateChange, owner->m_context->m_order->m_values[0]);
    if (owner->m_context->m_order->m_values[0] == 2 && owner->m_context->m_nextState == 2) {
        navTrace(&mostInfo, s_changeIgnored);
        setUserState(2);
        mostSetState(owner, owner->m_context->m_order->m_id, 2, 0);
        return 0;
    }
    navTrace(&mostInfo, s_changeHandled);
    return 1;
}
