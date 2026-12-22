/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CRouteWayC1ERK10CSegmentIdiii=0x08d3c758 _ZN9CRouteWayC1E10CSegmentIdiii=0x08d3c758 _ZN9CRouteWayD1Ev=0x0804d44c _ZN16CRouteDescriptorC1ERK17CRouteSegmentCardiiii=0x08d3063c _ZN16CRouteDescriptorC1ERK10CRouteCardiiii=0x08d305f0 _ZN16CRouteDescriptorD1Ev=0x08d30690 */
#pragma interface
#include "CGMapViewCommands.h"

extern CMapViewerRequest addWayRequest __asm__("d_09d0d8b0");
extern const CMapViewerParameter addWayNavId __asm__("d_09d0d8a0");
extern const CMapViewerParameter addWayId0 __asm__("d_09d0d890");
extern const CMapViewerParameter addWayId1 __asm__("d_09d0d880");
extern const CMapViewerParameter addWayId2 __asm__("d_09d0d870");
extern const CMapViewerParameter addWayId3 __asm__("d_09d0d860");
extern const CMapViewerParameter addWayUpdateCounter __asm__("d_09d0d850");
extern const CMapViewerResult addWayResult __asm__("d_09d0d848");
extern CMapViewerRequest addRouteDescriptorRequest __asm__("d_09d0d730");
extern const CMapViewerParameter addRouteDescriptorIsSegmentCard __asm__("d_09d0d720");
extern const CMapViewerParameter addRouteDescriptorVisibility __asm__("d_09d0d710");
extern const CMapViewerParameter addRouteDescriptorForwardStyle __asm__("d_09d0d700");
extern const CMapViewerParameter addRouteDescriptorBackwardStyle __asm__("d_09d0d6f0");
extern const CMapViewerParameter addRouteDescriptorZoomability __asm__("d_09d0d6e0");
extern const CMapViewerResult addRouteDescriptorResult __asm__("d_09d0d6d8");

struct CSegmentId {
    CSegmentId() {}
    CSegmentId(const CSegmentId &other) : m_navId(other.m_navId)
    {
        m_id[0] = other.m_id[0];
        m_id[1] = other.m_id[1];
        m_id[2] = other.m_id[2];
        m_id[3] = other.m_id[3];
    }
    void setNavId(unsigned char navId) { m_navId = navId; }
    void set(int id0, int id1, int id2, int id3)
    {
        m_id[0] = id0;
        m_id[1] = id1;
        m_id[2] = id2;
        m_id[3] = id3;
    }

    int m_id[4];
    unsigned char m_navId;
};

class CRouteWay {
public:
    CRouteWay(CSegmentId segment, int updateCounter, int first, int last);
    ~CRouteWay();

private:
    int m_0[8];
};

class CRouteWays {
public:
    void append(const CRouteWay &way) { insert(m_count, 1, &way); }

private:
    void insert(int index, int n, const CRouteWay *ways) __asm__("FUN_081651f4");

    int m_count;
};

class CRouteCard;
class CRouteSegmentCard;

class CRouteDescriptor {
public:
    CRouteDescriptor(const CRouteCard &card, int visibility, int forwardStyle, int backwardStyle, int zoomability);
    CRouteDescriptor(const CRouteSegmentCard &card, int visibility, int forwardStyle, int backwardStyle, int zoomability);
    ~CRouteDescriptor();

private:
    int m_0[28];
};

class CRouteDescriptors {
public:
    void append(const CRouteDescriptor &descriptor) { insert(m_count, 1, &descriptor); }

private:
    void insert(int index, int n, const CRouteDescriptor *descriptors) __asm__("FUN_081174d4");

    int m_count;
};

extern CRouteWays currentRouteWays __asm__("d_09d0ec9c");
extern const CRouteCard testRouteCard __asm__("d_09d0ebb0");
extern const CRouteSegmentCard testSegmentCard __asm__("d_09d0ebe0");
extern CRouteDescriptors testRouteDescriptors __asm__("d_09d0ec08");

int handleRouteBrowserAddWay() __asm__("FUN_08d482cc");

int handleRouteBrowserAddWay()
{
    int navId;
    addWayRequest.argument(addWayNavId, navId);
    int id0;
    addWayRequest.argument(addWayId0, id0);
    int id1;
    addWayRequest.argument(addWayId1, id1);
    int id2;
    addWayRequest.argument(addWayId2, id2);
    int id3;
    addWayRequest.argument(addWayId3, id3);
    int updateCounter;
    addWayRequest.argument(addWayUpdateCounter, updateCounter);
    CSegmentId segment;
    segment.setNavId(navId);
    segment.set(id0, id1, id2, id3);
    currentRouteWays.append(CRouteWay(segment, updateCounter, 0, 0));
    addWayRequest.setResult(addWayResult, CHBString(textOk));
    return 0;
}

int handleRouteBrowserAddRouteDescriptor() __asm__("FUN_08d4844c");

int handleRouteBrowserAddRouteDescriptor()
{
    int value;
    addRouteDescriptorRequest.argument(addRouteDescriptorIsSegmentCard, value);
    const int isSegmentCard = value != 0;
    addRouteDescriptorRequest.argument(addRouteDescriptorVisibility, value);
    const int visibility = value;
    int forwardStyle;
    addRouteDescriptorRequest.argument(addRouteDescriptorForwardStyle, forwardStyle);
    int backwardStyle;
    addRouteDescriptorRequest.argument(addRouteDescriptorBackwardStyle, backwardStyle);
    addRouteDescriptorRequest.argument(addRouteDescriptorZoomability, value);
    const int zoomability = value;
    if (isSegmentCard)
        testRouteDescriptors.append(CRouteDescriptor(testSegmentCard, visibility, forwardStyle, backwardStyle, zoomability));
    else
        testRouteDescriptors.append(CRouteDescriptor(testRouteCard, visibility, forwardStyle, backwardStyle, zoomability));
    addRouteDescriptorRequest.setResult(addRouteDescriptorResult, CHBString(textOk));
    return 0;
}
