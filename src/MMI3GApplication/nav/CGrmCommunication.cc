/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: _ZN13CNavSemaphoreC1Ev=0x082014ac memcpy=0x08049910 */
#include "CGrmCommunication.h"
#include "CNavSemaphore.h"
#include "navTrace.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
void *hbMemset(void *to, int value, unsigned size) __asm__("FUN_0804b7cc");
const char *orderTypeName(int type) __asm__("FUN_08201dac");
int isRouteUsed(unsigned short route) __asm__("FUN_082018ec");
int readBasket(int basket, void *data, unsigned size) __asm__("FUN_08e82bdc");
int writeBasket(int basket, const void *data, unsigned size) __asm__("FUN_08e82b04");
int nextJourneyId() __asm__("FUN_08ed611c");

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmWarningTrace[] __asm__("d_09b0dae8");
extern const char s_cannotWriteDestination[] __asm__("s_0941c5a4");
extern const char s_cannotReadJam[] __asm__("s_0941c5c4");
extern const char s_resultError[] __asm__("s_0941c79c");
extern const char s_unknownRequest[] __asm__("s_0941c7c8");
extern const char s_newRouteSection[] __asm__("s_0941c820");
extern const char s_queueResultError[] __asm__("s_0941c8e8");
extern const char s_queueUnknownRequest[] __asm__("s_0941c918");

class CSectionTypes {
public:
    CSectionTypes(const int *types, int count) { init(types, count); }

private:
    void init(const int *types, int count) __asm__("FUN_08207834");

    const int *m_types;
    int m_count;
};

struct SGrmSectionsRequest {
    int m_orderNumber;
    int m_orderType;
    int m_route;
    SGrmSender m_sender;
    int m_20;
    int m_scope;
    int m_level;
    int m_count;
    int m_segment[4];
    int m_types[40];
    int m_typeCount;
    int m_options[1];
};

class CRouteManager {
public:
    int getHierarchicalRouteSections(int orderNumber, int orderType, const SGrmSender &sender, int route, const int *segment,
                                     int level, int count, int scope, int first, const CSectionTypes &types, const int *options,
                                     int last) __asm__("FUN_082011b8");
};

struct SDestinationBasket {
    short m_route;
    int m_type;
    int m_journey;
    char m_12;
    char m_avoidMotorways;
    char m_avoidFerries;
    char m_avoidTrains;
    char m_avoidTolls;
    char m_avoidTunnels;
    char m_dynamic;
    int m_time;
};

struct STrafficJamBasket {
    unsigned short m_route;
    int m_distance;
    int m_length;
    int m_time;
};

void CGrmCommunication::startRouteGuidance(int route, unsigned options, int time)
{
    SDestinationBasket basket;
    hbMemset(&basket, 0, sizeof basket);
    basket.m_type = 11;
    basket.m_journey = nextJourneyId();
    basket.m_12 = 0;
    basket.m_route = route;
    basket.m_time = time;
    basket.m_avoidMotorways = options & 1;
    basket.m_avoidFerries = (options >> 1) & 1;
    basket.m_avoidTrains = (options >> 1) & 1;
    basket.m_avoidTolls = (options >> 2) & 1;
    basket.m_avoidTunnels = (options >> 3) & 1;
    basket.m_dynamic = (options >> 4) & 1;
    if (writeBasket(6, &basket, sizeof basket))
        navTrace(grmWarningTrace, s_cannotWriteDestination);
    setState(1);
}

int CGrmCommunication::setTrafficJam(int length, int time)
{
    STrafficJamBasket basket;
    hbMemset(&basket, 0, sizeof basket);
    if (readBasket(5, &basket, sizeof basket) < 0) {
        navTrace(grmWarningTrace, s_cannotReadJam);
        return 0;
    }
    basket.m_route = isRouteUsed(basket.m_route);
    basket.m_distance = 200;
    basket.m_length = length * 10;
    basket.m_time = time;
    return writeBasket(5, &basket, sizeof basket) == 0;
}

void CGrmCommunication::sendRouteCalculateResult(int orderNumber, int device)
{
    SGrmResult result;
    int route = 2;
    result.m_orderNumber = orderNumber;
    result.m_orderType = GetAvailableRouteInfoResult;
    result.m_result = 0;
    result.m_count = 1;
    result.m_sender.m_instance = route;
    result.m_56 = route;
    result.m_sender.m_device = device;
    sendToQueue(&result);
}

void CGrmCommunication::sendDeviationSegments(int orderNumber, const SGrmSender &sender, int count)
{
    SGrmResult result;
    result.m_orderNumber = orderNumber;
    result.m_orderType = DeviationSegmentsGetResult;
    result.m_result = 0;
    result.m_count = count;
    result.m_sender = sender;
    sendToQueue(&result);
}

void CGrmCommunication::sendDeviationCalculated(int orderNumber, int count, const SGrmSender &sender)
{
    SGrmResult result;
    hbMemset(&result, 0, sizeof result);
    result.m_orderNumber = orderNumber;
    result.m_orderType = DeviationCalculateResult;
    result.m_result = 0;
    result.m_count = count;
    result.m_sender = sender;
    sendToQueue(&result);
}

void CGrmCommunication::sendRouteCalculated(int orderNumber, int device, const CGrmText &text)
{
    SGrmResult result;
    hbMemset(&result, 0, sizeof result);
    result.m_orderNumber = orderNumber;
    result.m_orderType = RouteCalculateResult;
    result.m_result = 0;
    result.m_sender.m_device = device;
    result.m_sender.m_instance = 19;
    const char *data = text.data();
    memcpy(&result.m_count, data, text.size());
    sendToQueue(&result);
}

void CGrmCommunication::sendNewRouteSectionEntered(int orderNumber, const SGrmSender &sender, int count, int start, int end)
{
    SGrmResult result;
    result.m_orderNumber = orderNumber;
    result.m_orderType = NewRouteSectionEnteredResult;
    result.m_result = 0;
    result.m_sender = sender;
    result.m_count = count;
    result.m_start = start;
    result.m_end = end;
    navTrace(grmTrace, s_newRouteSection, start, end);
    sendToQueue(&result);
}

int CGrmCommunication::queueSize(const SGrmQueueHeader *header)
{
    switch (header->m_orderType) {
    case TrailStoreResult:
        return 40;
    case TrailVisibilityResult:
        return 40;
    case TrailDeleteResult:
        return 40;
    default:
        return header->m_size + 24;
    }
}

void CGrmCommunication::sendResultError(const SGrmRequest *request, const char *text)
{
    SGrmResult result;
    hbMemset(&result, 0, sizeof result);
    if (text && *text)
        navTrace(grmTrace, s_resultError, text);
    result.m_orderNumber = request->m_orderNumber;
    result.m_result = -1;
    switch (request->m_orderType) {
    case DeviationSegmentsGetStart:
        result.m_orderType = DeviationSegmentsGetResult;
        result.m_sender = request->m_sender;
        break;
    case GetRouteSectionsStart:
        result.m_orderType = GetRouteSectionsResult;
        result.m_sender = request->m_segments.m_sender;
        break;
    case NewRouteSectionEnteredStart:
        result.m_orderType = NewRouteSectionEnteredResult;
        result.m_sender = request->m_sender;
        break;
    case RouteSectionChangedStart:
        result.m_orderType = RouteSectionChangedResult;
        result.m_sender = request->m_sender;
        break;
    case RouteCalculateStart:
        result.m_orderType = RouteCalculateResult;
        result.m_sender.m_device = request->m_device;
        break;
    case DeviationCalculateStart:
        result.m_orderType = DeviationCalculateResult;
        result.m_count = request->m_count;
        break;
    case GetRouteInfoStart:
        result.m_orderType = GetRouteInfoResult;
        result.m_sender.m_device = request->m_device;
        break;
    case GetAvailableRouteInfoStart:
        result.m_orderType = GetAvailableRouteInfoResult;
        result.m_sender.m_device = request->m_device;
        break;
    case GetSegmentsStart:
        result.m_orderType = GetSegmentsResult;
        result.m_sender = request->m_segments.m_sender;
        break;
    case ReorderTripDefinitionStart:
        result.m_orderType = ReorderTripDefinitionResult;
        result.m_sender = request->m_segments.m_sender;
        break;
    default:
        result.m_orderType = 0;
        result.m_result = -2;
        navTrace(grmWarningTrace, s_unknownRequest, request->m_orderType);
        break;
    }
    sendToQueue(&result);
}

void CGrmCommunication::sendQueueResultError(const SGrmRequest *request, const char *text)
{
    SGrmQueueHeader header;
    hbMemset(&header, 0, sizeof header);
    if (text && *text)
        navTrace(grmTrace, s_queueResultError, text);
    header.m_orderNumber = request->m_orderNumber;
    header.m_result = -1;
    header.m_sender = request->m_sender;
    switch (request->m_orderType) {
    case VicinityDescriptionStart:
        header.m_orderType = VicinityDescriptionResult;
        break;
    case TripDestinationInfoStart:
        header.m_orderType = TripDestinationInfoResult;
        break;
    case TrailStoreStart:
        header.m_orderType = TrailStoreResult;
        break;
    case TrailVisibilityStart:
        header.m_orderType = TrailVisibilityResult;
        break;
    case TrailDeleteStart:
        header.m_orderType = TrailDeleteResult;
        break;
    default:
        header.m_orderType = 0;
        header.m_result = -2;
        navTrace(grmWarningTrace, s_queueUnknownRequest, request->m_orderType);
        break;
    }
    sendToQueue(&header);
}

struct SGrmRouteInfoResult {
    int m_orderNumber;
    int m_orderType;
    int m_result;
    int m_device;
    char m_text[904];
    int m_start;
    int m_end;
    int m_segments[35];
};

void CGrmCommunication::sendRouteInfo(int orderNumber, int device, const CSegmentList &segments, const CGrmText &text, int end, int start)
{
    SGrmRouteInfoResult result;
    result.m_orderNumber = orderNumber;
    result.m_orderType = GetRouteInfoResult;
    result.m_result = 0;
    result.m_device = device;
    for (unsigned i = 0; i < segments.count(); i++)
        result.m_segments[i] = segments.at(i);
    result.m_end = end;
    result.m_start = start;
    const char *data = text.data();
    memcpy(result.m_text, data, text.size());
    sendToQueue((const SGrmResult *)&result);
}
