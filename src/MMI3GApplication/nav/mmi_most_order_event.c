/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strncpy=0x0804b1ac strcmp=0x0804bcd4 */
#include "mmiMostOrder.h"

enum { ORDER_DEBUG_STRING = 2, ORDER_MATCH_STATE = 2306, ORDER_DETAIL = 45, ORDER_OPERATION_STATE = 4 };
enum { ORDER_METRIC_SYSTEM = 12, ORDER_NEW_TRIP = 128, ORDER_KILL_ROUTE = 131, ORDER_ROUTE_CAPABILITIES = 226 };
enum { ORDER_DESTINATION_TYPES = 228, ORDER_START_GUIDANCE = 200, ORDER_STOP_GUIDANCE = 202, ORDER_DEVIATION_CALCULATION = 59 };
enum { ORDER_DEVIATION_SEGMENT = 96, ORDER_GET_ROUTE_INFO = 61, ORDER_DISTANCE_INFO = 224, ORDER_POSITION_DESCRIPTION = 804 };
enum { ORDER_ROUTE_INFO_AVAILABLE = 63, ORDER_SPOKEN_LANGUAGES = 3017, ORDER_DATABASE_LANGUAGES = 3011, ORDER_SPEAKERS = 3019 };
enum { ORDER_SELECT_LANGUAGE = 3015, ORDER_SELECT_LANGUAGE_2 = 3021, ORDER_SELECT_LANGUAGE_3 = 3023, ORDER_TRIGGER_VOICE = 3042 };
enum { ORDER_COMMAND = 18, ORDER_DISK_INFO = 3025, ORDER_VERSION_INFO = 16, ORDER_SOFTWARE_UPDATE = 14 };
enum { ORDER_DESTINATION = 56, ORDER_SHORT_DESCRIPTION = 51, ORDER_ADD_TRACK = 4030, ORDER_TRACK_DATA = 4038 };
enum { ORDER_SET_MODE = 3901, ORDER_MEDIUM_INFO = 3039, ORDER_CHARACTER_OPTIONS = 135, KIND_POSITION = 124 };
enum { NAME_SIZE = 16 };

typedef struct SMostOrderEvent {
    short m_kind;
    short m_page;
    char m_source[16];
    char m_name[16];
    int m_type;
    int m_id;
} SMostOrderEvent;

extern const char s_file[] __asm__("s_09a22fa0");
extern const char s_source[] __asm__("s_09a23038");
extern const char s_unknownName[] __asm__("s_09a230c4");
extern const char s_reject[] __asm__("s_09a230f4");
extern const char s_rejected[] __asm__("s_09a23130");
extern const char s_unknown[] __asm__("s_09a23264");
extern const char s_debugString[] __asm__("s_09a2303c");
extern const char s_matchState[] __asm__("s_09a230cc");
extern const char s_detail[] __asm__("s_09a230dc");
extern const char s_operationState[] __asm__("s_09a23048");
extern const char s_metricSystem[] __asm__("s_09a23158");
extern const char s_newTrip[] __asm__("s_09a23164");
extern const char s_killRoute[] __asm__("s_09a2316c");
extern const char s_routeCapabilities[] __asm__("s_09a23178");
extern const char s_destinationTypes[] __asm__("s_09a23184");
extern const char s_startGuidance[] __asm__("s_09a230e4");
extern const char s_stopGuidance[] __asm__("s_09a23194");
extern const char s_deviationCalculation[] __asm__("s_09a231a4");
extern const char s_deviationSegment[] __asm__("s_09a231b0");
extern const char s_getRouteInfo[] __asm__("s_09a231b8");
extern const char s_distanceInfo[] __asm__("s_09a231c0");
extern const char s_positionDescription[] __asm__("s_09a231cc");
extern const char s_routeInfoAvailable[] __asm__("s_09a231d4");
extern const char s_spokenLanguages[] __asm__("s_09a231dc");
extern const char s_databaseLanguages[] __asm__("s_09a231e8");
extern const char s_speakers[] __asm__("s_09a231f4");
extern const char s_selectLanguage[] __asm__("s_09a23204");
extern const char s_triggerVoice[] __asm__("s_09a23210");
extern const char s_command[] __asm__("s_09a23220");
extern const char s_diskInfo[] __asm__("s_09a23054");
extern const char s_versionInfo[] __asm__("s_09a23060");
extern const char s_softwareUpdate[] __asm__("s_09a2306c");
extern const char s_destination[] __asm__("s_09a23228");
extern const char s_shortDescription[] __asm__("s_09a23230");
extern const char s_addTrack[] __asm__("s_09a2323c");
extern const char s_trackData[] __asm__("s_09a23248");
extern const char s_mediumInfo[] __asm__("s_09a23094");
extern const char s_characterOptions[] __asm__("s_09a23258");

char *strncpy(char *to, const char *from, unsigned size);
int strcmp(const char *first, const char *second);
SMostOrder *peekRing(void *ring, int a, int b) __asm__("FUN_09389334");
int removeRingItem(void *ring) __asm__("FUN_08ea1958");
void mostDumpOrder(const SMostOrder *order, CTmcTraceLevel *level) __asm__("FUN_08ef88b8");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
void mostNameOrder(char *name, int type, const SMostLocation *location) __asm__("FUN_0939db10");

int mostReadOrderEvent(SMostOwner *owner, SMostOrder *request, SMostOrderEvent *event) __asm__("FUN_0939e16c");

static inline void sendError(SMostOwner *owner, int type, int id, const char *text)
{
    mostSendText(owner, type, id, -1, text);
}

int mostReadOrderEvent(SMostOwner *owner, SMostOrder *request, SMostOrderEvent *event)
{
    if (!owner || !event) {
        navTrace(&mostError, s_file, 437, -2);
        return -2;
    }
    int result = 1;
    SMostOrder *order;
    if (request)
        order = request;
    else
        order = peekRing(owner->m_context->m_updates, 0, 0);
    if (order) {
        owner->m_context->m_order = order;
        mostDumpOrder(order, &mostInfo);
        result = 0;
        event->m_kind = 19;
        event->m_type = order->m_type;
        event->m_id = order->m_id;
        event->m_page = 1;
        strncpy(event->m_source, s_source, NAME_SIZE);
        switch (order->m_type) {
        case ORDER_DEBUG_STRING:
            strncpy(event->m_name, s_debugString, NAME_SIZE);
            break;
        case ORDER_MATCH_STATE:
            strncpy(event->m_name, s_matchState, NAME_SIZE);
            break;
        case ORDER_DETAIL:
            strncpy(event->m_name, s_detail, NAME_SIZE);
            if (order->m_values[0] >= 4 && order->m_values[0] <= 5) {
                STmcPosition position;
                if (!mostReadGeoPosition(&position, &order->m_location)) {
                    unsigned session = order->m_id & 0xff000000;
                    if (session >= 0x2000000 && session <= 0x4000000) {
                        if (session != 0x2000000 && !strcmp(owner->m_pages[0].m_name, s_startGuidance)) {
                            navTrace(&mostNotice, s_reject, order->m_type);
                            sendError(owner, order->m_type, order->m_id, s_rejected);
                            removeRingItem(owner->m_context->m_updates);
                            return 2;
                        }
                    }
                    const char *text = mostFindEntry(&order->m_location, order->m_values[0], 0, 0);
                    if (!text || !text[0]) {
                        mostNameOrder(event->m_name, KIND_POSITION, &order->m_location);
                        break;
                    }
                }
            }
            mostNameOrder(event->m_name, order->m_values[0], &order->m_location);
            break;
        case ORDER_OPERATION_STATE:
            strncpy(event->m_name, s_operationState, NAME_SIZE);
            break;
        case ORDER_METRIC_SYSTEM:
            strncpy(event->m_name, s_metricSystem, NAME_SIZE);
            break;
        case ORDER_NEW_TRIP:
            strncpy(event->m_name, s_newTrip, NAME_SIZE);
            break;
        case ORDER_KILL_ROUTE:
            strncpy(event->m_name, s_killRoute, NAME_SIZE);
            break;
        case ORDER_ROUTE_CAPABILITIES:
            strncpy(event->m_name, s_routeCapabilities, NAME_SIZE);
            break;
        case ORDER_DESTINATION_TYPES:
            strncpy(event->m_name, s_destinationTypes, NAME_SIZE);
            break;
        case ORDER_START_GUIDANCE:
            strncpy(event->m_name, s_startGuidance, NAME_SIZE);
            break;
        case ORDER_STOP_GUIDANCE:
            strncpy(event->m_name, s_stopGuidance, NAME_SIZE);
            break;
        case ORDER_DEVIATION_CALCULATION:
            strncpy(event->m_name, s_deviationCalculation, NAME_SIZE);
            break;
        case ORDER_DEVIATION_SEGMENT:
            strncpy(event->m_name, s_deviationSegment, NAME_SIZE);
            break;
        case ORDER_GET_ROUTE_INFO:
            strncpy(event->m_name, s_getRouteInfo, NAME_SIZE);
            break;
        case ORDER_DISTANCE_INFO:
            strncpy(event->m_name, s_distanceInfo, NAME_SIZE);
            break;
        case ORDER_POSITION_DESCRIPTION:
            strncpy(event->m_name, s_positionDescription, NAME_SIZE);
            break;
        case ORDER_ROUTE_INFO_AVAILABLE:
            strncpy(event->m_name, s_routeInfoAvailable, NAME_SIZE);
            break;
        case ORDER_SPOKEN_LANGUAGES:
            strncpy(event->m_name, s_spokenLanguages, NAME_SIZE);
            break;
        case ORDER_DATABASE_LANGUAGES:
            strncpy(event->m_name, s_databaseLanguages, NAME_SIZE);
            break;
        case ORDER_SPEAKERS:
            strncpy(event->m_name, s_speakers, NAME_SIZE);
            break;
        case ORDER_SELECT_LANGUAGE:
        case ORDER_SELECT_LANGUAGE_2:
        case ORDER_SELECT_LANGUAGE_3:
            strncpy(event->m_name, s_selectLanguage, NAME_SIZE);
            break;
        case ORDER_TRIGGER_VOICE:
            strncpy(event->m_name, s_triggerVoice, NAME_SIZE);
            break;
        case ORDER_COMMAND:
            strncpy(event->m_name, s_command, NAME_SIZE);
            break;
        case ORDER_DISK_INFO:
            strncpy(event->m_name, s_diskInfo, NAME_SIZE);
            break;
        case ORDER_VERSION_INFO:
            strncpy(event->m_name, s_versionInfo, NAME_SIZE);
            break;
        case ORDER_SOFTWARE_UPDATE:
            strncpy(event->m_name, s_softwareUpdate, NAME_SIZE);
            break;
        case ORDER_DESTINATION:
            strncpy(event->m_name, s_destination, NAME_SIZE);
            break;
        case ORDER_SHORT_DESCRIPTION:
            strncpy(event->m_name, s_shortDescription, NAME_SIZE);
            break;
        case ORDER_ADD_TRACK:
            strncpy(event->m_name, s_addTrack, NAME_SIZE);
            break;
        case ORDER_TRACK_DATA:
            strncpy(event->m_name, s_trackData, NAME_SIZE);
            break;
        case ORDER_SET_MODE:
            owner->m_context->m_9380 = order->m_values[0];
            removeRingItem(owner->m_context->m_updates);
            result = 2;
            break;
        case ORDER_MEDIUM_INFO:
            strncpy(event->m_name, s_mediumInfo, NAME_SIZE);
            break;
        case ORDER_CHARACTER_OPTIONS:
            strncpy(event->m_name, s_characterOptions, NAME_SIZE);
            break;
        default:
            navTrace(&mostNotice, s_unknown, order->m_type);
            strncpy(event->m_name, s_unknownName, NAME_SIZE);
            break;
        }
    }
    return result;
}
