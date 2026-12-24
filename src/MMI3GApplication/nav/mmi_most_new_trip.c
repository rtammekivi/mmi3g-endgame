/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 strncpy=0x0804b1ac */
#include "mmiMostJob.h"

typedef struct SMostNewTrip {
    int m_0;
    char m_options[692];
    short m_textKind;
    short m_textType;
    char m_700[8];
    char m_text[32];
    int m_textValue;
    char m_744[16];
    int m_kind;
    int m_source;
    const char *m_name;
    STmcPosition m_position;
    int m_hasPosition;
    STmcPosition m_firstCorner;
    STmcPosition m_secondCorner;
    int m_segment;
    int m_error;
    int m_target;
    int m_via;
    int m_selection;
    char m_832[140];
} SMostNewTrip;

typedef struct SMostChunks {
    short m_amount;
    unsigned short m_chunks[19];
} SMostChunks;

typedef struct SMostPoiSearch {
    int m_values[10];
} SMostPoiSearch;

typedef struct SMostPoiData {
    int m_0[3];
    int m_area;
    int m_16[2];
} SMostPoiData;

typedef struct SMostTrackPoint {
    int m_x;
    int m_y;
    int m_8;
    int m_time;
    int m_16;
    int m_speed;
    int m_heading;
} SMostTrackPoint;

typedef struct STrackPosition {
    int m_x;
    int m_y;
    short m_8;
    short m_scale;
} STrackPosition;

typedef struct STrackPoint {
    int m_time;
    int m_x;
    int m_y;
    short m_12;
    short m_scale;
    short m_16;
    unsigned short m_speed;
    short m_heading;
} STrackPoint;

typedef struct SMostTrackOrder {
    int m_id;
    int m_type;
    int m_8;
    int m_segment;
    int m_amount;
    const SMostTrackPoint *(*m_read)(int index);
} SMostTrackOrder;

typedef struct SMostTripStart {
    int m_0;
    int m_areaAmount;
    char m_8[92];
    short m_areas[2];
} SMostTripStart;

typedef struct SMostDetailPage SMostDetailPage;

enum { OFF_MAP = -2, AREA_AMOUNT = 16, ANY_NAME = 0x3ffff };
enum { NEW_TRIP_ORDER = 128, TRIP_RESULT = 130, TRACK_RESULT = 4030, START_LIST = 60, UNKNOWN_SPEED = 0xffff };

extern const char s_file[] __asm__("s_09a23288");
extern const char s_description[] __asm__("s_09a23300");
extern const char s_entry[] __asm__("s_09a23314");
extern const char s_position[] __asm__("s_09a23324");
extern const char s_line[] __asm__("s_09a23338");
extern const char s_offMap[] __asm__("s_09a233a4");
extern const char s_initNames[] __asm__("s_09a233ac");
extern const char s_noTarget[] __asm__("s_09a233b8");
extern const char s_initPoi[] __asm__("s_09a233cc");
extern const char s_noPoi[] __asm__("s_09a233dc");
extern const char s_noPoiData[] __asm__("s_09a233ec");
extern const char s_poiInCountry[] __asm__("s_09a233f8");
extern const char s_noJob[] __asm__("s_09a23408");
extern const char s_full[] __asm__("s_09a23444");
extern const char s_failed[] __asm__("s_09a23450");
extern const char s_setStart[] __asm__("s_09a23464");
extern const char s_wrongOrder[] __asm__("s_09a234b0");
extern const char s_wrongSegment[] __asm__("s_09a236f8");
extern const char s_noSegment[] __asm__("s_09a23710");
extern const char s_notAdded[] __asm__("s_09a23724");
extern const char s_startSearch[] __asm__("s_09a237a0");
extern const char s_startFailed[] __asm__("s_09a237b0");
extern const char s_colorList[] __asm__("s_09a237d0");
extern const char s_loadFailed[] __asm__("s_09a237e0");
extern const SMostDetailPage detailPage __asm__("s_09a239f4");

SMostNewTrip *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
int showDetail(SMostOwner *owner, const SMostDetailPage *page) __asm__("FUN_0938d238");
int insertSegment(int trip, int position, int target, int viaList, int navOption, int value) __asm__("FUN_08ed1cdc");
int openShortNames(void *list, const unsigned short *names, int count) __asm__("FUN_08f480b0");
void getDestination(STmcPosition *position, int *id, short *chunk, SMostChunks *chunks, int *time) __asm__("FUN_08ebcd60");
int xacNameId(unsigned kind, int area, int number) __asm__("FUN_082828dc");
int getCountry(void) __asm__("FUN_09390b4c");
int getAreaNumber(int area) __asm__("FUN_082827ec");
int startPoiSearch(int mode, int area, int kind, int country, const STmcPosition *position, int radius, SMostPoiSearch *search)
    __asm__("FUN_082833d8");
unsigned findPoi(int mode, int area, const char *name, int flags, int country) __asm__("FUN_08285414");
int readPoiData(unsigned poi, SMostPoiData *data) __asm__("FUN_082854bc");
int isValidId(int id) __asm__("FUN_08282790");
void setTripValid(unsigned trip, int isValid) __asm__("FUN_08ed1240");
void stopGuidance(void) __asm__("FUN_08ef3378");
void setTripJob(unsigned trip, int job) __asm__("FUN_08ed1384");
int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
int initScale(STrackPosition *position) __asm__("FUN_0827c314");
int addTrackPoint(int number, const STrackPoint *point) __asm__("FUN_08ed0438");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
int readStart(SMostTripStart **start) __asm__("FUN_08ef7120");
int mostStartSearch(SMostOwner *owner, SMostEvent *event, const char *name, const short *areas, int amount, int size, int isShort)
    __asm__("FUN_08ef9ac8");
int storeStart(SMostOwner *owner, const void *start) __asm__("FUN_08ef3520");
int findFreeNumbers(int trip, int *target, int *viaList, int *option) __asm__("FUN_08ed1628");
char *strncpy(char *target, const char *source, unsigned size);
int mostStartNameSearch(SMostOwner *owner, SMostEvent *event, const char *name) __asm__("FUN_08ef72e0");
int mostViaType(int type) __asm__("FUN_09393388");
int mostSetRouteOptions(const void *options, int trip) __asm__("FUN_0939383c");
int mostStoreDestination(SMostOwner *owner, int number) __asm__("FUN_08ef3b48");
void mostClearDestination(SMostDestination *destination) __asm__("FUN_08ef2aa0");
int mostAddEntry(SMostDestination *destination, const char *text, int value, int kind) __asm__("FUN_08ef2e78");
int mostSetPosition(SMostDestination *destination, const STmcPosition *position, const STmcPosition *first,
    const STmcPosition *second) __asm__("FUN_08ef2e94");

int mostAddSegment(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939e750");
void mostTraceLocation(const SMostLocation *location) __asm__("FUN_0939e878");
int mostOnAreaLoaded(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_0939e8fc");
int mostFindPoiInCountry(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_0939eacc");
int mostOnTargetLoaded(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_0939ece0");
int mostFinishNewTrip(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939f394");
int mostAddNextDestination(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_0939f4f0");
int mostStartNewTrip(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_093a04c4");
int mostAddTrackPoints(SMostOwner *owner) __asm__("FUN_093a0570");
int mostLoadTripStart(SMostOwner *owner, SMostEvent *event) __asm__("FUN_093a0964");
int mostOnTripStartLoaded(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_093a09d8");

static inline void sendError(SMostOwner *owner, int type, int id, const char *text)
{
    mostSendText(owner, type, id, -1, text);
}

int mostAddSegment(SMostOwner *owner, SMostEvent *event)
{
    event->m_size = sizeof(SMostNewTrip);
    SMostNewTrip *trip = getEventData(event->m_24, sizeof(SMostNewTrip));
    int number = (mostGlobals.m_memory->m_434636 & 0xff) - 1;
    if (mostStoreDestination(owner, trip->m_target)) {
        navTrace(&mostError, s_file, 345, -1);
        return -1;
    }
    if (mostSetRouteOptions(trip->m_options, trip->m_selection)) {
        navTrace(&mostError, s_file, 348, -2);
        return -2;
    }
    int type = mostViaType(mostGlobals.m_memory->m_trips[number].m_entries[trip->m_segment].m_target.m_guidance.m_type);
    if (insertSegment(number, trip->m_segment, trip->m_target, trip->m_via, trip->m_selection, type)) {
        navTrace(&mostError, s_file, 360, -4);
        return -4;
    }
    mostGlobals.m_memory->m_trips[number].m_entries[trip->m_segment++].m_destination = trip->m_target;
    return 0;
}

void mostTraceLocation(const SMostLocation *location)
{
    navTrace(&mostInfo, s_description);
    for (int i = 0; i < 8 && location->m_entries[i].m_kind; i++) {
        const SMostLocationEntry *entry = &location->m_entries[i];
        navTrace(&mostInfo, s_entry, entry->m_kind, entry->m_text, entry->m_value);
    }
    navTrace(&mostInfo, s_position, location->m_1088, location->m_1092);
}

int mostOnAreaLoaded(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    short chunk;
    SMostChunks chunks;
    STmcPosition position;
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostNewTrip);
    SMostNewTrip *trip = getEventData(event->m_24, sizeof(SMostNewTrip));
    int i;
    position = tmcNoPosition;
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
    mostClearDestination(&context->m_destination);
    getDestination(&position, 0, &chunk, &chunks, 0);
    if (chunk == OFF_MAP) {
        navTrace(&mostError, s_line, 840, s_offMap);
        return -2;
    }
    if (chunks.m_amount > AREA_AMOUNT) {
        navTrace(&mostNotice, s_file, 844, chunks.m_amount);
        chunks.m_amount = AREA_AMOUNT;
    }
    if (openShortNames(context->m_2988, chunks.m_chunks, chunks.m_amount)) {
        navTrace(&mostError, s_line, 847, s_initNames);
        return -3;
    }
    for (i = 0; i < chunks.m_amount; i++)
        ((int *)context->m_destination.m_56)[i] = xacNameId(0x80000000, (short)chunks.m_chunks[i], ANY_NAME);
    context->m_destination.m_54 = i;
    mostAddEntry(&context->m_destination, trip->m_name, 0, trip->m_kind);
    mostSetPosition(&context->m_destination, &position, 0, 0);
    if (mostAddSegment(owner, event)) {
        navTrace(&mostError, s_line, 858, s_noTarget);
        return -3;
    }
    showDetail(owner, &detailPage);
    return 0;
}

int mostFindPoiInCountry(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    SMostPoiSearch search;
    SMostPoiData data;
    SMostJob job;
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostNewTrip);
    SMostNewTrip *trip = getEventData(event->m_24, sizeof(SMostNewTrip));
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
    if (startPoiSearch(2, getCurrentArea(), -1, getCountry(), &tmcNoPosition, -1, &search)) {
        navTrace(&mostError, s_line, 896, s_initPoi);
        return -3;
    }
    unsigned poi = findPoi(2, getCurrentArea(), trip->m_name, 0, getCountry());
    if (!isValidId(poi) || (poi & 0xc0000000) != 0xc0000000) {
        navTrace(&mostError, s_line, 901, s_noPoi);
        return -3;
    }
    if (readPoiData(poi, &data)) {
        navTrace(&mostError, s_line, 903, s_noPoiData);
        return -3;
    }
    mostAddEntry(&context->m_destination, trip->m_name, poi, trip->m_kind);
    int area = getAreaNumber(data.m_area);
    initJob(&job, owner, event, s_poiInCountry, 1, 66);
    job.m_84 = 0x2001008;
    job.m_88 = 0x20013d8;
    job.m_area = getCurrentArea();
    job.m_areas[0] = area;
    job.m_areas[1] = -1;
    job.m_80 = 1;
    if (startJob(jobQueue, &job) != 1) {
        navTrace(&mostError, s_line, 917, s_noJob);
        return -4;
    }
    return 0;
}

int mostOnTargetLoaded(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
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
    if (mostAddSegment(owner, event)) {
        navTrace(&mostError, s_line, 927, s_noTarget);
        return -3;
    }
    showDetail(owner, &detailPage);
    return 0;
}

int mostFinishNewTrip(SMostOwner *owner, SMostEvent *event)
{
    event->m_size = sizeof(SMostNewTrip);
    SMostNewTrip *trip = getEventData(event->m_24, sizeof(SMostNewTrip));
    SMostContext *context = owner->m_context;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 1137, s_full);
        return -1;
    }
    result->m_id = trip->m_0;
    result->m_type = TRIP_RESULT;
    int number = (mostGlobals.m_memory->m_434636 & 0xff) - 1;
    if (trip->m_error) {
        navTrace(&mostWarning, s_failed);
        setTripValid(number, 0);
        result->m_values[0] = 0;
        stopGuidance();
        mostGlobals.m_memory->m_tripStates[number] = 0;
        mostGlobals.m_memory->m_trips[number].m_amount = 0;
    } else {
        setTripValid(number, 1);
        result->m_values[0] = mostGlobals.m_memory->m_434636;
        int job = -1;
        if (!context->m_isTracked && (context->m_startSegment & 0x7ffe)) {
            navTrace(&mostInfo, s_setStart);
            job = START_LIST;
        }
        setTripJob((mostGlobals.m_memory->m_434636 & 0xff) - 1, job);
    }
    mostSendResult(owner);
    return 0;
}

int mostStartNewTrip(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostNewTrip);
    SMostNewTrip *trip = getEventData(event->m_24, sizeof(SMostNewTrip));
    if (owner->m_context->m_order->m_type == NEW_TRIP_ORDER) {
        trip->m_0 = context->m_order->m_id;
        trip->m_error = -1;
        trip->m_segment = 0;
        return mostAddNextDestination(owner, event, answer);
    }
    sendError(owner, owner->m_context->m_order->m_type, owner->m_context->m_order->m_id, s_wrongOrder);
    return -3;
}

int mostAddTrackPoints(SMostOwner *owner)
{
    STrackPoint target;
    STrackPosition position;
    SMostContext *context = owner->m_context;
    const SMostTrackOrder *order = (const SMostTrackOrder *)context->m_order;
    int segment = order->m_segment;
    int amount = order->m_amount;
    const SMostTrackPoint *(*read)(int index) = order->m_read;
    int number = (mostGlobals.m_memory->m_434636 & 0xff) - 1;
    SMostOrder *result = mostOpenResult(owner);
    result->m_type = TRACK_RESULT;
    result->m_id = context->m_order->m_id;
    if (segment < 1 || segment > 29) {
        sendError(owner, context->m_order->m_type, context->m_order->m_id, s_wrongSegment);
        return -1;
    }
    int destination = mostGlobals.m_memory->m_trips[number].m_entries[segment - 1].m_destination;
    if (destination < 65 || destination > 114) {
        sendError(owner, context->m_order->m_type, context->m_order->m_id, s_noSegment);
        return -1;
    }
    for (int i = 0; i < amount; i++) {
        const SMostTrackPoint *point = read(i);
        target.m_time = point->m_time;
        target.m_heading = point->m_heading;
        target.m_16 = point->m_8;
        target.m_speed = point->m_speed;
        if (target.m_speed == UNKNOWN_SPEED)
            target.m_speed = 50;
        convertCoordinates(5, point->m_x, point->m_y, 3, &position.m_x, &position.m_y);
        initScale(&position);
        target.m_x = position.m_x;
        target.m_y = position.m_y;
        target.m_scale = position.m_scale;
        if (!addTrackPoint(destination, &target)) {
            sendError(owner, context->m_order->m_type, context->m_order->m_id, s_notAdded);
            return -1;
        }
    }
    mostSendResult(owner);
    return 0;
}

int mostLoadTripStart(SMostOwner *owner, SMostEvent *event)
{
    SMostTripStart *start;
    readStart(&start);
    if (start && mostStartSearch(owner, event, s_startSearch, start->m_areas, start->m_areaAmount, 0, 0)) {
        navTrace(&mostNotice, s_startFailed);
        return -3;
    }
    return 0;
}

int mostOnTripStartLoaded(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    char name[16];
    event->m_size = sizeof(SMostNewTrip);
    SMostNewTrip *trip = getEventData(event->m_24, sizeof(SMostNewTrip));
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
    mostClearDestination(&owner->m_context->m_destination);
    mostAddEntry(&owner->m_context->m_destination, trip->m_832 + 8, 0, 272);
    int number = (mostGlobals.m_memory->m_434636 & 0xff) - 1;
    if (storeStart(owner, trip->m_options + 144)) {
        navTrace(&mostError, s_file, 1519, -1);
        return -1;
    }
    findFreeNumbers(number, 0, &trip->m_via, &trip->m_selection);
    strncpy(name, s_colorList, sizeof(name));
    if (mostStartNameSearch(owner, event, name)) {
        navTrace(&mostNotice, s_loadFailed);
        return -3;
    }
    return 0;
}
