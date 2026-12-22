/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 _ZN15CSectionOptionsC1EPKi=0x08202560 _ZN15CSectionOptionsD1Ev=0x081ff39c _ZN17CRouteListRequestC1Ev=0x081ff3c4 _ZN17CPlainListHandlerC1Ev=0x08222cb8 _ZN17CPlainListHandlerD1Ev=0x081fe40c */
#pragma interface
#include "CGrmCommunication.h"
#include "navTrace.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmWarningTrace[] __asm__("d_09b0dae8");
extern void *engineTiming __asm__("d_09874e68");
extern const char s_firstCall[] __asm__("s_0941a0a4");
extern const char s_guidanceInactive[] __asm__("s_0941a0f0");
extern const char s_noActiveRoute[] __asm__("s_0941a13c");
extern const char s_checkFailed[] __asm__("s_0941a180");
extern const char s_routeUndefined[] __asm__("s_0941a1e0");
extern const char s_firstInvalid[] __asm__("s_0941a228");
extern const char s_noStringList[] __asm__("s_0941a274");
extern const char s_start[] __asm__("s_0941a2c0");
extern const char s_end[] __asm__("s_0941a2e4");
extern const char s_errorState[] __asm__("s_0941a300");

void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");
void releaseSegmentCache() __asm__("FUN_0827d77c");
void releaseNodeCache() __asm__("FUN_0827d848");

struct SWay {
    int m_data[52];
};

class CTripSegment {
public:
    int isValid() const __asm__("FUN_08217baa");
    const SWay *way() const __asm__("FUN_08214880");
};

class CSectionOptions {
public:
    CSectionOptions(const int *types);
    ~CSectionOptions();

    CSectionOptions &operator=(const CSectionOptions &other) __asm__("FUN_082004b0");

private:
    int m_data[13];
};

class CRouteListRequest {
public:
    enum { eMaximum = 56 };

    CRouteListRequest();
    ~CRouteListRequest() {}

    int m_0[1039];
    struct SSelection {
        int m_0;
        SWay *m_way;
        int m_isGuided;
        int m_start;
        int m_end;
        char m_kind;
        int m_count;
        int m_first;
    } m_selection;
    CSectionOptions m_options;
    short m_maximum;
    int m_4244[5];
};

class CStringList {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void clear();
};

class CStringListPool {
public:
    CStringList *acquire() __asm__("FUN_081fd994");
    void release(CStringList *list) __asm__("FUN_081fd9e4");
};

CStringListPool *stringListPool() __asm__("FUN_082037a4");

class CPlainListHandler {
public:
    CPlainListHandler();
    ~CPlainListHandler();

    void setList(CStringList *list) __asm__("FUN_081fd314");
    int isSuccessful() const __asm__("FUN_081fd5b4");
    int errorState() const __asm__("FUN_081fe42c");

private:
    int m_data[7];
};

class CRouteListEngine {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void execute(CRouteListRequest *request, CPlainListHandler *handler, int option);
    virtual void pad3();
    virtual void pad4();
    virtual void finish(CPlainListHandler *handler);
};

CRouteListEngine *routeListEngine() __asm__("FUN_08223008");

class CChangeCounter {
public:
    int end() const __asm__("FUN_081fd274");
    int start() const __asm__("FUN_081fd284");

private:
    int m_data[4];
};

class CRouteManager {
public:
    int getPlainSections(int orderNumber, int device, const CSegmentList &segments, int first, int count,
                         const int *types) __asm__("FUN_082004e4");

private:
    CTripSegment *findTripSegment(int selection) __asm__("FUN_0821817c");
    int checkForChanges(CTripSegment *segment, int *isChanged) __asm__("FUN_081ff440");

    int m_0[37799];
    CGrmCommunication *m_communication;
    int m_151200[438];
    int m_isPlainListRead;
    CChangeCounter m_changes;
};

int CRouteManager::getPlainSections(const int orderNumber, const int device, const CSegmentList &segments, int first,
                                    int count, const int *types)
{
    bool isFirstCall = false;
    if (!m_isPlainListRead) {
        navTrace(grmTrace, s_firstCall);
        m_isPlainListRead = 1;
        isFirstCall = true;
    }
    if (!m_communication->isRGActive(0)) {
        navTrace(grmWarningTrace, s_guidanceInactive);
        return 0;
    }
    CTripSegment *segment = findTripSegment(1);
    if (!segment) {
        navTrace(grmWarningTrace, s_noActiveRoute);
        return 0;
    }
    int isChanged;
    if (isFirstCall && !checkForChanges(segment, &isChanged)) {
        navTrace(grmWarningTrace, s_checkFailed);
        return 0;
    }
    if (!segment->isValid()) {
        navTrace(grmWarningTrace, s_routeUndefined);
        return 0;
    }
    if (first < 0) {
        navTrace(grmWarningTrace, s_firstInvalid, first);
        return 0;
    }
    CStringList *list = stringListPool()->acquire();
    if (!list) {
        navTrace(grmWarningTrace, s_noStringList);
        return 0;
    }
    CSectionOptions options(types);
    CRouteListRequest request;
    memcpy(request.m_selection.m_way, segment->way(), sizeof(SWay));
    request.m_selection.m_start = -1;
    request.m_selection.m_end = -1;
    request.m_selection.m_kind = 3;
    request.m_selection.m_count = count;
    request.m_options = options;
    request.m_selection.m_first = first;
    request.m_maximum = CRouteListRequest::eMaximum;
    CPlainListHandler handler;
    list->clear();
    handler.setList(list);
    traceTiming(engineTiming, s_start);
    routeListEngine()->execute(&request, &handler, 0);
    routeListEngine()->finish(&handler);
    traceTiming(engineTiming, s_end);
    int isSent = 0;
    releaseSegmentCache();
    releaseNodeCache();
    if (handler.isSuccessful()) {
        m_communication->sendRouteInfo(orderNumber, device, segments, *(const CGrmText *)list, m_changes.end(),
                                       m_changes.start());
        isSent = 1;
    }
    stringListPool()->release(list);
    navTrace(grmWarningTrace, s_errorState, handler.errorState());
    return isSent;
}
