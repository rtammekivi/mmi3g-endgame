/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 atoi=0x0804c9d8 */
#include "mmiMostJob.h"

typedef struct SMostStartRequest {
    int m_id;
    int m_isUpdated;
    STmcPosition m_position;
    const char *m_country;
    const char *m_city;
    const char *m_street;
    const char *m_crossing;
    const SMostLocationEntry *m_streetAddition;
    char m_locin[108];
} SMostStartRequest;

enum { DIRECTION_ENTRY = 259, START_LIST = 60, START_ORDER = 128 };

extern const char s_file[] __asm__("s_09a21698");
extern const char s_cancel[] __asm__("s_09a21714");
extern const char s_line[] __asm__("s_09a21728");
extern const char s_wrongOrder[] __asm__("s_09a21794");
extern const char s_job[] __asm__("s_09a217a0");
extern const char s_noJob[] __asm__("s_09a217b0");
extern const char s_position[] __asm__("s_09a217c0");
extern const char s_invalid[] __asm__("s_09a217dc");
extern const char s_noStart[] __asm__("s_09a21824");
extern const char s_start[] __asm__("s_09a2183c");
extern const char s_full[] __asm__("s_09a21860");
extern const char s_mainPage[] __asm__("s_09a2186c");

int atoi(const char *text);
SMostStartRequest *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
int findSegments(const STmcPosition *position, int width, int height, int *segments, int amount, int options, int time)
    __asm__("FUN_08ed4830");
int readSegmentName(unsigned segment, int *name) __asm__("FUN_0827539c");
int readFullName(int name, char *text) __asm__("FUN_08279de8");
int storeTwids(int number, int count, const int *twids) __asm__("FUN_08ed3c84");
int mostInitLocin(const SMostLocation *location, const void *names, void *locin, int mode) __asm__("FUN_08ef74a8");
int mostSaveLocation(SMostContext *context) __asm__("FUN_08ef505c");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
int mostSearchLocation(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09396c38");
int setStartPosition(const STmcPosition *position, short direction) __asm__("FUN_08ee0aec");

int mostSetPosition(SMostOwner *owner, SMostEvent *event) __asm__("FUN_093994b8");
int mostOnStartFound(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09399fb4");

static inline int readOrder(SMostOwner *owner, SMostEvent *event)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostStartRequest);
    SMostStartRequest *request = getEventData(event->m_24, sizeof(SMostStartRequest));
    int result = 0;
    if (mostInitLocin(&owner->m_context->m_location, owner->m_context->m_2988, request->m_locin, 3)) {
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
