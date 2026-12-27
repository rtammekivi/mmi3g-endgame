/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fweb */
/* asmtree-syms: _ZTV11CProcessGPS=0x0808e980 _ZN11CProcessGPSC1EiPKcS1_=0x0805a06c _ZN11CProcessGPSD1Ev=0x0805a0dc _ZN11CProcessGPSD0Ev=0x0805a120 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN6CValueC1Ev=0x08048910 _ZN6CValueD1Ev=0x08046a20 _ZGVZN11CProcessGPS11reconstructERK6CValueE7lastSec=0x0809b4ec _ZZN11CProcessGPS11reconstructERK6CValueE7lastSec=0x0809b4f4 */
#include <stdlib.h>
#include <string.h>
#include "CContainer.h"
#include "CProcessGPS_hfs.h"
#include "CTrace.h"

struct NormGpsData {
    char m00[8];
    int fix;
    char m0c[4];
    int quality;
    char m14[8];
    short year;
    short month;
    short day;
    short hour;
    short min;
    short sec;
    short msec;
    short f2a;
    short f2c;
    short f2e;
    int lat;
    int lon;
    int alt;
    int f3c;
    int f40;
    char m44[4];
    short f48;
    char m4a[2];
    short f4c;
    short f4e;
    short f50;
    char m52[2];
    int f54;
    char m58[2];
    short f5a[16];
    unsigned char f7a[16];
    short f8a[16];
    short faa[16];
    short fca[16];
    char mea[2];
    int fec[16];
    char m12c[0x76];
    short qos[4];
    unsigned short qos6;
    short qos7;
    char m1ae[2];
};

struct GpsTime {
    char fix;
    char hour;
    char min;
    char sec;
    short msec;
    char day;
    char month;
    short year;
};

struct GpsSats {
    short f5a[16];
    unsigned char f7a[16];
    short f8a[16];
    short faa[16];
    short fca[16];
    int fec[16];
};

struct GpsQos {
    short f2a;
    short f2c;
    short q0;
    short q1;
    short q2;
    short q3;
    unsigned short q4;
    short q5;
};

class CNdrMode {
public:
    static CNdrMode *instance() __asm__("FUN_0804aff4");
    int mode() { return sMode; }
    static int sMode;
};

class CProcessGPS : public CContainer {
public:
    CProcessGPS(int id, const char *name, const char *b);
    virtual ~CProcessGPS();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0805a044");
    virtual const char *className() __asm__("FUN_0805a01c");
    virtual int reconstruct(const CValue &v) __asm__("FUN_0805a16c");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0805abb4");

    void clearMembers() __asm__("FUN_08045fce");

    char mBuf[0x800];
    int m88c;
    CValue m890;
    CValue m8a0;
    NormGpsData mData;
};

extern CClassInfo processGpsClass __asm__("d_0809b4e8");
extern int gpsFixCount __asm__("d_080997a0");
int CNdrMode::sMode __asm__("d_08099554");
CContainer *rootObject() __asm__("FUN_08048abc");
void checkTimeDbg(int start, int max, const char *name) __asm__("FUN_08043840");

const char *CProcessGPS::className()
{
    const char *n = processGpsClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CProcessGPS::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &processGpsClass, 1))
        return this;
    return CContainer::cast(info);
}

CProcessGPS::CProcessGPS(int id, const char *name, const char *b)
    : CContainer(id, name, b), m88c(0)
{
    memset(mBuf, 0, sizeof mBuf);
    memset(&mData, 0, sizeof mData);
}

CProcessGPS::~CProcessGPS()
{
}

int CProcessGPS::reconstruct(const CValue &cv)
{
    CValue &v = const_cast<CValue &>(cv);
    unsigned start = getTimeMs();
    int n = v.size();
    if (n != sizeof mData) {
        debugErr("CProcessGPS: wrong structure size\n");
        return 0;
    }
    v.get(n, &mData);
    if (&mData == 0) {
        debugErr("CProcessGPS with invalid NormGpsData \n");
        return 0;
    }
    GpsTime t;
    {
        t.fix = mData.fix;
        t.hour = mData.hour;
        t.min = mData.min;
        t.sec = mData.sec;
        t.msec = mData.msec;
        t.day = mData.day;
        t.month = mData.month;
        t.year = mData.year;
        m890.setBytes(&t, sizeof t);
        member(0x20674)->update(m890, -1);
    }
    int *cnt = &gpsFixCount;
    unsigned char fix = mData.fix;
    int k;
    if (*cnt > 2)
        goto full;
    if (fix == 0)
        goto done;
    k = *cnt + 1;
    fix = 0;
    goto store;
full:
    if (fix == 0)
        goto reset;
    goto done;
reset:
    k = 0;
store:
    *cnt = k;
done:
    if (member(0x200ae)->value(-1).ucharValue() != fix) {
        CTrace::instance();
        CTrace::point(0x578, 16);
        CTrace::log(5, "new GPS fix = %d\n", fix);
    }
    m890.assign(fix);
    member(0x200ae)->update(m890, -1);
    m890.assign((unsigned char)mData.quality);
    member(0x200af)->update(m890, -1);
    m890.assignUInt((mData.hour << 24) + ((unsigned char)mData.min << 16) + ((mData.sec << 8) & 0xff00) + (unsigned char)(mData.msec / 10));
    member(0x200b0)->update(m890, -1);
    m890.assign((unsigned char)0);
    member(0x200b1)->update(m890, -1);
    m890.assignUInt((mData.year << 16) + ((mData.month << 8) & 0xff00) + (unsigned char)mData.day);
    member(0x200b2)->update(m890, -1);
    int latDeg = 0;
    unsigned latMin = 0;
    unsigned latSec = 0;
    int lonDeg = 0;
    unsigned lonMin = 0;
    unsigned lonSec = 0;
    int alt = 0;
    CNdrMode::instance();
    if (CNdrMode::sMode != 1) {
        m890.assignInt(mData.lat);
        member(0x200b3)->update(m890, -1);
        latDeg = mData.lat / 1000000;
        m890.assignChar(latDeg);
        member(0x200b4)->update(m890, -1);
        unsigned r = abs(mData.lat - mData.lat / 1000000 * 1000000) * 60;
        latMin = r / 1000000;
        m890.assign((unsigned char)latMin);
        member(0x200b5)->update(m890, -1);
        latSec = (r - latMin * 1000000) * 60 / 1000000;
        m890.assign((unsigned char)latSec);
        member(0x200b6)->update(m890, -1);
        m890.assignInt(mData.lon);
        member(0x200b7)->update(m890, -1);
        lonDeg = mData.lon / 1000000;
        m890.assign((short)lonDeg);
        member(0x200b8)->update(m890, -1);
        r = abs(mData.lon - mData.lon / 1000000 * 1000000) * 60;
        lonMin = r / 1000000;
        m890.assign((unsigned char)lonMin);
        member(0x200b9)->update(m890, -1);
        lonSec = (r - lonMin * 1000000) * 60 / 1000000;
        m890.assign((unsigned char)lonSec);
        member(0x200ba)->update(m890, -1);
        alt = mData.alt;
        m890.assignInt(alt);
        member(0x200bf)->update(m890, -1);
        m890.assignInt(mData.f3c);
        member(0x200c3)->update(m890, -1);
    }
    m890.assign((unsigned char)mData.f2c);
    member(0x200bb)->update(m890, -1);
    m890.assign((unsigned char)mData.f2a);
    member(0x200bc)->update(m890, -1);
    m890.assignInt(mData.f40);
    member(0x200bd)->update(m890, -1);
    m890.assign((unsigned short)mData.f48);
    member(0x200be)->update(m890, -1);
    m890.assign(mData.f50);
    member(0x200c0)->update(m890, -1);
    m890.assign(mData.f4c);
    member(0x200c1)->update(m890, -1);
    m890.assign(mData.f4e);
    member(0x200c2)->update(m890, -1);
    m890.assign((unsigned char)mData.f54);
    member(0x200e7)->update(m890, -1);
    m890.assign((unsigned short)0);
    member(0x200c4)->update(m890, -1);
    m890.assign(mData.f2e);
    member(0x200c5)->update(m890, -1);
    {
        GpsSats s;
        memcpy(s.f5a, mData.f5a, sizeof s.f5a);
        memcpy(s.f7a, mData.f7a, sizeof s.f7a);
        memcpy(s.f8a, mData.f8a, sizeof s.f8a);
        memcpy(s.faa, mData.faa, sizeof s.faa);
        memcpy(s.fca, mData.fca, sizeof s.fca);
        memcpy(s.fec, mData.fec, sizeof s.fec);
        m890.setBytes(&s, sizeof s);
        member(0x2032e)->update(m890, -1);
    }
    CNdrMode::instance();
    if (CNdrMode::sMode != 1) {
        GpsQos q;
        q.q5 = mData.qos7;
        q.q4 = mData.qos6;
        q.q2 = mData.qos[2];
        q.q1 = mData.qos[1];
        q.q0 = mData.qos[0];
        q.f2c = mData.f2c;
        q.f2a = mData.f2a;
        q.q3 = mData.qos[3];
        m890.setBytes(&q, sizeof q);
        rootObject()->member(0x20670)->update(m890, -1);
        debugInfo("GPS, quality of Service: %d/%d/%d/%d/%d/%d/%d/%d\n", q.f2a, q.f2c, q.q0, q.q1, q.q2, q.q3, q.q4, q.q5);
    }
    static int lastSec = mData.sec;
    if (mData.sec != lastSec) {
        debugInfo("[%010lu]!%s %01u/%01u/%02d:%02d:%02d/%02d.%02d.%04d/%02d.%02u.%02u/%03d.%02u.%02u/%02d/%02d/%04d/%05d/%06d\n",
                  getTimeMs(), "GPS", mData.fix, mData.quality, mData.hour, mData.min, mData.sec, mData.day, mData.month, mData.year, latDeg,
                  latMin, latSec, lonDeg, lonMin, lonSec, mData.f2c, mData.f2a, mData.f48, mData.f40, alt);
        lastSec = mData.sec;
    }
    checkTimeDbg(start, 1, "Ndr::CProcessGPS");
    return 1;
}

void CProcessGPS::notify(CIOSObject *src, int arg)
{
    update(src->value(-1), -1);
    notifyListeners();
    clearMembers();
}

void staticInit(int init, int prio) __asm__("FUN_0805abf4");
void globalInit() __asm__("FUN_0805ac5c");
void globalExit() __asm__("FUN_0805ac78");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&processGpsClass, "CProcessGPS");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&processGpsClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
