/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
#pragma interface
#include "CHRISegmentId.h"
#include "navTrace.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern char grmWarningTrace[] __asm__("d_09b0dae8");
extern void *engineTiming __asm__("d_09874e68");
extern const char s_tourSibling[] __asm__("s_0941a350");
extern const char s_noRoute[] __asm__("s_0941a39c");
extern const char s_tourFailed[] __asm__("s_0941a3e4");
extern const char s_trailFailed[] __asm__("s_0941a43c");
extern const char s_noWay[] __asm__("s_0941a48c");
extern const char s_ignoreBoundary[] __asm__("s_0941a4d4");
extern const char s_currentPosition[] __asm__("s_0941a53c");
extern const char s_noRequest[] __asm__("s_0941a588");
extern const char s_noOutput[] __asm__("s_0941a5e0");
extern const char s_start[] __asm__("s_0941a63c");
extern const char s_end[] __asm__("s_0941a680");
extern const char s_invalidParameters[] __asm__("s_0941a828");
extern const char s_onlyFirstLevel[] __asm__("s_0941a89c");

void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");

struct SWay {
    int m_data[52];
};

class CSectionOptions {
public:
    CSectionOptions &operator=(const CSectionOptions &other) __asm__("FUN_082004b0");

private:
    int m_data[13];
};

class CRouteListRequest {
public:
    int m_0[1039];
    struct SSelection {
        int m_0;
        SWay *m_way;
        int m_hasWay;
        int m_start;
        int m_end;
        char m_kind;
        int m_count;
        int m_first;
    } m_selection;
    CSectionOptions m_options;
    short m_maximum;
    int m_isWithNames;
    int m_isDetailed;
    int m_isWithPictures;
    short m_trail;
    int m_tour;
};

class CRouteListRequestPool {
public:
    CRouteListRequest *acquire() __asm__("FUN_081fd7fc");
    void release(CRouteListRequest *request) __asm__("FUN_081fd868");
};

CRouteListRequestPool *requestPool() __asm__("FUN_08202d6c");

class CGuidedTour;
class CTrail;

class CSectionMessage {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void release();
    virtual void pad3();
    virtual void pad4();
    virtual void clear();

    void send() __asm__("FUN_08207488");
    int addTourSegment(CGuidedTour *tour, const CSectionOptions *options) __asm__("FUN_082056d0");
    int addTrailSegment(CTrail *trail, const CSectionOptions *options) __asm__("FUN_082058e4");
};

class CRouteListOutput {
public:
    void setMessage(CSectionMessage *message) __asm__("FUN_081fd0aa");
    void setRequest(CRouteListRequest *request) __asm__("FUN_08222f44");
    void reset() __asm__("FUN_081fd97c");
};

class CRouteListOutputPool {
public:
    CRouteListOutput *acquire() __asm__("FUN_081fd8d4");
};

CRouteListOutputPool *outputPool() __asm__("FUN_082035a4");

class CRouteListEngine {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void execute(CRouteListRequest *request, CRouteListOutput *output, int option);
};

CRouteListEngine *routeListEngine() __asm__("FUN_08223008");
CRouteListEngine *poiListEngine() __asm__("FUN_0821cae4");
CRouteListEngine *tmcListEngine() __asm__("FUN_0821eee0");
CRouteListEngine *signListEngine() __asm__("FUN_0821b974");

int currentPosition(const SWay *way) __asm__("FUN_082293cc");

class CNodeWithWay {
public:
    const SWay *way() const __asm__("FUN_08214880");
};

class CTrail {
public:
    const CHRISegmentId *id() const __asm__("FUN_081fd2f0");
};

class CGuidedTour {
public:
    int tourId() const __asm__("FUN_081fd302");
    int destinations(int start, int end, const CSectionOptions *options, CSectionMessage *message)
        __asm__("FUN_08215ab4");
};

class CGetOption {
public:
    void set(unsigned short options) __asm__("FUN_081fd92c");
    int isSet(int option) const __asm__("FUN_081fd93c");

private:
    unsigned short m_options;
};

class CPoiOption {
public:
    void set(unsigned short options) __asm__("FUN_081fd954");
    int isSet(int option) const __asm__("FUN_081fd964");

private:
    unsigned short m_options;
};

class CRouteManager {
public:
    int getSections(const CHRISegmentId *segment, const CHRISegmentId *scope, int count, int skip, int level,
                    int getOption, int isSibling, const CSectionOptions *options, CSectionMessage *message)
        __asm__("FUN_082007dc");
    int getFirstLevelSections(const CHRISegmentId *segment, int count, int skip, int getOption,
                              const CSectionOptions *options, CSectionMessage *message, int isMapDisplay)
        __asm__("FUN_08200dac");
    int getSectionsBySegmentId(const CHRISegmentId *segment, const CHRISegmentId *scope, int count, int skip, int level,
                               int getOption, int isSibling, const CSectionOptions *options, CSectionMessage *message,
                               int isMapDisplay) __asm__("FUN_08201014");

private:
    enum ELevel { eStreets = 4, ePois, eLanes, eTrails, eGuidedTours, eTmc = 16, eSigns };

    static int isRouteLevel(int level) { return (level >= 1 && level <= 4) || level == eLanes; }
    static int isSectionLevel(int level)
    {
        return (level >= 1 && level <= 4) || level == eTmc || level == eSigns || level == eLanes;
    }
    static int isMissing(CNodeWithWay *node, CTrail *trail, CGuidedTour *tour) { return !node && !trail && !tour; }
    static int isRangeWrong(int count, int skip) { return count < -1 || skip < 0; }

    void getTrails(const CSectionOptions *options, CSectionMessage *message, const CHRISegmentId *segment,
                   int isMapDisplay) __asm__("FUN_082184c0");
    CNodeWithWay *findNodeWithWay(const CHRISegmentId *segment) __asm__("FUN_082184f8");
    CTrail *findTrail(const CHRISegmentId *segment) __asm__("FUN_082185b4");
    CGuidedTour *findGuidedTour(const CHRISegmentId *segment, int isPoiLevel) __asm__("FUN_082185d0");
    int getRoot(const CSectionOptions *options, CSectionMessage *message) __asm__("FUN_081fe288");
    int getDirectory(int count, const CSectionOptions *options, CSectionMessage *message, int isMapDisplay)
        __asm__("FUN_081fe1e4");
    int getSegment(const CHRISegmentId *segment, const CSectionOptions *options, CSectionMessage *message)
        __asm__("FUN_081fe300");
};

int CRouteManager::getSections(const CHRISegmentId *segment, const CHRISegmentId *scope, int count, int skip, int level,
                               int getOption, int isSibling, const CSectionOptions *const options,
                               CSectionMessage *const message)
{
    int isWithNames = 0;
    int isDetailed = 0;
    int isWithPictures = 0;
    int isTourSibling = 0;
    int start;
    int end;
    if (isSibling) {
        start = segment->exit() + 1;
        end = -1;
        if (segment->level() == eGuidedTours && scope->level() == eTrails) {
            isTourSibling = 1;
            navTrace(grmTrace, s_tourSibling);
        }
    } else {
        start = segment->entry();
        end = segment->exit();
    }
    if (!scope->isDirectory()) {
        if (start < scope->entry())
            start = scope->entry();
        if (end > scope->exit())
            end = scope->exit();
        else if (end == -1 && scope->exit() != -1)
            end = scope->exit();
    }
    CNodeWithWay *node = findNodeWithWay(segment);
    CTrail *trail = findTrail(segment);
    CGuidedTour *tour = findGuidedTour(segment, level == ePois);
    if (isMissing(node, trail, tour) && !isTourSibling) {
        navTrace(grmWarningTrace, s_noRoute);
        message->release();
        return 0;
    }
    CGetOption option;
    if (isSectionLevel(level)) {
        if (isTourSibling) {
            getTrails(options, message, segment, 0);
            message->send();
            message->release();
            return 1;
        }
        if (tour) {
            int isSent = 0;
            if (segment->extra() == 0 && level <= 1) {
                if (message->addTourSegment(tour, options) == 0)
                    isSent = 1;
                else
                    navTrace(grmErrorTrace, s_tourFailed);
            } else {
                int count;
                if (isSibling)
                    count = tour->destinations(segment->extra(), 0, options, message);
                else
                    count = tour->destinations(0, 0, options, message);
                isSent = count != 0;
            }
            if (isSent)
                message->send();
            message->release();
            return isSent;
        }
        if (trail) {
            if (message->addTrailSegment(trail, options) != 0) {
                navTrace(grmErrorTrace, s_trailFailed);
                message->release();
                return 0;
            }
            message->send();
            message->release();
            return 1;
        }
        if (!node) {
            navTrace(grmWarningTrace, s_noWay);
            message->release();
            return 0;
        }
        option.set(getOption);
        if (option.isSet(128)) {
            if (!scope->isDirectory())
                navTrace(grmErrorTrace, s_ignoreBoundary);
            end = -1;
        }
        if (option.isSet(32)) {
            if (segment->entry() == -1) {
                navTrace(grmTrace, s_currentPosition);
                start = currentPosition(node->way());
            }
        }
        if (option.isSet(16) || level == eStreets)
            isDetailed = 1;
    } else if (level == ePois) {
        CPoiOption poiOption;
        poiOption.set(getOption);
        if (poiOption.isSet(16))
            isWithNames = 1;
        if (poiOption.isSet(8))
            isWithPictures = 1;
    }
    CRouteListRequest *request = requestPool()->acquire();
    if (!request) {
        navTrace(grmWarningTrace, s_noRequest);
        message->release();
        return 0;
    }
    CRouteListOutput *output = outputPool()->acquire();
    if (!output) {
        requestPool()->release(request);
        navTrace(grmWarningTrace, s_noOutput);
        message->release();
        return 0;
    }
    request->m_selection.m_hasWay = 0;
    request->m_trail = 0;
    request->m_tour = 0;
    if (node) {
        memcpy(request->m_selection.m_way, node->way(), sizeof(SWay));
        request->m_selection.m_hasWay = 1;
    } else if (trail) {
        request->m_trail = trail->id()->trailId();
    } else if (tour) {
        request->m_tour = tour->tourId();
    }
    request->m_selection.m_kind = level;
    request->m_selection.m_start = start;
    request->m_selection.m_end = end;
    request->m_selection.m_count = count;
    request->m_options = *options;
    request->m_selection.m_first = skip;
    request->m_maximum = 0;
    request->m_isWithNames = isWithNames;
    request->m_isDetailed = isDetailed;
    request->m_isWithPictures = isWithPictures;
    message->clear();
    output->reset();
    output->setMessage(message);
    output->setRequest(request);
    if (isRouteLevel(level)) {
        traceTiming(engineTiming, s_start);
        routeListEngine()->execute(request, output, 0);
        traceTiming(engineTiming, s_end);
    } else if (level == ePois) {
        poiListEngine()->execute(request, output, 0);
    } else if (level == eTmc) {
        tmcListEngine()->execute(request, output, 0);
    } else if (level == eSigns) {
        signListEngine()->execute(request, output, 0);
    }
    return 1;
}

int CRouteManager::getSectionsBySegmentId(const CHRISegmentId *segment, const CHRISegmentId *scope, int count,
                                          const int skip, const int level, const int getOption, const int isSibling,
                                          const CSectionOptions *const options, CSectionMessage *const message,
                                          const int isMapDisplay)
{
    if (isRangeWrong(count, skip)) {
        navTrace(grmWarningTrace, s_invalidParameters, count, skip);
        message->release();
        return 0;
    }
    if (segment->isDirectory()) {
        if (level == 0)
            return getRoot(options, message);
        return getDirectory(count, options, message, isMapDisplay);
    }
    if (segment->kind() == 0) {
        switch (level) {
        case 0:
            return getSegment(segment, options, message);
        case 1:
            return getFirstLevelSections(segment, count, skip, getOption, options, message, isMapDisplay);
        default:
            navTrace(grmWarningTrace, s_onlyFirstLevel);
            message->release();
            return 0;
        }
    }
    return getSections(segment, scope, count, skip, level, getOption, isSibling, options, message);
}
