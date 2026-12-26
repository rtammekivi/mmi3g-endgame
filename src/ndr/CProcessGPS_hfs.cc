/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
/* asmtree-syms: _ZTV15CProcessGPS_hfs=0x0808e890 _ZN15CProcessGPS_hfsC1EiPKcS1_=0x08058650 _ZN15CProcessGPS_hfsD1Ev=0x08058804 _ZN15CProcessGPS_hfsD0Ev=0x08058824 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c */
#define CVALUE_IMPL
#include <string.h>
#include "CProcessGPS_hfs.h"
#include "CGpsLog.h"
#include "CTrace.h"

extern CClassInfo processGpsHfsClass __asm__("d_0809b4e4");
extern int dataCount __asm__("d_08099798");
extern int lastSecond __asm__("d_0809979c");


typedef char check_data[sizeof(CGpsData) == 0x1b0 ? 1 : -1];
typedef char check_size[sizeof(CProcessGPS_hfs) == 0x8238 ? 1 : -1];

const char *CProcessGPS_hfs::className()
{
    const char *n = processGpsHfsClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CProcessGPS_hfs::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &processGpsHfsClass, 1))
        return this;
    return CContainer::cast(info);
}

CProcessGPS_hfs::CProcessGPS_hfs(int id, const char *name, const char *b)
    : CContainer(id, name, b), m3f0c(0), mTime(0)
{
    memset(&mData, 0, sizeof mData);
    memset(m8c, 0, sizeof m8c);
    memset(&mRec80, 0, sizeof mRec80);
    memset(&mRec81, 0, sizeof mRec81);
    memset(&mRec82, 0, sizeof mRec82);
    memset(&mRec83, 0, sizeof mRec83);
    memset(&mRec84, 0, sizeof mRec84);
    memset(&mRecTime, 0, sizeof mRecTime);
    memset(&mRecDate, 0, sizeof mRecDate);
    memset(&mRec87, 0, sizeof mRec87);
    memset(&mRec88, 0, sizeof mRec88);
    memset(&mRec89, 0, sizeof mRec89);
    memset(&mRec8a, 0, sizeof mRec8a);
    memset(&mRec8b, 0, sizeof mRec8b);
    memset(&mRec8c, 0, sizeof mRec8c);
    memset(&mRec8d, 0, sizeof mRec8d);
    memset(&mRec8e, 0, sizeof mRec8e);
    memset(&mRec8f, 0, sizeof mRec8f);
    memset(&mRec90, 0, sizeof mRec90);
    memset(&mRec91, 0, sizeof mRec91);
    memset(&mRec92, 0, sizeof mRec92);
    memset(&mRec93, 0, sizeof mRec93);
    memset(&mRecAll, 0, sizeof mRecAll);
    memset(&mRecSats, 0, sizeof mRecSats);
    memset(&mRaw, 0, sizeof mRaw);
    memset(&mVersion, 0, sizeof mVersion);
}

CProcessGPS_hfs::~CProcessGPS_hfs()
{
}

void CProcessGPS_hfs::setRaw(CValue &v)
{
    unsigned n = v.size();
    if (n > sizeof mRaw.data)
        return;
    memcpy(mRaw.data, v.payload(), n);
    mRaw.time = mTime;
    mRaw.valid = 0;
    CGpsLog::instance()->write(5, 0x96, mTime, &mRaw, n);
    mRaw.size = n;
    changed();
    notifyListeners(this, 0x2101d);
}

#define REC(fn, rec, id, nid, field) \
void CProcessGPS_hfs::fn(const CGpsData &d) \
{ \
    rec.time = mTime; \
    rec.valid = 0; \
    rec.value = d.field; \
    CGpsLog::instance()->write(5, id, mTime, &rec, sizeof rec); \
    changed(); \
    notifyListeners(this, nid); \
}

REC(set80, mRec80, 0x80, 0x2100a, f30)
REC(set81, mRec81, 0x81, 0x2100b, f34)
REC(set82, mRec82, 0x82, 0x2100c, f38)
REC(set83, mRec83, 0x83, 0x2100d, f48)
REC(set84, mRec84, 0x84, 0x2100e, f40)

void CProcessGPS_hfs::setTime(const CGpsData &d)
{
    mRecTime.time = mTime;
    mRecTime.valid = 0;
    mRecTime.sec = d.f26;
    mRecTime.min = d.f24;
    mRecTime.hour = d.f22;
    CGpsLog::instance()->write(5, 0x85, mTime, &mRecTime, sizeof mRecTime);
    changed();
    notifyListeners(this, 0x2100f);
}

void CProcessGPS_hfs::setDate(const CGpsData &d)
{
    mRecDate.time = mTime;
    mRecDate.valid = 0;
    mRecDate.day = d.f20;
    mRecDate.month = d.f1e;
    mRecDate.year = d.f1c;
    CGpsLog::instance()->write(5, 0x86, mTime, &mRecDate, sizeof mRecDate);
    changed();
    notifyListeners(this, 0x21010);
}

REC(set87, mRec87, 0x87, 0x21011, f08)
REC(set88, mRec88, 0x88, 0x21012, f4c)
REC(set89, mRec89, 0x89, 0x21013, f50)
REC(set8a, mRec8a, 0x8a, 0x21014, f4e)
REC(set8b, mRec8b, 0x8b, 0x21015, f10)
REC(set8c, mRec8c, 0x8c, 0x21016, f54)
REC(set8d, mRec8d, 0x8d, 0x21017, f2c)
REC(set8e, mRec8e, 0x8e, 0x21018, f2a & 0xff)

void CProcessGPS_hfs::set8f(const CGpsData &d)
{
    mRec8f.time = mTime;
    if (d.f18c != 0) {
        mRec8f.valid = 0;
        mRec8f.value = d.f190;
    } else {
        mRec8f.valid = 1;
    }
    CGpsLog::instance()->write(5, 0x8f, mTime, &mRec8f, sizeof mRec8f);
    changed();
    notifyListeners(this, 0x21019);
}

void CProcessGPS_hfs::set90(const CGpsData &d)
{
    mRec90.time = mTime;
    if (d.f18c != 0) {
        mRec90.valid = 0;
        mRec90.value = d.f194;
    } else {
        mRec90.valid = 1;
    }
    CGpsLog::instance()->write(5, 0x90, mTime, &mRec90, sizeof mRec90);
    changed();
    notifyListeners(this, 0x2101a);
}

void CProcessGPS_hfs::set91(const CGpsData &d)
{
    mRec91.time = mTime;
    mRec91.valid = 1;
    if (d.f198 != 0) {
        mRec91.valid = 0;
        mRec91.value = d.f19a;
    }
    CGpsLog::instance()->write(5, 0x91, mTime, &mRec91, sizeof mRec91);
    changed();
    notifyListeners(this, 0x21021);
}

void CProcessGPS_hfs::set92(const CGpsData &d)
{
    mRec92.time = mTime;
    mRec92.valid = 1;
    if (d.f198 != 0) {
        mRec92.valid = 0;
        mRec92.value = d.f19c;
    }
    CGpsLog::instance()->write(5, 0x92, mTime, &mRec92, sizeof mRec92);
    changed();
    notifyListeners(this, 0x21022);
}

void CProcessGPS_hfs::set93(const CGpsData &d)
{
    mRec93.time = mTime;
    mRec93.valid = 1;
    if (d.f198 != 0) {
        mRec93.valid = 0;
        mRec93.value = d.f19e;
    }
    CGpsLog::instance()->write(5, 0x93, mTime, &mRec93, sizeof mRec93);
    changed();
    notifyListeners(this, 0x21023);
}

void CProcessGPS_hfs::setAll(const CGpsData &d)
{
    mRecAll.time = mTime;
    mRecAll.valid = 0;
    mRecAll.f10 = d.f10;
    mRecAll.f54 = d.f54;
    mRecAll.f30 = d.f30;
    mRecAll.f34 = d.f34;
    mRecAll.f38 = d.f38;
    mRecAll.f40 = d.f40;
    mRecAll.f48 = d.f48;
    mRecAll.year = d.f1c;
    mRecAll.month = d.f1e;
    mRecAll.day = d.f20;
    mRecAll.hour = d.f22;
    mRecAll.min = d.f24;
    mRecAll.sec = d.f26;
    mRecAll.f08 = d.f08;
    mRecAll.f4c = d.f4c;
    mRecAll.f50 = d.f50;
    mRecAll.f4e = d.f4e;
    mRecAll.f2c = d.f2c;
    mRecAll.f2a = d.f2a;
    mRecAll.f190 = d.f190;
    mRecAll.f194 = d.f194;
    mRecAll.f19a = d.f19a;
    mRecAll.f19c = d.f19c;
    mRecAll.f19e = d.f19e;
    CGpsLog::instance()->write(5, 0x94, mTime, &mRecAll, sizeof mRecAll);
    changed();
    notifyListeners(this, 0x2101b);
}

void CProcessGPS_hfs::setSats(const CGpsData &d)
{
    mRecSats.time = mTime;
    mRecSats.valid = 0;
    for (int i = 0; i < 16; i++) {
        mRecSats.sat[i].id = d.f7a[i];
        mRecSats.sat[i].f5a = d.f5a[i];
        mRecSats.sat[i].fca = d.fca[i];
        mRecSats.sat[i].f8a = d.f8a[i];
        mRecSats.sat[i].faa = d.faa[i];
        mRecSats.sat[i].f134 = d.f134[i];
    }
    CGpsLog::instance()->write(5, 0x95, mTime, &mRecSats, sizeof mRecSats);
    changed();
    notifyListeners(this, 0x2101c);
}

void CProcessGPS_hfs::setVersion()
{
    char version[] = "2.1.2";
    char date[] = "2007/08/17";
    strcpy(mVersion.version, version);
    strcpy(mVersion.date, date);
    CGpsLog::instance()->write(5, 0xfb, mTime, &mVersion, sizeof mVersion);
    changed();
    notifyListeners(this, 0x2101f);
    changed();
    notifyListeners(this, 0x21020);
}

void CProcessGPS_hfs::setData(CValue &v)
{
    int n = v.size();
    if (n != sizeof mData) {
        debugErr("CProcessGPS_hfs: wrong structure size\n");
        return;
    }
    v.get(n, &mData);
    if (mData.f26 != lastSecond) {
        set80(mData);
        set81(mData);
        set82(mData);
        set83(mData);
        set84(mData);
        setTime(mData);
        setDate(mData);
        set87(mData);
        set88(mData);
        set89(mData);
        set8a(mData);
        set8b(mData);
        set8c(mData);
        set8d(mData);
        set8e(mData);
        set8f(mData);
        set90(mData);
        set91(mData);
        set92(mData);
        set93(mData);
        setAll(mData);
        setSats(mData);
        if (++dataCount > 10) {
            dataCount = 0;
            setVersion();
        }
    }
    lastSecond = mData.f26;
}

void CProcessGPS_hfs::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    mTime = getTimeMs();
    switch (arg) {
    case 0x7c000001:
        setRaw(src->value(-1));
        break;
    case 0x7c000105:
        setData(src->value(-1));
        break;
    }
}

CValue &CProcessGPS_hfs::getChangedValue(int id)
{
    return value(id);
}

void staticInit(int init, int prio) __asm__("FUN_08059f7c");
void globalInit() __asm__("FUN_08059fe4");
void globalExit() __asm__("FUN_0805a000");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&processGpsHfsClass, "CProcessGPS_hfs");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&processGpsHfsClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}

CValue &CProcessGPS_hfs::value(int id)
{
    if (id == this->id() || id == -1)
        return CContainer::value(id);
    CValue &v = CContainer::value(-1);
    int t = getTimeMs();
    switch (id) {
    case 0x2101d:
        v.setBytes(&mRaw, mRaw.size + 6);
        CGpsLog::instance()->write(7, 0x96, t, 0, 0);
        break;
    case 0x2100a:
        v.setBytes(&mRec80, sizeof mRec80);
        CGpsLog::instance()->write(7, 0x80, t, 0, 0);
        break;
    case 0x2100b:
        v.setBytes(&mRec81, sizeof mRec81);
        CGpsLog::instance()->write(7, 0x81, t, 0, 0);
        break;
    case 0x2100c:
        v.setBytes(&mRec82, sizeof mRec82);
        CGpsLog::instance()->write(7, 0x82, t, 0, 0);
        break;
    case 0x2100d:
        v.setBytes(&mRec83, sizeof mRec83);
        CGpsLog::instance()->write(7, 0x83, t, 0, 0);
        break;
    case 0x2100e:
        v.setBytes(&mRec84, sizeof mRec84);
        CGpsLog::instance()->write(7, 0x84, t, 0, 0);
        break;
    case 0x2100f:
        v.setBytes(&mRecTime, sizeof mRecTime);
        CGpsLog::instance()->write(7, 0x85, t, 0, 0);
        break;
    case 0x21010:
        v.setBytes(&mRecDate, sizeof mRecDate);
        CGpsLog::instance()->write(7, 0x86, t, 0, 0);
        break;
    case 0x21011:
        v.setBytes(&mRec87, sizeof mRec87);
        CGpsLog::instance()->write(7, 0x87, t, 0, 0);
        break;
    case 0x21012:
        v.setBytes(&mRec88, sizeof mRec88);
        CGpsLog::instance()->write(7, 0x88, t, 0, 0);
        break;
    case 0x21013:
        v.setBytes(&mRec89, sizeof mRec89);
        CGpsLog::instance()->write(7, 0x89, t, 0, 0);
        break;
    case 0x21014:
        v.setBytes(&mRec8a, sizeof mRec8a);
        CGpsLog::instance()->write(7, 0x8a, t, 0, 0);
        break;
    case 0x21015:
        v.setBytes(&mRec8b, sizeof mRec8b);
        CGpsLog::instance()->write(7, 0x8b, t, 0, 0);
        break;
    case 0x21016:
        v.setBytes(&mRec8c, sizeof mRec8c);
        CGpsLog::instance()->write(7, 0x8c, t, 0, 0);
        break;
    case 0x21017:
        v.setBytes(&mRec8d, sizeof mRec8d);
        CGpsLog::instance()->write(7, 0x8d, t, 0, 0);
        break;
    case 0x21018:
        v.setBytes(&mRec8e, sizeof mRec8e);
        CGpsLog::instance()->write(7, 0x8e, t, 0, 0);
        break;
    case 0x21019:
        v.setBytes(&mRec8f, sizeof mRec8f);
        CGpsLog::instance()->write(7, 0x8f, t, 0, 0);
        break;
    case 0x2101a:
        v.setBytes(&mRec90, sizeof mRec90);
        CGpsLog::instance()->write(7, 0x90, t, 0, 0);
        break;
    case 0x2101b:
        v.setBytes(&mRecAll, sizeof mRecAll);
        CGpsLog::instance()->write(7, 0x94, t, 0, 0);
        break;
    case 0x2101c:
        v.setBytes(&mRecSats, sizeof mRecSats);
        CGpsLog::instance()->write(7, 0x95, t, 0, 0);
        break;
    case 0x21021:
        v.setBytes(&mRec91, sizeof mRec91);
        CGpsLog::instance()->write(7, 0x91, t, 0, 0);
        break;
    case 0x21022:
        v.setBytes(&mRec92, sizeof mRec92);
        CGpsLog::instance()->write(7, 0x92, t, 0, 0);
        break;
    case 0x21023:
        v.setBytes(&mRec93, sizeof mRec93);
        CGpsLog::instance()->write(7, 0x93, t, 0, 0);
        break;
    case 0x2101f: {
        unsigned n = strlen(mVersion.version) + 1;
        if (n <= 20)
            v.setBytes(mVersion.version, n);
        CGpsLog::instance()->write(7, 0xfb, t, 0, 0);
        break;
    }
    case 0x21020: {
        unsigned n = strlen(mVersion.date) + 1;
        if (n <= 20)
            v.setBytes(mVersion.date, n);
        CGpsLog::instance()->write(7, 0xfc, t, 0, 0);
        break;
    }
    default:
        v.setType(0);
        return v;
    }
    return v;
}
