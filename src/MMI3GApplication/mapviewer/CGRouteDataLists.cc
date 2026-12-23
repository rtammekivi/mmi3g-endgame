/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN16CGMapNamedObjectD1Ev=0x0925a654 _ZN16CGRouteReferenceD1Ev=0x09341474 _Z10hbListCopyI15CGRoutePositionEvPT_PKS1_i=0x0933ffe4 _ZN7CHBListI15CGRoutePositionE6removeEii=0x0933fee4 _ZN7CHBListI15CGRoutePositionE6insertEiiPKS0_=0x09340054 _ZN7CHBListI15CGRoutePositionEC1Ei=0x093425dc _ZN16CGRouteViewStateC1Ev=0x0934124c _Z10hbListCopyI16CGRouteViewStateEvPT_PKS1_i=0x0934126c _ZN7CHBListI16CGRouteViewStateEC1ERKS1_=0x093412e8 _ZN7CHBListI16CGRouteViewStateE6insertEiiPKS0_=0x093414b0 _ZN7CHBListI16CGRouteViewStateE6removeEii=0x093415f0 _ZN7CHBListI16CGRouteViewStateEC1Ei=0x09341668 _ZN15CGMapCoordinateC1Ev=0x08d30f68 _ZN15CGMapCoordinateC1ERKS_=0x08d30f7c _Z10hbListCopyI15CGMapCoordinateEvPT_PKS1_i=0x08d32ac4 _ZN7CHBListI15CGMapCoordinateEC1ERKS1_=0x09344174 _ZN14CGMapSegmentIdC1Ev=0x08d31374 _ZN14CGMapSegmentIdC1ERKS_=0x08d313c0 _Z10hbListCopyI14CGMapSegmentIdEvPT_PKS1_i=0x08d382c8 _ZN7CHBListI14CGMapSegmentIdEC1Ei=0x09338b68 _ZN7CHBListI14CGMapSegmentIdEC1ERKS1_=0x0934429c _ZN7CHBListI14CGMapSegmentIdE7squeezeEv=0x09344204 _ZN14CGRouteSectionC1Ev=0x09341df8 _Z10hbListCopyI14CGRouteSectionEvPT_PKS1_i=0x09344368 _ZN7CHBListI14CGRouteSectionE7squeezeEv=0x09344460 _ZN7CHBListI14CGRouteSectionE7reserveEi=0x09344530 _ZN7CHBListI14CGRouteSectionE6resizeEiRKS0_=0x09344600 _ZN7CHBListI14CGRouteSectionE6insertEiiPKS0_=0x093453a0 _ZN15CGRouteManeuverC1Ev=0x09342678 _Z10hbListCopyI15CGRouteManeuverEvPT_PKS1_i=0x093446e0 _ZN7CHBListI15CGRouteManeuverE7reserveEi=0x0934476c _ZN7CHBListI15CGRouteManeuverE6resizeEiRKS0_=0x0934483c _ZN7CHBListI15CGRouteManeuverE6insertEiiPKS0_=0x09345668 _ZN13CGRouteMarkerC1Ev=0x09342344 _Z10hbListCopyI13CGRouteMarkerEvPT_PKS1_i=0x09344a5c _ZN7CHBListI13CGRouteMarkerE7reserveEi=0x09344af8 _ZN7CHBListI13CGRouteMarkerE6resizeEiRKS0_=0x09344bc8 _ZN7CHBListI13CGRouteMarkerE6insertEiiPKS0_=0x09344f94 _ZN19CGRouteSegmentRangeC1Ev=0x08d313d4 _Z10hbListCopyI19CGRouteSegmentRangeEvPT_PKS1_i=0x093465e0 _ZN7CHBListI19CGRouteSegmentRangeE7reserveEi=0x0934665c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

extern const char providerFile[] __asm__("s_09a10f70");
extern const char routeDataFile[] __asm__("d_09a11834");

struct CGRoutePosition {
    CGRoutePosition()
    {
        m_kind = -18;
        m_route[0] = 0;
        m_route[1] = 0;
        m_route[2] = 0;
        m_route[3] = 0;
    }
    ~CGRoutePosition() {}
    CGRoutePosition &operator=(const CGRoutePosition &other)
    {
        m_route[0] = other.m_route[0];
        m_route[1] = other.m_route[1];
        m_route[2] = other.m_route[2];
        m_route[3] = other.m_route[3];
        m_kind = other.m_kind;
        return *this;
    }

    int m_route[4];
    char m_kind;
};

struct CGRouteViewState {
    CGRouteViewState();

    int m_values[7];
};

template <> void hbListCopy(CGRouteViewState *dst, const CGRouteViewState *src, int n);

struct CGMapCoordinate {
    CGMapCoordinate();
    CGMapCoordinate(const CGMapCoordinate &other);

    int m_x;
    int m_y;
};

template <> void hbListCopy(CGMapCoordinate *dst, const CGMapCoordinate *src, int n);

struct CGMapSegmentId {
    CGMapSegmentId();
    CGMapSegmentId(const CGMapSegmentId &other);

    int m_values[3];
};

template <> void hbListCopy(CGMapSegmentId *dst, const CGMapSegmentId *src, int n);

struct CGRouteReference {
    CGRouteReference &operator=(const CGRouteReference &other) __asm__("FUN_09341404");
    ~CGRouteReference();

    int m_route;
};

struct CGRouteSectionArea {
    int m_values[4];
};

struct CGRouteSection {
    CGRouteSection();

    int m_id;
    unsigned long long m_segment;
    int m_length;
    CGRoutePosition m_position;
    int m_state;
    CGRouteSectionArea m_area;
    int m_flags;
    CGRouteReference m_reference;
    int m_index;
};

struct CGRouteSegmentRange {
    CGRouteSegmentRange();
    CGRouteSegmentRange &operator=(const CGRouteSegmentRange &other) __asm__("FUN_08d313ea");

    int m_values[3];
};

struct CGRouteManeuver {
    CGRouteManeuver();

    int m_id;
    CGRouteReference m_reference;
    CGRouteSegmentRange m_range;
};

struct CGRouteMarkerPosition {
    CGRouteMarkerPosition &operator=(const CGRouteMarkerPosition &other) __asm__("FUN_08d309fc");

    int m_values[5];
};

struct CGRouteMarker {
    CGRouteMarker();

    CGRouteReference m_reference;
    CGRouteMarkerPosition m_position;
};

template <> void CHBList<CGRouteMarker>::reserve(int n);



static inline const char *listFile(const CGRoutePosition *)
{
    return providerFile;
}

static inline const char *listFile(const CGRouteSection *)
{
    return routeDataFile;
}

static inline const char *listFile(const CGRouteManeuver *)
{
    return routeDataFile;
}

static inline const char *listFile(const CGRouteMarker *)
{
    return routeDataFile;
}

static inline const char *listFile(const CGRouteSegmentRange *)
{
    return routeDataFile;
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, listFile(dst));
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy(CGRoutePosition *dst, const CGRoutePosition *src, int n);
template void CHBList<CGRoutePosition>::remove(int first, int last);
template void CHBList<CGRoutePosition>::insert(int index, int n, const CGRoutePosition *values);
template CHBList<CGRoutePosition>::CHBList(int capacity);
template CHBList<CGRouteViewState>::CHBList(const CHBList &other);
template void CHBList<CGRouteViewState>::insert(int index, int n, const CGRouteViewState *values);
template void CHBList<CGRouteViewState>::remove(int first, int last);
template CHBList<CGRouteViewState>::CHBList(int capacity);
template CHBList<CGMapCoordinate>::CHBList(const CHBList &other);
template CHBList<CGMapSegmentId>::CHBList(int capacity);
template CHBList<CGMapSegmentId>::CHBList(const CHBList &other);
template void CHBList<CGMapSegmentId>::squeeze();
template void hbListCopy(CGRouteSection *dst, const CGRouteSection *src, int n);
template void CHBList<CGRouteSection>::squeeze();
template void CHBList<CGRouteSection>::reserve(int n);
template void CHBList<CGRouteSection>::resize(int n, const CGRouteSection &fill);
template void CHBList<CGRouteSection>::insert(int index, int n, const CGRouteSection *values);
template void hbListCopy(CGRouteManeuver *dst, const CGRouteManeuver *src, int n);
template void CHBList<CGRouteManeuver>::reserve(int n);
template void CHBList<CGRouteManeuver>::resize(int n, const CGRouteManeuver &fill);
template void CHBList<CGRouteManeuver>::insert(int index, int n, const CGRouteManeuver *values);
template void hbListCopy(CGRouteMarker *dst, const CGRouteMarker *src, int n);
template void CHBList<CGRouteMarker>::resize(int n, const CGRouteMarker &fill);
template void CHBList<CGRouteMarker>::insert(int index, int n, const CGRouteMarker *values);
template void hbListCopy(CGRouteSegmentRange *dst, const CGRouteSegmentRange *src, int n);
template void CHBList<CGRouteSegmentRange>::reserve(int n);
