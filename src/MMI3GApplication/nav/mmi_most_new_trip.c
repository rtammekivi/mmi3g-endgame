/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "mmiMostOrder.h"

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
    int m_816;
    int m_target;
    int m_via;
    int m_selection;
    char m_832[140];
} SMostNewTrip;

typedef struct SMostChunks {
    short m_amount;
    unsigned short m_chunks[19];
} SMostChunks;

typedef struct SMostDetailPage SMostDetailPage;

enum { OFF_MAP = -2, AREA_AMOUNT = 16, ANY_NAME = 0x3ffff };

extern const char s_file[] __asm__("s_09a23288");
extern const char s_description[] __asm__("s_09a23300");
extern const char s_entry[] __asm__("s_09a23314");
extern const char s_position[] __asm__("s_09a23324");
extern const char s_line[] __asm__("s_09a23338");
extern const char s_offMap[] __asm__("s_09a233a4");
extern const char s_initNames[] __asm__("s_09a233ac");
extern const char s_noTarget[] __asm__("s_09a233b8");
extern const SMostDetailPage detailPage __asm__("s_09a239f4");

SMostNewTrip *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
int showDetail(SMostOwner *owner, const SMostDetailPage *page) __asm__("FUN_0938d238");
int insertSegment(int trip, int position, int target, int viaList, int navOption, int value) __asm__("FUN_08ed1cdc");
int openShortNames(void *list, const unsigned short *names, int count) __asm__("FUN_08f480b0");
void getDestination(STmcPosition *position, int *id, short *chunk, SMostChunks *chunks, int *time) __asm__("FUN_08ebcd60");
int xacNameId(unsigned kind, int area, int number) __asm__("FUN_082828dc");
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
int mostOnTargetLoaded(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_0939ece0");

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
