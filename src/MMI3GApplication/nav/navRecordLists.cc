/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CNavTrackpointC1Ev=0x08e310a8 _Z10hbListCopyI14CNavTrackpointEvPT_PKS1_i=0x081df71c _ZN7CHBListI14CNavTrackpointE7reserveEi=0x08e30420 _ZN7CHBListI14CNavTrackpointE6resizeEiRKS0_=0x08e304ec _ZN7CHBListI14CNavTrackpointE6insertEiiPKS0_=0x08e306b8 _ZN11CNavSpeakerC1Ev=0x08e331cc _Z10hbListCopyI11CNavSpeakerEvPT_PKS1_i=0x08e327dc _ZN11CNavSpeakerC1ERKS_=0x08e3331c _ZN7CHBListI11CNavSpeakerE7reserveEi=0x08e329b4 _ZN7CHBListI11CNavSpeakerEC1ERKS1_=0x08e32858 _ZN12CNavSignPostC1Ev=0x08e33d6c _Z10hbListCopyI12CNavSignPostEvPT_PKS1_i=0x081d0fe0 _ZN7CHBListI12CNavSignPostE7reserveEi=0x08e33740 _ZN22CNavSegmentDescriptionC1Ev=0x08e37a10 _Z10hbListCopyI22CNavSegmentDescriptionEvPT_PKS1_i=0x08e372c8 _ZN7CHBListI22CNavSegmentDescriptionE7reserveEi=0x08e3765c _ZN19CNavManeuverElementC1Ev=0x08e385a0 _Z10hbListCopyI19CNavManeuverElementEvPT_PKS1_i=0x08e37f98 _ZN7CHBListI19CNavManeuverElementE7reserveEi=0x08e38000 _ZN7CHBListI19CNavManeuverElementE6resizeEiRKS0_=0x08e380cc _ZN7CHBListI19CNavManeuverElementE6insertEiiPKS0_=0x08e38228 _ZN20CNavRouteDisplayInfoC1Ev=0x08e39298 _Z10hbListCopyI20CNavRouteDisplayInfoEvPT_PKS1_i=0x08e38cd0 _ZN7CHBListI20CNavRouteDisplayInfoE7reserveEi=0x08e38f78 _ZN22CNavLocationDescriptorC1Ev=0x08e394b8 _Z10hbListCopyI22CNavLocationDescriptorEvPT_PKS1_i=0x08e3a740 _ZN22CNavLocationDescriptorC1ERKS_=0x08e3a690 _ZN7CHBListI22CNavLocationDescriptorE7reserveEi=0x08e3a850 _ZN7CHBListI22CNavLocationDescriptorEC1ERKS1_=0x08e3a7bc _ZN12CNavLanguageC1Ev=0x08e3c238 _Z10hbListCopyI12CNavLanguageEvPT_PKS1_i=0x081ccab0 _ZN7CHBListI12CNavLanguageE7reserveEi=0x08e3b9fc _ZN15CNavTripSegmentC1Ev=0x08e31aa0 _Z10hbListCopyI15CNavTripSegmentEvPT_PKS1_i=0x081d38ec _ZN7CHBListI15CNavTripSegmentE7reserveEi=0x08e320b8 */
#include "CHBList.h"

class CNavTrackpoint {
public:
    CNavTrackpoint();
    virtual ~CNavTrackpoint();

private:
    int m_id;
    int m_kind;
    int m_altitude;
    int m_longitude;
    int m_latitude;
    unsigned short m_flags;
    int m_time;
};

template void CHBList<CNavTrackpoint>::reserve(int n);
template void CHBList<CNavTrackpoint>::resize(int n, const CNavTrackpoint &fill);
template void CHBList<CNavTrackpoint>::insert(int index, int n, const CNavTrackpoint *values);

class CNavSpeaker {
public:
    CNavSpeaker();
    CNavSpeaker(const CNavSpeaker &other);
    virtual ~CNavSpeaker();

private:
    int m_4[4];
};

template void CHBList<CNavSpeaker>::reserve(int n);
template CHBList<CNavSpeaker>::CHBList(const CHBList<CNavSpeaker> &other);

class CNavSignPost {
public:
    CNavSignPost();
    virtual ~CNavSignPost();

private:
    int m_4[8];
};

template void CHBList<CNavSignPost>::reserve(int n);

class CNavSegmentDescription {
public:
    CNavSegmentDescription();
    virtual ~CNavSegmentDescription();

private:
    int m_4[25];
};

template void CHBList<CNavSegmentDescription>::reserve(int n);

class CNavManeuverElement {
public:
    CNavManeuverElement();
    virtual ~CNavManeuverElement();

private:
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
};

template void CHBList<CNavManeuverElement>::reserve(int n);
template void CHBList<CNavManeuverElement>::resize(int n, const CNavManeuverElement &fill);
template void CHBList<CNavManeuverElement>::insert(int index, int n, const CNavManeuverElement *values);

class CNavRouteDisplayInfo {
public:
    CNavRouteDisplayInfo();
    virtual ~CNavRouteDisplayInfo();

private:
    int m_4[20];
};

template void CHBList<CNavRouteDisplayInfo>::reserve(int n);

class CNavLocationDescriptor {
public:
    CNavLocationDescriptor();
    CNavLocationDescriptor(const CNavLocationDescriptor &other);
    virtual ~CNavLocationDescriptor();

private:
    int m_4[8];
};

template void CHBList<CNavLocationDescriptor>::reserve(int n);
template CHBList<CNavLocationDescriptor>::CHBList(const CHBList<CNavLocationDescriptor> &other);

class CNavLanguage {
public:
    CNavLanguage();
    virtual ~CNavLanguage();

private:
    int m_4[3];
};

template void CHBList<CNavLanguage>::reserve(int n);

class CNavTripSegment {
public:
    CNavTripSegment();
    virtual ~CNavTripSegment();

private:
    int m_4[272];
};

template void CHBList<CNavTripSegment>::reserve(int n);
