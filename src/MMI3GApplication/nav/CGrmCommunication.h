#ifndef CGRMCOMMUNICATION_H
#define CGRMCOMMUNICATION_H

struct SGrmSender {
    int m_device;
    int m_instance;
};

struct SGrmResult {
    int m_orderNumber;
    int m_orderType;
    int m_result;
    SGrmSender m_sender;
    int m_count;
    int m_start;
    int m_end;
    int m_32[5];
    int m_52;
    int m_56;
    int m_60[252];
};

struct SGrmQueueHeader {
    int m_orderNumber;
    int m_orderType;
    int m_result;
    SGrmSender m_sender;
    int m_size;
    int m_24[3];
};

struct SGrmRequest {
    int m_orderNumber;
    int m_orderType;
    union {
        int m_count;
        int m_device;
        SGrmSender m_sender;
        struct {
            int m_segment;
            SGrmSender m_sender;
        } m_segments;
    };
};

class CGrmText {
public:
    const char *data() const __asm__("FUN_08208408");
    int size() const __asm__("FUN_0820841c");
};

class CSegmentList {
public:
    const int &at(unsigned index) const __asm__("FUN_08208754");
    unsigned count() const __asm__("FUN_08208768");
};

class CRouteManager;
struct SGrmSectionsRequest;

class CGrmCommunication {
public:
    enum EOrder {
        DeviationCalculateStart = 59,
        DeviationCalculateResult,
        GetRouteInfoStart,
        GetRouteInfoResult,
        GetAvailableRouteInfoStart,
        GetAvailableRouteInfoResult,
        TripDestinationInfoStart = 70,
        TripDestinationInfoResult,
        RouteCalculateStart = 96,
        RouteCalculateResult,
        DeviationSegmentsGetStart,
        DeviationSegmentsGetResult,
        GetRouteSectionsStart,
        GetRouteSectionsResult,
        NewRouteSectionEnteredStart,
        NewRouteSectionEnteredResult,
        RouteSectionChangedStart,
        RouteSectionChangedResult,
        ReorderTripDefinitionStart,
        ReorderTripDefinitionResult,
        GetSegmentsStart = 110,
        GetSegmentsResult,
        VicinityDescriptionStart = 806,
        VicinityDescriptionResult,
        TrailStoreStart = 4104,
        TrailStoreResult,
        TrailVisibilityStart,
        TrailVisibilityResult,
        TrailDeleteStart,
        TrailDeleteResult
    };

    int isRGActive(int update) __asm__("FUN_08208660");
    void startRouteGuidance(int route, unsigned options, int time) __asm__("FUN_082084b0");
    int setTrafficJam(int length, int time) __asm__("FUN_082085d8");
    void sendRouteCalculateResult(int orderNumber, int device) __asm__("FUN_08208c88");
    void sendRouteInfo(int orderNumber, int device, const CSegmentList &segments, const CGrmText &text, int end, int start) __asm__("FUN_08208cc0");
    void getHierarchicalRouteSections(CRouteManager *manager, const SGrmSectionsRequest *request) __asm__("FUN_08208ae8");
    void sendDeviationSegments(int orderNumber, const SGrmSender &sender, int count) __asm__("FUN_08208d6c");
    void sendDeviationCalculated(int orderNumber, int count, const SGrmSender &sender) __asm__("FUN_08208b78");
    void sendRouteCalculated(int orderNumber, int device, const CGrmText &text) __asm__("FUN_08208bd0");
    void sendNewRouteSectionEntered(int orderNumber, const SGrmSender &sender, int count, int start, int end) __asm__("FUN_08208da4");
    void sendResultError(const SGrmRequest *request, const char *text) __asm__("FUN_0820899c");
    void sendQueueResultError(const SGrmRequest *request, const char *text) __asm__("FUN_08209164");

    int processMessages(CRouteManager *manager) __asm__("FUN_0820923c");

    static void sendToQueue(const SGrmResult *result) __asm__("FUN_082088c4");
    static void sendToQueue(const SGrmQueueHeader *header) __asm__("FUN_08209084");
    static void sendBuffer(int orderNumber, int priority, const SGrmSender *sender, const char *data, int size) __asm__("FUN_08208794");

private:
    static int queueSize(const SGrmQueueHeader *header) __asm__("FUN_08209030");
    void setState(int state) __asm__("FUN_0820847c");

    int m_state;
    int m_active;
};

#endif
