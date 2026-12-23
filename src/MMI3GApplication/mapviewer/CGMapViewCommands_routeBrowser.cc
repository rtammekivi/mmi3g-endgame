/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGMapViewValuesC1Ev=0x08d2e414 _ZN15CGMapViewValuesD1Ev=0x08d2c184 _ZN17CRouteSegmentCardC1ERK10CSegmentIdiiii=0x08338994 _ZN17CRouteSegmentCardD1Ev=0x08338b08 _ZN16CRouteDescriptorC1ERKS_=0x08d306bc _ZN16CRouteDescriptorD1Ev=0x08d30690 */
#pragma interface
#include "CGMapViewCommands.h"
#include "CHBTrace.h"

extern CMapViewerRequest routeBrowserDumpInfosRequest __asm__("d_09d0d698");
extern const CMapViewerParameter routeBrowserDumpInfosRoleName __asm__("d_09d0d688");
extern const CMapViewerResult routeBrowserDumpInfosResult __asm__("d_09d0d680");
extern CMapViewerRequest routeBrowserSetRouteSegmentCardRequest __asm__("d_09d0d7e4");
extern const CMapViewerParameter routeBrowserSetRouteSegmentCardNavId __asm__("d_09d0d7d4");
extern const CMapViewerParameter routeBrowserSetRouteSegmentCardId0 __asm__("d_09d0d7c4");
extern const CMapViewerParameter routeBrowserSetRouteSegmentCardId1 __asm__("d_09d0d7b4");
extern const CMapViewerParameter routeBrowserSetRouteSegmentCardId2 __asm__("d_09d0d7a4");
extern const CMapViewerParameter routeBrowserSetRouteSegmentCardId3 __asm__("d_09d0d794");
extern const CMapViewerParameter routeBrowserSetRouteSegmentCardUpdateCounter __asm__("d_09d0d784");
extern const CMapViewerParameter routeBrowserSetRouteSegmentCardRawRouteIndexStart __asm__("d_09d0d774");
extern const CMapViewerParameter routeBrowserSetRouteSegmentCardRawRouteIndexEnd __asm__("d_09d0d764");
extern const CMapViewerParameter routeBrowserSetRouteSegmentCardDetailLevel __asm__("d_09d0d754");
extern const CMapViewerResult routeBrowserSetRouteSegmentCardResult __asm__("d_09d0d74c");
extern CMapViewerRequest routeBrowserDumpTestValuesRequest __asm__("d_09d0d664");
extern const CMapViewerResult routeBrowserDumpTestValuesResult __asm__("d_09d0d65c");
extern const char textChangeFlags[] __asm__("s_09835250");
extern const char textSegment[] __asm__("s_09835674");
extern const char textUpdateCounter[] __asm__("s_098356d0");
extern const char textStartIndex[] __asm__("s_098356e4");
extern const char textEndIndex[] __asm__("s_098356f8");
extern const char textDetailLevel[] __asm__("s_0983570c");
extern const char textWay[] __asm__("s_09835688");
extern const char textSeparator[] __asm__("s_098356a8");
extern const char textRouteCard[] __asm__("s_098356b0");
extern const char textRouteSegmentCard[] __asm__("s_098356bc");
extern const char textDescriptorRouteCard[] __asm__("s_09835720");
extern const char textDescriptorWay[] __asm__("s_0983574c");
extern const char textDescriptorSegmentCard[] __asm__("s_0983576c");
extern const char textVisibility[] __asm__("s_098357a0");
extern const char textForwardStyle[] __asm__("s_098357b4");
extern const char textBackwardStyle[] __asm__("s_098357c8");
extern const char textZoomability[] __asm__("s_098357dc");
extern const CHBTraceInfo dumpTraceInfo __asm__("d_09d0eba4");

struct CSegmentId {
    CSegmentId() {}
    void set(int id0, int id1, int id2, int id3)
    {
        m_id[0] = id0;
        m_id[1] = id1;
        m_id[2] = id2;
        m_id[3] = id3;
    }

    CSegmentId &operator=(const CSegmentId &other)
    {
        m_id[0] = other.m_id[0];
        m_id[1] = other.m_id[1];
        m_id[2] = other.m_id[2];
        m_id[3] = other.m_id[3];
        m_navId = other.m_navId;
        return *this;
    }

    const char *format(char *text) const __asm__("FUN_08ca8c50");

    int m_id[4];
    char m_navId;
};

class CRouteWay {
public:
    CSegmentId segment() const __asm__("FUN_08164ee0");
    int updateCounter() const __asm__("FUN_08d3c78a");
};

class CRouteSegmentList {
public:
    int count() const { return m_count; }
    const CRouteWay &at(int index) const __asm__("FUN_08164f70");

private:
    int m_count;
};

class CRouteWayList {
public:
    int count() const { return m_count; }
    const CRouteWay &at(int index) const __asm__("FUN_08d46b18");

    int m_count;
};

class CRouteCard {
public:
    const CRouteWay &way(int index) const { return m_ways.at(index); }
    virtual ~CRouteCard();
    int count() const { return m_ways.m_count; }

    CRouteWayList m_ways;
};

class CRouteSegmentCard {
public:
    CRouteSegmentCard(const CSegmentId &segment, int updateCounter, int startIndex, int endIndex, int detailLevel);
    virtual ~CRouteSegmentCard();
    CRouteSegmentCard &operator=(const CRouteSegmentCard &other)
    {
        if (this != &other) {
            m_segment = other.m_segment;
            m_updateCounter = other.m_updateCounter;
            m_startIndex = other.m_startIndex;
            m_endIndex = other.m_endIndex;
            m_detailLevel = other.m_detailLevel;
        }
        return *this;
    }

    CSegmentId m_segment;
    int m_updateCounter;
    int m_startIndex;
    int m_endIndex;
    int m_detailLevel;
};

class CRouteDescriptor {
public:
    CRouteDescriptor(const CRouteDescriptor &other);
    ~CRouteDescriptor();

    const CRouteCard &routeCard() const __asm__("FUN_08d30710");
    const CRouteSegmentCard &segmentCard() const __asm__("FUN_08d30722");

    int m_hasRouteCard;
    int m_hasSegmentCard;
    int m_8[22];
    int m_visibility;
    int m_forwardStyle;
    int m_backwardStyle;
    int m_zoomability;
};

class CRouteDescriptorList {
public:
    int count() const { return m_count; }
    const CRouteDescriptor &at(int index) const __asm__("FUN_08d46b50");

private:
    int m_count;
};

struct CCurrentRoute {
    CSegmentId m_segment;
    CRouteSegmentList m_ways;
};

extern CCurrentRoute currentRoute __asm__("d_09d0ec88");
extern CRouteCard routeCard __asm__("d_09d0ebb0");
struct CTestRoutes {
    CRouteSegmentCard m_segmentCard;
    CRouteDescriptorList m_descriptors;
};

extern CTestRoutes testRoutes __asm__("d_09d0ebe0");

int handleRouteBrowserDumpInfos() __asm__("FUN_08d43b50");

int handleRouteBrowserDumpInfos()
{
    CHBTrace trace(&dumpTraceInfo);
    CHBString roleName;
    routeBrowserDumpInfosRequest.argument(routeBrowserDumpInfosRoleName, roleName);
    trace.info(textChangeFlags, 0, 1, 2);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewParameters parameters;
        view->dump(eDumpInfos, parameters);
        routeBrowserDumpInfosRequest.setResult(routeBrowserDumpInfosResult, CHBString(textOk));
    } else {
        routeBrowserDumpInfosRequest.setResult(routeBrowserDumpInfosResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleRouteBrowserSetRouteSegmentCard() __asm__("FUN_08d439f8");

int handleRouteBrowserSetRouteSegmentCard()
{
    int navId;
    routeBrowserSetRouteSegmentCardRequest.argument(routeBrowserSetRouteSegmentCardNavId, navId);
    int id0;
    routeBrowserSetRouteSegmentCardRequest.argument(routeBrowserSetRouteSegmentCardId0, id0);
    int id1;
    routeBrowserSetRouteSegmentCardRequest.argument(routeBrowserSetRouteSegmentCardId1, id1);
    int id2;
    routeBrowserSetRouteSegmentCardRequest.argument(routeBrowserSetRouteSegmentCardId2, id2);
    int id3;
    routeBrowserSetRouteSegmentCardRequest.argument(routeBrowserSetRouteSegmentCardId3, id3);
    int updateCounter;
    routeBrowserSetRouteSegmentCardRequest.argument(routeBrowserSetRouteSegmentCardUpdateCounter, updateCounter);
    int startIndex;
    routeBrowserSetRouteSegmentCardRequest.argument(routeBrowserSetRouteSegmentCardRawRouteIndexStart, startIndex);
    int endIndex;
    routeBrowserSetRouteSegmentCardRequest.argument(routeBrowserSetRouteSegmentCardRawRouteIndexEnd, endIndex);
    int detailLevel;
    routeBrowserSetRouteSegmentCardRequest.argument(routeBrowserSetRouteSegmentCardDetailLevel, detailLevel);
    CSegmentId segment;
    segment.m_navId = navId;
    segment.set(id0, id1, id2, id3);
    testRoutes.m_segmentCard = CRouteSegmentCard(segment, updateCounter, startIndex, endIndex, detailLevel);
    routeBrowserSetRouteSegmentCardRequest.setResult(routeBrowserSetRouteSegmentCardResult, CHBString(textOk));
    return 0;
}

int handleRouteBrowserDumpTestValues() __asm__("FUN_08d46b88");

int handleRouteBrowserDumpTestValues()
{
    CHBTrace trace(&dumpTraceInfo);
    char text[36];
    trace.info(textSegment, currentRoute.m_segment.format(text));
    for (int i = 0; i < currentRoute.m_ways.count(); i++) {
        const char *segment = currentRoute.m_ways.at(i).segment().format(text);
        int updateCounter = currentRoute.m_ways.at(i).updateCounter();
        trace.info(textWay, i, segment, updateCounter);
    }
    trace.info(textSeparator);
    trace.info(textRouteCard);
    for (int i = 0; i < routeCard.count(); i++) {
        const char *segment = routeCard.way(i).segment().format(text);
        int updateCounter = routeCard.way(i).updateCounter();
        trace.info(textWay, i, segment, updateCounter);
    }
    trace.info(textSeparator);
    trace.info(textRouteSegmentCard);
    trace.info(textSegment, testRoutes.m_segmentCard.m_segment.format(text));
    trace.info(textUpdateCounter, testRoutes.m_segmentCard.m_updateCounter);
    trace.info(textStartIndex, testRoutes.m_segmentCard.m_startIndex);
    trace.info(textEndIndex, testRoutes.m_segmentCard.m_endIndex);
    trace.info(textDetailLevel, testRoutes.m_segmentCard.m_detailLevel);
    for (int i = 0; i < testRoutes.m_descriptors.count(); i++) {
        CRouteDescriptor descriptor(testRoutes.m_descriptors.at(i));
        if (descriptor.m_hasRouteCard) {
            const CRouteCard &card = descriptor.routeCard();
            trace.info(textSeparator);
            trace.info(textDescriptorRouteCard, i);
            for (int j = 0; j < card.m_ways.count(); j++) {
                const char *segment = card.m_ways.at(j).segment().format(text);
                int updateCounter = card.m_ways.at(j).updateCounter();
                trace.info(textDescriptorWay, j, segment, updateCounter);
            }
        }
        if (descriptor.m_hasSegmentCard) {
            const CRouteSegmentCard &card = descriptor.segmentCard();
            trace.info(textSeparator);
            trace.info(textDescriptorSegmentCard, i);
            trace.info(textSegment, card.m_segment.format(text));
            trace.info(textUpdateCounter, card.m_updateCounter);
            trace.info(textStartIndex, card.m_startIndex);
            trace.info(textEndIndex, card.m_endIndex);
            trace.info(textDetailLevel, card.m_detailLevel);
        }
        trace.info(textVisibility, descriptor.m_visibility);
        trace.info(textForwardStyle, descriptor.m_forwardStyle);
        trace.info(textBackwardStyle, descriptor.m_backwardStyle);
        trace.info(textZoomability, descriptor.m_zoomability);
    }
    routeBrowserDumpTestValuesRequest.setResult(routeBrowserDumpTestValuesResult, CHBString(textOk));
    return 0;
}
