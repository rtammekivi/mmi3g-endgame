/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CDestinationTypesC1EPKii=0x08208720 _ZN17CCalculateOptionsC1Et=0x08208732 */
#include "CGrmCommunication.h"
#include "CGrmNotifications.h"
#include "CHRISegmentId.h"
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern char grmWarningTrace[] __asm__("d_09b0dae8");
extern const char s_noQueue[] __asm__("s_0941c94c");
extern const char s_request[] __asm__("s_0941c970");
extern const char s_vicinityFailed[] __asm__("s_0941c9a8");
extern const char s_destinationInfoFailed[] __asm__("s_0941c9c8");
extern const char s_trailStoreFailed[] __asm__("s_0941c9f0");
extern const char s_trailVisibilityFailed[] __asm__("s_0941ca0c");
extern const char s_trailDeleteFailed[] __asm__("s_0941ca28");
extern const char s_tourDeleteFailed[] __asm__("s_0941ca40");
extern const char s_tourVisibilityFailed[] __asm__("s_0941ca54");
extern const char s_dropFailed[] __asm__("s_0941ca6c");
extern const char s_queueRemaining[] __asm__("s_0941ca8c");
extern const char s_noRequestRing[] __asm__("s_0941cab8");
extern const char s_noResultRing[] __asm__("s_0941cadc");
extern const char s_calculateFailed[] __asm__("s_0941cb00");
extern const char s_sectionEnteredFailed[] __asm__("s_0941cb1c");
extern const char s_sectionChangedMissing[] __asm__("s_0941cb40");
extern const char s_noDeviationRoute[] __asm__("s_0941cb6c");
extern const char s_availableRouteFailed[] __asm__("s_0941cba0");
extern const char s_sectionsFailed[] __asm__("s_0941c7f8");
extern const char s_reorderFailed[] __asm__("s_0941cbd0");
extern const char s_tourImportFailed[] __asm__("s_0941cbf4");
extern const char s_unknownOrder[] __asm__("s_0941cc08");

void *hbMemset(void *to, int value, unsigned size) __asm__("FUN_0804b7cc");

class CSectionTypes {
public:
    void init(const int *types, int count) volatile __asm__("FUN_08208720");

private:
    const int *m_types;
    int m_count;
};

class CDestinationTypes {
public:
    CDestinationTypes(const int *types, int count);
    CDestinationTypes(const CDestinationTypes &other);

private:
    const int *m_types;
    int m_count;
};

class CSegmentRange {
public:
    void init(const int *segments, int count) volatile __asm__("FUN_08208742");
    const int &at(unsigned index) const volatile __asm__("FUN_08208754");

private:
    const int *m_segments;
    int m_count;
};

class CTypeFilter {
public:
    void init(const int *types, int count) volatile __asm__("FUN_08207834");

private:
    const int *m_types;
    int m_count;
};

class CCalculateOptions {
public:
    CCalculateOptions(unsigned short options);

private:
    unsigned short m_options;
};

struct SNavMessage {
    enum { TourDeleteStart = 3732, TourDeleteResult, TourVisibilityStart, TourVisibilityResult };

    int m_orderNumber;
    int m_orderType;
    SGrmSender m_sender;
    int m_data[4];
    int m_visibility;
};

struct SDeletedToursResult {
    enum { eMaximumSize = 4096 };

    int m_orderNumber;
    int m_orderType;
    int m_result;
    SGrmSender m_sender;
    int m_size;
    char m_data[4108];
};

struct SRouteMessage {
    enum { TourImportStart = 3730 };

    int m_orderNumber;
    int m_orderType;
    union {
        struct {
            SGrmSender m_sender;
            int m_route;
            int m_options;
            int m_destinations[274];
        } m_calculate;
        struct {
            int m_route;
            int m_types[40];
            int m_typeCount;
            int m_segments[4];
        } m_plain;
        struct {
            int m_route;
            SGrmSender m_sender;
            SPackedSegmentId m_segment;
            int m_count;
            int m_skip;
            int m_level;
            int m_types[40];
            int m_typeCount;
            int m_getOption;
            SPackedSegmentId m_scope;
        } m_sections;
    };
};

class CNavMessageQueue {
public:
    SNavMessage *peek(int *size) __asm__("FUN_081fb9b8");
    int drop() __asm__("FUN_081fb910");
    int remaining() __asm__("FUN_081fb74a");
};

class CNavRing;

CNavMessageQueue *requestQueue() __asm__("FUN_081fc10c");
CNavRing *requestRing() __asm__("FUN_081fca08");
CNavRing *resultRing() __asm__("FUN_081fc9ec");
int readRing(CNavRing *ring, void *data, int size, int *received, int mode) __asm__("FUN_08ea1b64");

class CGuidedTourSource {
public:
    virtual int isAvailable();
    virtual int import(int orderNumber);
    virtual int remove(const int *data, int *size);
    virtual int setVisibility(const int *data, int *size);
};

CGuidedTourSource *guidedTourSource() __asm__("FUN_08230edc");
CGrmNotifications *grmNotifications() __asm__("FUN_08203bb8");

class CRouteManager {
public:
    int getVicinityDescription(const SNavMessage *message) __asm__("FUN_081fe950");
    int getTripDestinationInfo(int orderNumber, const SGrmSender &sender, unsigned short trip,
                               const CDestinationTypes &types) __asm__("FUN_081fe43c");
    int storeTrailInfo(int *size, const int *data) __asm__("FUN_081fea60");
    int setTrailVisibility(int *size, const int *data) __asm__("FUN_081feb04");
    int deleteTrail(int *size, const int *data) __asm__("FUN_081feb6c");
    int getRouteCalculate(int orderNumber, int orderType, const SGrmSender &sender, unsigned short route,
                          const CCalculateOptions &options) __asm__("FUN_08200038");
    int getNewRouteSectionEntered(int orderNumber, const SGrmSender &sender, unsigned short route)
        __asm__("FUN_081fe44c");
    int calculateRoute(int orderNumber, unsigned short device, int instance, int route, int options,
                       const int *destinations, char *error, int errorSize) __asm__("FUN_081fdab8");
    int calculateDeviation(const int *data) __asm__("FUN_081fddec");
    int getPlainSections(int orderNumber, unsigned short device, const volatile CSegmentRange &segments, int first,
                         int count, const volatile CSectionTypes &types) __asm__("FUN_082004e4");
    int getAvailableRoute(int orderNumber, unsigned short device) __asm__("FUN_081fe578");
    int getHierarchicalRouteSections(int orderNumber, int orderType, const SGrmSender &sender, int route,
                                     const SPackedSegmentId *segment, char level, int getOption, int count, int skip,
                                     const volatile CTypeFilter &types, const SPackedSegmentId *scope, int isMapDisplay)
        __asm__("FUN_082011b8");
    int reorderTrip(int orderNumber, int orderType, const SGrmSender &sender) __asm__("FUN_081fe65c");
};

int CGrmCommunication::processMessages(CRouteManager *manager)
{
    int isRead = 0;
    CNavMessageQueue *queue = requestQueue();
    if (!queue) {
        navTrace(grmErrorTrace, s_noQueue);
    } else {
        int size = isRead;
        SNavMessage *message = queue->peek(&size);
        if (message && size) {
            SGrmQueueHeader header;
            hbMemset(&header, 0, sizeof header);
            header.m_orderNumber = message->m_orderNumber;
            header.m_sender = message->m_sender;
            navTrace(grmTrace, s_request, message->m_orderNumber, message->m_orderType, message->m_sender.m_device,
                     message->m_sender.m_instance);
            const SGrmRequest *request = (const SGrmRequest *)message;
            switch (message->m_orderType) {
            case VicinityDescriptionStart:
                if (!manager->getVicinityDescription(message))
                    sendQueueResultError(request, s_vicinityFailed);
                break;
            case TripDestinationInfoStart: {
                CDestinationTypes types(&message->m_data[2], message->m_data[1]);
                if (!manager->getTripDestinationInfo(message->m_orderNumber, message->m_sender, message->m_data[0],
                                                     types))
                    sendQueueResultError(request, s_destinationInfoFailed);
                break;
            }
            case TrailStoreStart:
                header.m_orderType = TrailStoreResult;
                if (!manager->storeTrailInfo(&header.m_size, message->m_data))
                    sendQueueResultError(request, s_trailStoreFailed);
                else
                    sendToQueue(&header);
                break;
            case TrailVisibilityStart:
                header.m_orderType = TrailVisibilityResult;
                if (!manager->setTrailVisibility(&header.m_size, message->m_data))
                    sendQueueResultError(request, s_trailVisibilityFailed);
                else
                    sendToQueue(&header);
                break;
            case TrailDeleteStart:
                header.m_orderType = TrailDeleteResult;
                if (!manager->deleteTrail(&header.m_size, message->m_data))
                    sendQueueResultError(request, s_trailDeleteFailed);
                else
                    sendToQueue(&header);
                break;
            case SNavMessage::TourDeleteStart: {
                SDeletedToursResult result;
                hbMemset(&result, 0, sizeof result);
                result.m_orderNumber = message->m_orderNumber;
                result.m_orderType = SNavMessage::TourDeleteResult;
                result.m_result = isRead;
                result.m_sender = message->m_sender;
                result.m_size = SDeletedToursResult::eMaximumSize;
                if (!guidedTourSource()->remove(message->m_data, &result.m_size)) {
                    sendQueueResultError(request, s_tourDeleteFailed);
                } else {
                    sendToQueue((const SGrmQueueHeader *)&result);
                    grmNotifications()->setSegments(16, 0);
                }
                break;
            }
            case SNavMessage::TourVisibilityStart:
                header.m_orderType = SNavMessage::TourVisibilityResult;
                header.m_result = isRead;
                if (!guidedTourSource()->setVisibility(message->m_data, &header.m_size)) {
                    sendQueueResultError(request, s_tourVisibilityFailed);
                } else {
                    sendToQueue(&header);
                    int change = 8;
                    if (message->m_visibility != 1)
                        change = 16;
                    grmNotifications()->setSegments(0, change);
                }
                break;
            }
            int result = queue->drop();
            if (result)
                navTrace(grmWarningTrace, s_dropFailed, result);
        } else {
            int count = queue->remaining();
            if (count)
                navTrace(grmErrorTrace, s_queueRemaining, count);
        }
    }

    CNavRing *ring = requestRing();
    if (!ring) {
        navTrace(grmWarningTrace, s_noRequestRing);
    } else {
        SRouteMessage message;
        int received = 0;
        if (!readRing(ring, &message, sizeof message, &received, 0)) {
            if (!resultRing()) {
                navTrace(grmWarningTrace, s_noResultRing);
            } else {
                isRead = 1;
                volatile CSectionTypes types;
                volatile CSegmentRange segments;
                volatile CTypeFilter filter;
                switch (message.m_orderType) {
                case DeviationSegmentsGetStart: {
                    CCalculateOptions options(message.m_calculate.m_options);
                    if (!manager->getRouteCalculate(message.m_orderNumber, message.m_orderType,
                                                    message.m_calculate.m_sender, message.m_calculate.m_route, options))
                        sendResultError((const SGrmRequest *)&message, s_calculateFailed);
                    break;
                }
                case GetRouteSectionsStart:
                    getHierarchicalRouteSections(manager, (const SGrmSectionsRequest *)&message);
                    break;
                case NewRouteSectionEnteredStart:
                    if (!manager->getNewRouteSectionEntered(message.m_orderNumber, message.m_calculate.m_sender,
                                                            message.m_calculate.m_route))
                        sendResultError((const SGrmRequest *)&message, s_sectionEnteredFailed);
                    break;
                case RouteSectionChangedStart:
                    sendResultError((const SGrmRequest *)&message, s_sectionChangedMissing);
                    break;
                case RouteCalculateStart: {
                    char error[128];
                    hbMemset(error, 0, sizeof error);
                    if (!manager->calculateRoute(message.m_orderNumber, message.m_calculate.m_sender.m_device,
                                                 message.m_calculate.m_sender.m_instance, message.m_calculate.m_route,
                                                 message.m_calculate.m_options, message.m_calculate.m_destinations,
                                                 error, sizeof error))
                        sendResultError((const SGrmRequest *)&message, error);
                    break;
                }
                case DeviationCalculateStart:
                    if (manager->calculateDeviation(&message.m_calculate.m_options))
                        sendDeviationCalculated(message.m_orderNumber, (unsigned short)message.m_calculate.m_route,
                                                message.m_calculate.m_sender);
                    else
                        sendResultError((const SGrmRequest *)&message, s_noDeviationRoute);
                    break;
                case GetRouteInfoStart: {
                    types.init(message.m_plain.m_types, message.m_plain.m_typeCount);
                    segments.init(message.m_plain.m_segments, 4);
                    if (!manager->getPlainSections(message.m_orderNumber, message.m_plain.m_route, segments,
                                                   segments.at(0), isRead, types))
                        sendResultError((const SGrmRequest *)&message, 0);
                    break;
                }
                case GetAvailableRouteInfoStart:
                    if (!manager->getAvailableRoute(message.m_orderNumber, message.m_plain.m_route))
                        sendResultError((const SGrmRequest *)&message, s_availableRouteFailed);
                    break;
                case GetSegmentsStart: {
                    filter.init(message.m_sections.m_types, message.m_sections.m_typeCount);
                    if (!manager->getHierarchicalRouteSections(
                            message.m_orderNumber, message.m_orderType, message.m_sections.m_sender,
                            message.m_sections.m_route, &message.m_sections.m_segment, message.m_sections.m_level,
                            message.m_sections.m_getOption, message.m_sections.m_count, message.m_sections.m_skip,
                            filter, &message.m_sections.m_scope, isRead))
                        sendResultError((const SGrmRequest *)&message, s_sectionsFailed);
                    break;
                }
                case ReorderTripDefinitionStart:
                    if (!manager->reorderTrip(message.m_orderNumber, ReorderTripDefinitionStart,
                                              message.m_calculate.m_sender))
                        sendResultError((const SGrmRequest *)&message, s_reorderFailed);
                    break;
                case SRouteMessage::TourImportStart:
                    if (!guidedTourSource()->import(message.m_orderNumber))
                        sendResultError((const SGrmRequest *)&message, s_tourImportFailed);
                    else
                        grmNotifications()->setSegments(8, 0);
                    break;
                default:
                    sendResultError((const SGrmRequest *)&message, s_unknownOrder);
                    break;
                }
            }
        }
    }
    return isRead;
}
