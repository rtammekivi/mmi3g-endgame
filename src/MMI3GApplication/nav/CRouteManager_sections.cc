/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN13CHRISegmentIdC1ERK16SPackedSegmentId=0x08213e40 _ZN15CSectionOptionsC1ERK13CSectionTypes=0x082023fc _ZN15CSectionOptionsD1Ev=0x081ff39c */
#pragma interface
#include "CGrmCommunication.h"
#include "CHRISegmentId.h"
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern char grmWarningTrace[] __asm__("d_09b0dae8");
extern void *engineTiming __asm__("d_09874e68");
extern const char s_hierarchical[] __asm__("s_0941a8d0");
extern const char s_start[] __asm__("s_0941a8ec");
extern const char s_mapDisplay[] __asm__("s_0941a924");
extern const char s_scope[] __asm__("s_0941a940");
extern const char s_request[] __asm__("s_0941a948");
extern const char s_noMessage[] __asm__("s_0941a98c");
extern const char s_wrongLevel[] __asm__("s_0941a9ac");
extern const char s_end[] __asm__("s_0941aa50");
extern const char s_none[] __asm__("d_094193c0");

void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");

class CSectionTypes;

class CSectionOptions {
public:
    CSectionOptions(const CSectionTypes &types);
    ~CSectionOptions();

private:
    int m_data[13];
};

class CSectionMessage {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void release();
    virtual void pad3();
    virtual void pad4();
    virtual void clear();

    void init(int orderNumber, int orderType, const SGrmSender &sender, int route) __asm__("FUN_08207320");
};

class CRouteManager {
public:
    enum ELevel {
        eOwnLevel = 16,
        eNextLevel,
        eSiblings,
        eSegments = 64,
        eManeuvers,
        eStreets,
        eTmc,
        ePois,
        eSigns,
        eLanes,
        eExpanded
    };

    int getHierarchicalRouteSections(int orderNumber, int orderType, const SGrmSender &sender, int route,
                                     const SPackedSegmentId *segment, char level, int getOption, int count, int skip,
                                     const CSectionTypes *types, const SPackedSegmentId *scope, int isMapDisplay)
        __asm__("FUN_082011b8");

private:
    int isLevelCorrect(int isMapDisplay, int level) __asm__("FUN_081fd7b0");
    CSectionMessage *acquireMessage(int isMapDisplay) __asm__("FUN_081ff2bc");
    int getSectionsBySegmentId(const CHRISegmentId *segment, const CHRISegmentId *scope, int count, int skip, int level,
                               int getOption, int isSibling, const CSectionOptions *options, CSectionMessage *message,
                               int isMapDisplay) __asm__("FUN_08201014");
};

int CRouteManager::getHierarchicalRouteSections(const int orderNumber, const int orderType, const SGrmSender &sender,
                                                const int route, const SPackedSegmentId *segment, char level,
                                                const int getOption, const int count, const int skip,
                                                const CSectionTypes *types, const SPackedSegmentId *scope,
                                                const int isMapDisplay)
{
    const char *name = s_hierarchical;
    traceTiming(engineTiming, s_start);
    if (isMapDisplay)
        name = s_mapDisplay;
    CHRISegmentId segmentId(*segment);
    segmentId.trace(grmTrace, name, s_none);
    CHRISegmentId scopeId(*scope);
    scopeId.trace(grmTrace, name, s_scope);
    navTrace(grmTrace, s_request, name, level, getOption, count, skip);
    int isSibling = 0;
    int detailLevel;
    if (level <= 15) {
        detailLevel = segmentId.kind() + level;
    } else {
        switch (level) {
        case eOwnLevel:
            detailLevel = segmentId.kind();
            break;
        case eNextLevel:
            detailLevel = segmentId.kind() + 1;
            break;
        case eSiblings:
            isSibling = 1;
            detailLevel = segmentId.kind();
            break;
        case eSegments:
            detailLevel = 2;
            break;
        case eManeuvers:
            detailLevel = 3;
            break;
        case eStreets:
            detailLevel = 4;
            break;
        case ePois:
            detailLevel = 5;
            break;
        case eTmc:
            detailLevel = 16;
            break;
        case eSigns:
            detailLevel = 17;
            break;
        case eLanes:
            detailLevel = 6;
            break;
        case eExpanded:
            detailLevel = segmentId.kind() + 1;
            break;
        default:
            detailLevel = -1;
            break;
        }
    }
    int isSent;
    if (isLevelCorrect(isMapDisplay, detailLevel)) {
        CSectionOptions options(*types);
        CSectionMessage *message = acquireMessage(isMapDisplay);
        if (!message) {
            navTrace(grmWarningTrace, s_noMessage, name);
            isSent = 0;
        } else {
            message->clear();
            message->init(orderNumber, orderType, sender, route);
            isSent = getSectionsBySegmentId(&segmentId, &scopeId, count, skip, detailLevel, getOption, isSibling,
                                            &options, message, isMapDisplay);
        }
    } else {
        isSent = 0;
        navTrace(grmErrorTrace, s_wrongLevel, level, count, skip, route);
    }
    traceTiming(engineTiming, s_end);
    return isSent;
}
