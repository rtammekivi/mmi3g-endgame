/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memcpy=0x08049910 abs=0x0804cdac strcmp=0x0804bcd4 __movstrSI12_i4=0x0804d180 atoi=0x0804c9d8 */
#include "mmiMostJob.h"
#include "mmiMostLocin.h"

typedef struct SMostStartRequest {
    int m_id;
    int m_isUpdated;
    STmcPosition m_position;
    const char *m_country;
    const char *m_city;
    const char *m_street;
    const char *m_crossing;
    const SMostLocationEntry *m_streetAddition;
    SMostLocin m_locin;
} SMostStartRequest;

typedef struct SCrossingLink {
    STmcPosition m_position;
    int m_id;
    STmcPosition m_end;
    int m_28[10];
} SCrossingLink;

typedef struct SStartCandidate {
    int m_id;
    STmcPosition m_start;
    STmcPosition m_end;
    int m_startDistance;
    int m_endDistance;
    short m_angle;
} SStartCandidate;

enum { DIRECTION_ENTRY = 259, START_LIST = 60, START_ORDER = 128, MAX_NAMES = 50, MAX_CANDIDATES = 4 };

extern const char s_file[] __asm__("s_09a21698");
extern const char s_cancel[] __asm__("s_09a21714");
extern const char s_line[] __asm__("s_09a21728");
extern const char s_wrongOrder[] __asm__("s_09a21794");
extern const char s_job[] __asm__("s_09a217a0");
extern const char s_noJob[] __asm__("s_09a217b0");
extern const char s_position[] __asm__("s_09a217c0");
extern const char s_invalid[] __asm__("s_09a217dc");
extern const char s_updateError[] __asm__("s_09a217f8");
extern const char s_noJunction[] __asm__("s_09a21808");
extern const char s_noStart[] __asm__("s_09a21824");
extern const char s_start[] __asm__("s_09a2183c");
extern const char s_full[] __asm__("s_09a21860");
extern const char s_mainPage[] __asm__("s_09a2186c");

int absolute(int value) __asm__("abs");
void *memcpy(void *target, const void *source, unsigned size);
int atoi(const char *text);
int compareText(const char *first, const char *second) __asm__("strcmp");
SMostStartRequest *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
int findSegments(const STmcPosition *position, int width, int height, int *segments, int amount, int options, int time)
    __asm__("FUN_08ed4830");
int readSegmentName(unsigned segment, int *name) __asm__("FUN_0827539c");
int readFullName(int name, char *text) __asm__("FUN_08279de8");
int storeTwids(int number, int count, const int *twids) __asm__("FUN_08ed3c84");
int mostSaveLocation(SMostContext *context) __asm__("FUN_08ef505c");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
int mostSearchLocation(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09396c38");
int setStartPosition(const STmcPosition *position, short direction) __asm__("FUN_08ee0aec");

int findTwids(const STmcPosition *position, int width, int height, int *segments, int amount, int options)
    __asm__("FUN_08ed489c");
int mostIsStreet(int name) __asm__("FUN_08ef3034");
int mostSelectName(SMostLocin *locin, const char *name, const SMostLocationEntry *addition, int *id) __asm__("FUN_08ef3154");
int readSimilarNames(int list, void *filter, int name, int *names, int size) __asm__("FUN_08eda904");
int readFirstListName(void *list, const char *text, int flags, int *name) __asm__("FUN_08f48984");
int nextListName(void *list, int (*filter)(int name)) __asm__("FUN_08ed8894");
int isVectorValid(int vector) __asm__("FUN_08282790");
int findCrossing(STmcPosition *position, int first, int second, int third, const int *names, int count, const int *crossings,
    int crossingCount) __asm__("FUN_08ed8de4");
int findFirstLink(int *search, SCrossingLink *link, int name) __asm__("FUN_08272024");
int findNextLink(int *search, SCrossingLink *link) __asm__("FUN_08271dbc");
void getWayEnd(const STmcPosition *from, const STmcPosition *to, int *distance, short *heading) __asm__("FUN_0827c708");
int getPointDistance(const STmcPosition *first, const STmcPosition *second) __asm__("FUN_0827c6ac");
void pointOnSegment(const STmcPosition *start, const STmcPosition *end, int length, int offset, STmcPosition *point)
    __asm__("FUN_0827c844");

int mostSetPosition(SMostOwner *owner, SMostEvent *event) __asm__("FUN_093994b8");
int mostOnStartCrossing(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09399738");
int mostOnStartFound(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09399fb4");

static inline int readOrder(SMostOwner *owner, SMostEvent *event)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostStartRequest);
    SMostStartRequest *request = getEventData(event->m_24, sizeof(SMostStartRequest));
    int result = 0;
    if (mostInitLocin(&owner->m_context->m_location, owner->m_context->m_2988, &request->m_locin, 3)) {
        navTrace(&mostError, s_file, 102, -1024);
        result = -1024;
    }
    request->m_id = 0;
    if (mostSaveLocation(owner->m_context) < 0)
        result = -1;
    if (context->m_order->m_type == START_ORDER) {
        if (request->m_id)
            mostSendText(owner, context->m_order->m_type, request->m_id, -1, s_cancel);
        request->m_id = context->m_order->m_id;
    }
    return result;
}

int mostSetPosition(SMostOwner *owner, SMostEvent *event)
{
    SMostJob job;
    SMostContext *context = owner->m_context;
    void *data = event->m_24;
    event->m_size = sizeof(SMostStartRequest);
    SMostStartRequest *request = getEventData(data, sizeof(SMostStartRequest));
    if (readOrder(owner, event)) {
        navTrace(&mostError, s_line, 133, s_wrongOrder);
        return -3;
    }
    request->m_isUpdated = 0;
    mostReadGeoPosition(&request->m_position, &context->m_location);
    context->m_isTracked = context->m_order->m_tracking & 0xff;
    request->m_country = mostFindEntry(&context->m_location, 1, 0, 0);
    request->m_city = mostFindEntry(&context->m_location, 2, 0, 0);
    request->m_street = mostFindEntry(&context->m_location, 3, 0, &request->m_streetAddition);
    request->m_crossing = mostFindEntry(&context->m_location, 4, 0, 0);
    if (request->m_position.m_x || request->m_position.m_y) {
        initJob(&job, owner, event, s_job, 4, 2);
        job.m_position = request->m_position;
        job.m_hasPosition = 1;
        job.m_84 = 392;
        job.m_88 = 5080;
        if (startJob(jobQueue, &job) != 1) {
            navTrace(&mostError, s_file, 157, s_noJob);
            return -3;
        }
        navTrace(&mostInfo, s_position, request->m_position.m_x, request->m_position.m_y);
        return 0;
    }
    if (!request->m_country || !request->m_city || !request->m_street || !request->m_crossing) {
        navTrace(&mostWarning, s_invalid);
        return -3;
    }
    context->m_9360 = 0x1000000;
    context->m_9364 = 392;
    mostSearchLocation(owner, event, 0);
    return 0;
}

static inline int saveStart(SMostOwner *owner, SMostEvent *event)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostStartRequest);
    SMostStartRequest *request = getEventData(event->m_24, sizeof(SMostStartRequest));
    const char *text = mostFindEntry(&context->m_location, DIRECTION_ENTRY, 0, 0);
    int direction = 0;
    if (text)
        direction = (atoi(text) * 360 + 23168) / 256;
    if (context->m_isTracked && !setStartPosition(&request->m_position, direction)) {
        navTrace(&mostWarning, s_file, 203, direction);
        request->m_position = tmcNoPosition;
    }
    context->m_startPosition = request->m_position;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 213, s_full);
        return -4;
    }
    result->m_id = request->m_id;
    result->m_type = 130;
    result->m_values[0] = 1;
    mostSendResult(owner);
    request->m_id = 0;
    openPage(owner, 0, s_mainPage);
    return 0;
}

static inline int startAtCrossing(SMostOwner *owner, SMostEvent *event)
{
    int names[MAX_NAMES];
    int crossings[MAX_NAMES];
    STmcPosition position;
    char text[224];
    char street[224];
    STmcPosition start;
    int search[17];
    SCrossingLink link;
    SStartCandidate candidates[MAX_CANDIDATES];
    short startHeading;
    short endHeading;
    int startDistance;
    int endDistance;
    int segment;
    int name;
    SMostContext *context = owner->m_context;
    void *data = event->m_24;
    event->m_size = sizeof(SMostStartRequest);
    SMostStartRequest *request = getEventData(data, sizeof(SMostStartRequest));
    const char *offset = mostFindEntry(&context->m_location, 123, 0, 0);
    int direction;
    int distance;
    if (offset || (offset = mostFindEntry(&context->m_location, 122, 0, 0)))
        distance = atoi(offset) * 10;
    else
        distance = 0;
    const char *value = mostFindEntry(&context->m_location, DIRECTION_ENTRY, 0, 0);
    if (value) {
        direction = (atoi(value) * 360 + 23168) / 256;
    } else {
        direction = 0;
        distance = 0;
    }
    if (mostSelectName(&request->m_locin, request->m_street, request->m_streetAddition, names) != 1) {
        navTrace(&mostError, s_line, 282, request->m_street);
        return -3;
    }
    int count = readSimilarNames(request->m_locin.m_list, request->m_locin.m_filter, names[0], names, MAX_NAMES);
    if (count <= 0) {
        navTrace(&mostWarning, s_file, 287, count);
        count = 1;
    }
    if (readFirstListName(context->m_2988, request->m_crossing, 0, crossings)) {
        navTrace(&mostError, s_line, 292, request->m_crossing);
        return -3;
    }
    int crossingCount = 0;
    if (!mostIsStreet(crossings[crossingCount])) {
        crossings[crossingCount] = nextListName(context->m_2988, mostIsStreet);
        if (!isVectorValid(crossings[crossingCount])) {
            navTrace(&mostError, s_line, 298, request->m_crossing);
            return -3;
        }
        if (readFullName(crossings[crossingCount], text)) {
            navTrace(&mostError, s_line, 299, request->m_crossing);
            return -3;
        }
        if (compareText(text, request->m_crossing)) {
            navTrace(&mostError, s_line, 300, request->m_crossing);
            return -3;
        }
    }
    crossingCount++;
    for (; crossingCount < MAX_NAMES; crossingCount++) {
        crossings[crossingCount] = nextListName(context->m_2988, mostIsStreet);
        if (!isVectorValid(crossings[crossingCount]))
            break;
        if (readFullName(crossings[crossingCount], text)) {
            navTrace(&mostError, s_file, 307, crossings[crossingCount]);
            break;
        }
        if (compareText(text, request->m_crossing))
            break;
    }
    if (findCrossing(&position, 0, 0, 0, names, count, crossings, crossingCount)) {
        navTrace(&mostError, s_line, 312, s_noJunction);
        return -3;
    }
    if (distance) {
        int amount = 0;
        int i;
        for (i = 0; i < count; i++) {
            for (int isMissing = findFirstLink(search, &link, names[i]); !isMissing && amount < MAX_CANDIDATES;
                 isMissing = findNextLink(search, &link)) {
                getWayEnd(&link.m_position, &position, &startDistance, &startHeading);
                getWayEnd(&link.m_end, &position, &endDistance, &endHeading);
                if ((startDistance <= distance && endDistance > distance)
                    || (startDistance > distance && endDistance <= distance)) {
                    int angle;
                    if (startDistance < endDistance) {
                        memcpy(&candidates[amount].m_start, &link.m_position, sizeof(STmcPosition));
                        memcpy(&candidates[amount].m_end, &link.m_end, sizeof(STmcPosition));
                        candidates[amount].m_startDistance = startDistance;
                        candidates[amount].m_endDistance = endDistance;
                        angle = absolute(direction - endHeading) % 360;
                    } else {
                        memcpy(&candidates[amount].m_start, &link.m_end, sizeof(STmcPosition));
                        memcpy(&candidates[amount].m_end, &link.m_position, sizeof(STmcPosition));
                        candidates[amount].m_startDistance = endDistance;
                        candidates[amount].m_endDistance = startDistance;
                        angle = absolute(direction - startHeading) % 360;
                    }
                    candidates[amount].m_id = link.m_id;
                    if (angle > 180)
                        angle = absolute(angle - 360);
                    candidates[amount].m_angle = angle;
                    amount++;
                }
            }
        }
        int best = 0;
        for (i = 1; i < amount; i++) {
            if (candidates[i].m_angle < candidates[best].m_angle)
                best = i;
        }
        pointOnSegment(&candidates[best].m_start, &candidates[best].m_end,
            getPointDistance(&candidates[best].m_start, &candidates[best].m_end), distance - candidates[best].m_startDistance,
            &start);

        if (context->m_isTracked && !setStartPosition(&start, direction)) {
            navTrace(&mostWarning, s_file, 393, direction);
            start = tmcNoPosition;
        }
        context->m_startPosition = start;
    } else {
        if (context->m_isTracked && !setStartPosition(&position, direction)) {
            navTrace(&mostWarning, s_file, 413, direction);
            position = tmcNoPosition;
        }
        context->m_startPosition = position;
    }
    if (findTwids(&context->m_startPosition, 200, 200, &segment, 1, 0) <= 0) {
        navTrace(&mostWarning, s_noStart);
    } else {
        if (!readSegmentName(segment & 0xffff7ffe, &name) && !readFullName(name, street))
            navTrace(&mostInfo, s_start, 0, street);
        storeTwids(START_LIST, 1, &segment);
    }
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 452, s_full);
        return -4;
    }
    result->m_id = request->m_id;
    result->m_type = 130;
    result->m_values[0] = 1;
    mostSendResult(owner);
    request->m_id = 0;
    openPage(owner, 0, s_mainPage);
    return 0;
}

int mostOnStartCrossing(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    void *data = event->m_24;
    event->m_size = sizeof(SMostStartRequest);
    SMostStartRequest *request = getEventData(data, sizeof(SMostStartRequest));
    if (!answer || answer->m_value) {
        navTrace(&mostError, s_line, 473, s_updateError);
        return -3;
    }
    request->m_isUpdated = 1;
    return startAtCrossing(owner, event);
}

int mostOnStartFound(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    char text[224];
    int segment;
    int name;
    void *data = event->m_24;
    event->m_size = sizeof(SMostStartRequest);
    SMostStartRequest *request = getEventData(data, sizeof(SMostStartRequest));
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
    if (findSegments(&request->m_position, 200, 200, &segment, 1, 0, 60) <= 0) {
        navTrace(&mostWarning, s_noStart);
        return -3;
    }
    if (!readSegmentName(segment & 0xffff7ffe, &name) && !readFullName(name, text))
        navTrace(&mostInfo, s_start, 0, text);
    storeTwids(START_LIST, 1, &segment);
    owner->m_context->m_startSegment = segment;
    return saveStart(owner, event);
}
