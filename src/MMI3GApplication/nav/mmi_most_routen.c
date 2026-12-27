/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memcpy=0x08049910 strncpy=0x0804b1ac malloc=0x0805e5e0 __movstrSI12_i4=0x0804d180 */
#include "mmiMostOrder.h"

void *memcpy(void *target, const void *source, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
void *malloc(unsigned size);

typedef struct SMostFileSearch {
    int m_0[37];
    int m_size;
} SMostFileSearch;

typedef struct SMostCdmJob {
    int m_0[48];
} SMostCdmJob;

typedef struct SMostSegmentInfo {
    STmcPosition m_position;
    int m_12[14];
} SMostSegmentInfo;

typedef struct SMostColor {
    int m_0[4];
} SMostColor;

typedef struct SMostRoute {
    int m_0;
    int m_amount;
    unsigned m_segment;
    unsigned m_start;
    STmcPosition m_position;
    int m_names[18];
    short m_areas[18];
    SMostColor m_color;
} SMostRoute;

typedef struct SMostDetailPage {
    int m_0[5];
    SMostColor m_color;
    int m_36[2];
} SMostDetailPage;

typedef struct SMostListOrder {
    int m_selection;
    unsigned m_options;
    int m_addition;
    int m_sort;
    int m_limit;
    SMostLocation m_location;
} SMostListOrder;

typedef struct SMostRouteFilter {
    int m_0[4];
} SMostRouteFilter;

typedef struct SMostRouteWork {
    short m_area;
    SMostRouteFilter m_filter;
    SMostDetailPage m_detail;
} SMostRouteWork;

typedef struct SMostCdmEvent {
    int m_0[9];
    int m_error;
    unsigned m_state;
} SMostCdmEvent;

extern SMostRoute route __asm__("d_09a5c03c");
extern int cdmUsed __asm__("d_09a5c0d4");
extern char *cdmBuffer __asm__("d_09a5c0d8");
extern int fileIndex __asm__("d_09a5c0dc");
extern const char *routeNames[255] __asm__("d_09d325f8");
extern char fileNames[20][32] __asm__("d_09d329f4");
extern char routeName[40] __asm__("d_09d32c74");
extern int fileAmount __asm__("d_09d32c9c");
extern char *cdmTarget __asm__("d_09d32ca0");

extern const char s_search[] __asm__("s_09919954");
extern const char s_return[] __asm__("s_09919974");
extern const char s_noFile[] __asm__("s_0991998c");
extern const char s_load[] __asm__("s_099199c8");
extern const char s_star[] __asm__("s_099199f0");
extern const char s_question[] __asm__("s_099199f4");
extern const char s_notExist[] __asm__("s_099199f8");
extern const char s_noBuffer[] __asm__("s_09919a14");
extern const char s_noFit[] __asm__("s_09919a38");
extern const char s_tooBig[] __asm__("s_09919a64");
extern const char s_ready[] __asm__("s_09919a8c");
extern const char s_noSetup[] __asm__("s_09919a9c");
extern const char s_noStart[] __asm__("s_09919abc");
extern const char s_maximum[] __asm__("s_09919b2c");
extern const char s_format[] __asm__("s_09919b4c");
extern const char s_noResult[] __asm__("s_09919bb4");
extern const char s_noDetail[] __asm__("s_09919bcc");
extern const char s_noPosition[] __asm__("s_09919bf4");
extern const char s_error[] __asm__("s_09919cac");
extern const char s_loaded[] __asm__("s_09919cd4");
extern const char s_noDirectory[] __asm__("s_09919cf4");
extern const char s_noRoutes[] __asm__("s_09919d14");
extern const char s_noText[] __asm__("s_09919d28");
extern const char s_noCountries[] __asm__("s_09919d2c");
extern const char s_noTwids[] __asm__("s_09919d44");
extern const char s_noTwid[] __asm__("s_09919d60");
extern const char s_routeReady[] __asm__("s_09919d7c");
extern const char s_rot[] __asm__("s_09919b20");
extern const char s_noInfo[] __asm__("s_09919b04");
extern const char s_rop[] __asm__("s_09919c54");
extern const char s_noColorLists[] __asm__("s_09919c5c");
extern const char s_noColorList[] __asm__("s_09919c88");
extern const SMostDetailPage detailPage __asm__("s_09919c28");
extern const char s_rod[] __asm__("s_09919d8c");
extern const char s_noFileInfo[] __asm__("s_09919db0");
extern const char s_noRouteName[] __asm__("s_09919dd4");

char *findPart(const char *text, const char *part) __asm__("FUN_0804ae2c");
int clearTexts(SMostTextList *list) __asm__("FUN_08ef59a0");
int findCdmFile(SMostFileSearch *search, const char *file, int isPattern) __asm__("FUN_093910f4");
int setupCdmJob(SMostCdmJob *job, SMostOwner *owner, int page, const char *event, const SMostFileSearch *search, int amount,
    int state, char *target, int size) __asm__("FUN_09390e18");
int startCdmJob(SMostCdmJob *job) __asm__("FUN_09390ebc");
int closeRoute(SMostOwner *owner, int page) __asm__("FUN_08ef68f8");
int navLinkLayer(int page) __asm__("FUN_08ea44cc");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
int categoryOfId(int page) __asm__("FUN_08ea44f4");
int xacNameId(unsigned kind, int area, int number) __asm__("FUN_082828dc");
int readSegmentInfo(unsigned segment, unsigned direction, SMostSegmentInfo *info) __asm__("FUN_082731d4");

int readDirectory(const char *data, int size, const char **names, int amount, int kind, int flags) __asm__("FUN_0938e3c8");
int readTwids(const char *data, int size, const SMostRouteFilter *filter, int (*add)(int page, unsigned link), int flags)
    __asm__("FUN_0938e450");
int initRouteFilter(SMostRouteFilter *filter) __asm__("FUN_08ef6428");
int readRouteName(const char *data, SMostText *text) __asm__("FUN_08ef67d0");
int showDetail(SMostOwner *owner, const SMostDetailPage *page) __asm__("FUN_0938d238");
int sendRouteEvent(SMostOwner *owner, int page, const char *event, const short *areas, int amount, const SMostRouteFilter *filter,
    const SMostRouteFilter *result) __asm__("FUN_08ef9ac8");
int loadNextFile(SMostOwner *owner, int page, int state) __asm__("FUN_08ef6720");
int sendRouteDetail(SMostOwner *owner, int page, int state, int isFirst) __asm__("FUN_08ef6a98");
void clearRouteNames(void) __asm__("FUN_08ef66f0");
int addRouteFile(int index, const char *name) __asm__("FUN_08ef6694");
int findRouteFiles(const char *data, int size, const char *name, int (*add)(int index, const char *name)) __asm__("FUN_0938e418");
void *mostColorLists(void) __asm__("FUN_08ef63f8");
int mostColorListSize(void) __asm__("FUN_08ef6418");
int readColorLists(const char *data, int size, void *lists, int listSize) __asm__("FUN_0938e634");

const char *mostFindFile(const char *name, int isFirst) __asm__("FUN_08ef6308");
void mostClearRoute(void) __asm__("FUN_08ef6480");
int mostLoadFile(SMostOwner *owner, int page, const char *file, int state, int isAppended) __asm__("FUN_08ef64ac");
int mostAddRouteName(int page, unsigned link) __asm__("FUN_08ef67fc");
int mostSetRouteSegment(int page, unsigned link) __asm__("FUN_08ef68c8");
int mostSendRoutePosition(SMostOwner *owner, int page, SMostEvent *event) __asm__("FUN_08ef6964");
int mostHandleRouteLoaded(SMostOwner *owner, int page, const SMostCdmEvent *event) __asm__("FUN_08ef6b94");
int mostCheckRoute(const void *route) __asm__("FUN_08ef6a80");
int mostLoadRoutes(SMostOwner *owner, int page) __asm__("FUN_08ef6ff4");
int mostGetRouteStart(unsigned *segment, STmcPosition *position) __asm__("FUN_08ef7138");
int mostSelectRoute(SMostOwner *owner, int page) __asm__("FUN_08ef720c");

static inline int isTraced(void)
{
    return mostGlobals.m_36 >> 3 & 1;
}

const char *mostFindFile(const char *name, int isFirst)
{
    if (isFirst)
        fileIndex = 0;
    if (isTraced())
        navTrace(&mostInfo, s_search, fileIndex, name);
    for (; fileIndex < 20; fileIndex++) {
        const char *file = fileNames[fileIndex];
        if (!file || !*file)
            break;
        if (findPart(file, name)) {
            fileIndex++;
            if (isTraced())
                navTrace(&mostInfo, s_return, fileNames[fileIndex - 1]);
            return fileNames[fileIndex - 1];
        }
    }
    if (isTraced())
        navTrace(&mostInfo, s_noFile);
    return 0;
}

void mostClearRoute(void)
{
    cdmUsed = 0;
    for (int i = 0; i < 255; i++)
        routeNames[i] = 0;
}

static char *reserveBuffer(int size, int isAppended)
{
    if (!cdmBuffer) {
        char *data = malloc(0x8200);
        if (data)
            cdmBuffer = (char *)(((int)data + 511) / 512 * 512);
        if (!cdmBuffer) {
            navTrace(&mostNotice, s_noBuffer);
            return 0;
        }
    }
    if (!isAppended)
        cdmUsed = 0;
    int used = cdmUsed;
    if (used + size > 0x8000) {
        navTrace(&mostNotice, s_noFit);
        return 0;
    }
    cdmUsed = used + size;
    cdmTarget = cdmBuffer + used;
    return cdmTarget;
}

int mostLoadFile(SMostOwner *owner, int page, const char *file, int state, int isAppended)
{
    SMostCdmJob job;
    SMostFileSearch search;
    int isPattern = 0;
    if (!isAppended)
        mostClearRoute();
    if (!file || !*file)
        return -3;
    if (isTraced())
        navTrace(&mostInfo, s_load, file, state);
    if (findPart(file, s_star) || findPart(file, s_question))
        isPattern = 1;
    if (findCdmFile(&search, file, isPattern)) {
        navTrace(&mostNotice, s_notExist, file);
        return -3;
    }
    char *target = reserveBuffer(search.m_size, isAppended);
    if (!target) {
        navTrace(&mostNotice, s_tooBig, file);
        return -3;
    }
    if (setupCdmJob(&job, owner, page, s_ready, &search, 1, state, target, 0x8000)) {
        navTrace(&mostNotice, s_noSetup);
        return -3;
    }
    if (startCdmJob(&job)) {
        navTrace(&mostNotice, s_noStart);
        return -3;
    }
    return 0;
}

static inline int isLaterFile(int isFirst)
{
    if (isFirst)
        return 0;
    else
        return 1;
}

int loadNextFile(SMostOwner *owner, int page, int state)
{
    clearRouteNames();
    for (int i = 0; i < 20; i++)
        fileNames[i][0] = 0;
    fileAmount = 0;
    if (findRouteFiles(cdmBuffer, cdmUsed, routeName, addRouteFile)) {
        navTrace(&mostNotice, s_noInfo, routeName);
        return -3;
    }
    return mostLoadFile(owner, page, mostFindFile(s_rot, 1), state, isLaterFile(1));
}

int mostAddRouteName(int page, unsigned link)
{
    unsigned segment = page << 16 | (link & 0x7ffe);
    if (link & 1)
        segment |= 1;
    if (navLinkLayer(page) != 1)
        return 0;
    int area = categoryOfId(page);
    int name = xacNameId(0x80000000, area, 0x3ffff);
    route.m_segment = segment;
    if (route.m_amount >= 18) {
        navTrace(&mostNotice, s_maximum);
        return -3;
    }
    for (int i = 0; i < route.m_amount; i++) {
        if (name == route.m_names[i])
            return 0;
    }
    route.m_areas[route.m_amount] = area;
    route.m_names[route.m_amount++] = name;
    return 0;
}

int mostSetRouteSegment(int page, unsigned link)
{
    unsigned segment = page << 16 | (link & 0x7ffe);
    if (link & 1)
        segment |= 1;
    route.m_segment = segment;
    return 0;
}

int mostSendRoutePosition(SMostOwner *owner, int page, SMostEvent *event)
{
    SMostContext *context = owner->m_context;
    SMostSegmentInfo info;
    if (event) {
    if (event->m_kind == 15) {
        int answer = mostCheckAnswer(owner, event);
        if (answer) {
            if (answer >= 0) {
                if (answer <= 3)
                    return 1;
            }
            navTrace(&mostNotice, s_noDetail);
            return -3;
        }
    }
    SMostOrder *order = mostOpenResult(owner);
    if (!order) {
        navTrace(&mostError, s_format, 893, s_noResult);
        return -4;
    }
    order->m_type = 47;
    order->m_id = context->m_9276;
    clearTexts(&order->m_texts);
    if (readSegmentInfo(route.m_segment & 0xffff7ffe, route.m_segment & 1, &info)) {
        navTrace(&mostNotice, s_noPosition, route.m_segment);
        closeRoute(owner, page);
        return -3;
    }
    mostAddPosition(&order->m_texts, &info.m_position, 0);
    context->m_9276 = -1;
    mostSendResult(owner);
    }
    return 0;
}

int sendRouteDetail(SMostOwner *owner, int page, int state, int isFirst)
{
    SMostDetailPage detail = detailPage;
    if (!mostLoadFile(owner, page, mostFindFile(s_rop, isFirst), state, isLaterFile(isFirst)))
        return 0;
    if (!isFirst) {
        void *lists = mostColorLists();
        if (!lists) {
            navTrace(&mostNotice, s_noColorLists);
            return -3;
        }
        if (readColorLists(cdmBuffer, cdmUsed, lists, mostColorListSize())) {
            navTrace(&mostNotice, s_noColorList);
            return -3;
        }
    }
    detail.m_color = route.m_color;
    showDetail(owner, &detail);
    return 0;
}

int mostCheckRoute(const void *route)
{
    return route ? 0 : -1;
}

static inline int isReversed(unsigned options)
{
    return options >> 6 & 1;
}

static inline void sendNoText(SMostOwner *owner, int value, int id)
{
    mostSendText(owner, value, id, -1, s_noText);
}

static inline int readRouteNames(void)
{
    routeNames[0] = 0;
    if (readDirectory(cdmBuffer, cdmUsed, routeNames, 255, 0x6465, 0)) {
        navTrace(&mostNotice, s_noDirectory);
        return -1;
    }
    return 0;
}

static inline int sendRouteNames(SMostOwner *owner)
{
    SMostContext *context = owner->m_context;
    SMostOrder *result = mostOpenResult(owner);
    const SMostListOrder *order = (const SMostListOrder *)&owner->m_context->m_order->m_data;
    const char *name = mostFindEntry(&order->m_location, 272, 0, 0);
    int direction = order->m_addition < 0 || isReversed(order->m_options) ? -1 : 1;
    if (!result) {
        navTrace(&mostError, s_format, 625, s_noResult);
        return -4;
    }
    result->m_type = 33;
    result->m_id = context->m_9276;
    context->m_9276 = -1;
    if (readRouteNames()) {
        navTrace(&mostNotice, s_noRoutes);
        mostCancelResult();
        sendNoText(owner, result->m_type, result->m_id);
        return 0;
    }
    int amount = 0;
    int first;
    while (routeNames[amount])
        amount++;
    clearTexts(&result->m_texts);
    if (name && *name)
        first = mostFindText((char *)routeNames, sizeof(routeNames[0]), amount, name, readRouteName);
    else
        first = 0;
    int used = mostFillTexts(&result->m_texts, (char *)routeNames, sizeof(routeNames[0]), amount, first, order->m_limit, direction,
        readRouteName);
    if (used > 0 || first >= 0) {
        mostSendResult(owner);
    } else {
        navTrace(&mostNotice, s_noCountries);
        mostCancelResult();
        sendNoText(owner, result->m_type, result->m_id);
    }
    return 0;
}

static inline int showRouteDetail(SMostOwner *owner, int page, SMostRouteWork *work)
{
    memcpy(&work->m_detail, &detailPage, sizeof(work->m_detail));
    if (mostLoadFile(owner, page, mostFindFile(s_rot, 0), 3, 1)) {
        if (initRouteFilter(&work->m_filter))
            return -3;
        if (readTwids(cdmBuffer, cdmUsed, &work->m_filter, mostAddRouteName, 0)) {
            navTrace(&mostNotice, s_noTwids);
            return -3;
        }
        memcpy(&work->m_detail.m_color, &route.m_color, sizeof(work->m_detail.m_color));
        showDetail(owner, &work->m_detail);
    }
    return 0;
}

static inline int selectRouteArea(SMostOwner *owner, int page, SMostRouteWork *work)
{
    if (initRouteFilter(&work->m_filter))
        return -3;
    int error = readTwids(cdmBuffer, cdmUsed, &work->m_filter, mostSetRouteSegment, 0);
    if (error) {
        navTrace(&mostNotice, s_noTwids);
        return -3;
    }
    if (!mostLoadFile(owner, page, mostFindFile(s_rot, 0), 5, 1))
        return 0;
    if (!route.m_segment) {
        navTrace(&mostNotice, s_noTwid);
        return -3;
    }
    work->m_area = categoryOfId(route.m_segment >> 16);
    if (sendRouteEvent(owner, page, s_routeReady, &work->m_area, 1, 0, 0))
        return -3;
    return 0;
}

int mostHandleRouteLoaded(SMostOwner *owner, int page, const SMostCdmEvent *event)
{
    int result = 0;
    unsigned state = event->m_state;
    SMostRouteWork work;
    if (event->m_error) {
        navTrace(&mostNotice, s_error, event->m_error);
        mostClearRoute();
        return -3;
    }
    if (isTraced())
        navTrace(&mostInfo, s_loaded, state);
    switch (state) {
    case 0:
        break;
    case 1:
        result = sendRouteNames(owner);
        break;
    case 4:
        result = loadNextFile(owner, page, 5);
        break;
    case 5:
        result = selectRouteArea(owner, page, &work);
        break;
    case 2:
        result = loadNextFile(owner, page, 3);
        break;
    case 3:
        result = showRouteDetail(owner, page, &work);
        break;
    case 6:
        result = sendRouteDetail(owner, page, 6, 0);
        break;
    default:
        goto end;
    }
    if (result) {
        if (state == 5)
            closeRoute(owner, page);
    }
end:
    return result;
}

int mostLoadRoutes(SMostOwner *owner, int page)
{
    owner->m_context->m_9272 = owner->m_context->m_order->m_type;
    owner->m_context->m_9276 = owner->m_context->m_order->m_id;
    return mostLoadFile(owner, page, s_rod, 1, 0);
}

int mostGetRouteStart(unsigned *segment, STmcPosition *position)
{
    int result = 0;
    if (route.m_position.m_x || route.m_position.m_y) {
        result = 2;
        if (position)
            *position = route.m_position;
    } else if (position) {
        *position = tmcNoPosition;
    }
    if (route.m_start & 0x7ffe) {
        result |= 1;
        if (segment)
            *segment = route.m_start;
    } else if (segment) {
        *segment = 0;
    }
    return result;
}

int mostSelectRoute(SMostOwner *owner, int page)
{
    SMostContext *context = owner->m_context;
    const char *name = mostFindEntry(&context->m_order->m_location, 272, 0, 0);
    context->m_9272 = context->m_order->m_type;
    context->m_9276 = context->m_order->m_id;
    if (name && *name) {
        strncpy(routeName, name, 40);
        if (mostLoadFile(owner, page, s_rod, 4, 0)) {
            navTrace(&mostNotice, s_noFileInfo, s_rod);
            closeRoute(owner, page);
            return -3;
        }
        return 0;
    }
    closeRoute(owner, page);
    navTrace(&mostNotice, s_noRouteName);
    return -3;
}
