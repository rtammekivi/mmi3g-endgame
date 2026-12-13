/* asmtree-syms: _ZTV15CProcessCh5_hfs=0x0808eb48 _ZN15CProcessCh5_hfsC1EiPKcS1_=0x0805ace4 _ZN15CProcessCh5_hfsD1Ev=0x0805aeac _ZN15CProcessCh5_hfsD0Ev=0x0805aee0 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN6CValueC1Ev=0x08048910 _ZN6CValueD1Ev=0x08046a20 */
#include <string.h>
#include "CContainer.h"
#include "CGpsLog.h"
#include "CTrace.h"

struct Ch5Rec {
    int time;
    char valid;
    char b5;
    char b6;
    char b7;
};

struct Ch5Wheel {
    char valid;
    char b5;
    short value;
};

struct Ch5Tick {
    int time;
    Ch5Wheel w;
};

struct Ch5Riz {
    int time;
    Ch5Wheel w[4];
};

struct Ch5ExtGyro {
    int time;
    char valid;
    char b5;
    short r6;
    int angle;
    short r0c;
    short value;
};

struct Ch5ExtGyroMsg {
    unsigned time;
    unsigned short ticks;
    unsigned short value;
};

struct Ch5Gyro {
    int time;
    char valid;
    char b5;
    short ticks;
    int value;
};

class CProcessCh5_hfs : public CContainer {
public:
    CProcessCh5_hfs(int id, const char *name, const char *b);
    virtual ~CProcessCh5_hfs();
    virtual CValue &value(int id) __asm__("FUN_0805c208");
    virtual CValue &getChangedValue(int id) __asm__("FUN_0805c1f4");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0805acbc");
    virtual const char *className() __asm__("FUN_0805ac94");
    virtual int reconstruct(const CValue &v) __asm__("FUN_0805c05c");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0805c144");

    int interpretBuffer(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805bf58");
    int processTemperature(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805af20");
    int processId14(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805b064");
    int processRev(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805b108");
    int processRiz(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805b210");
    int processGyro(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805b52c");
    int processRevGear(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805b6f8");
    int processExternalGyro(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805b7c4");
    int process3DAcceleration(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805b990");
    void clearMembers() __asm__("FUN_08045fce");

    char m8c[0xc];
    int mGyroInit;
    unsigned mGyroTime;
    unsigned mGyroRest;
    unsigned mGyroTicks;
    int mExtInit;
    short mExtValue;
    unsigned mExtTime;
    int mExtAngle;
    char mb8;
    int mbc;
    int mc0;
    float mc4;
    int mc8;
    int mcc;
    int md0;
    int mGyroCount;
    int md8;
    int mTime;
    char me0;
    CValue me4;
    Ch5Gyro mf4;
    Ch5ExtGyro m100;
    char m110[20];
    char m124[20];
    char m138[20];
    char m14c[24];
    Ch5Tick m164;
    Ch5Tick m16c;
    Ch5Tick m174;
    Ch5Tick m17c;
    Ch5Riz mRiz;
    Ch5Rec mRev;
    Ch5Rec mTemp;
};

typedef char check_size[sizeof(CProcessCh5_hfs) == 0x1a8 ? 1 : -1];

extern CClassInfo processCh5HfsClass __asm__("d_0809b4f8");
extern int temperatureErrors __asm__("d_0809b4fc");

const char *CProcessCh5_hfs::className()
{
    const char *n = processCh5HfsClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CProcessCh5_hfs::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &processCh5HfsClass, 1))
        return this;
    return CContainer::cast(info);
}

CProcessCh5_hfs::~CProcessCh5_hfs()
{
}

int CProcessCh5_hfs::interpretBuffer(unsigned char id, const unsigned char *msg, unsigned short len,
                                     unsigned char flags)
{
    if (msg == 0) {
        debugErr("CProcessCh5_hfs::interpretBuffer null pointer tag/subtag/length %u/%u/%u \n", id, flags, len);
        return 0;
    }
    switch (id) {
    case 1:
        processGyro(id, msg, len, flags);
        break;
    case 2:
        processRiz(id, msg, len, flags);
        break;
    case 3:
        processRev(id, msg, len, flags);
        break;
    case 5:
        processExternalGyro(id, msg, len, flags);
        break;
    case 12:
        processRevGear(id, msg, len, flags);
        break;
    case 14:
        processId14(id, msg, len, flags);
        break;
    case 15:
        processTemperature(id, msg, len, flags);
        break;
    case 16:
        process3DAcceleration(id, msg, len, flags);
        break;
    default:
        debugInfo("no valid ID for ch5_hfs! %i\n", id);
        return 0;
    }
    return 0;
}

void CProcessCh5_hfs::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    switch (arg) {
    case 0x7c000002:
        mTime = getTimeMs();
        update(src->value(-1), -1);
        clearMembers();
        break;
    case 0x2021b:
        me0 = src->value(-1).ucharValue();
        break;
    }
}

CValue &CProcessCh5_hfs::getChangedValue(int id)
{
    return value(id);
}

int CProcessCh5_hfs::processTemperature(unsigned char id, const unsigned char *msg, unsigned short len,
                                        unsigned char flags)
{
    unsigned short ts = 0;
    if (len != 16) {
        if (++temperatureErrors % 10 == 0)
            debugErr("CProcessCh5::processTEMPERATURE length error %u/%i/%ld\n", len, 16, temperatureErrors);
        return -1;
    }
    memcpy(&ts, msg + 16, 2);
    mTemp.time = mTime;
    mTemp.b5 = 0;
    if (flags >> 1 & 1) {
        unsigned char valid = 0;
        mTemp.valid = valid;
        mTemp.b6 = (*(const short *)(msg + 2) + 5) / 10;
    } else {
        mTemp.valid = 3;
        mTemp.b6 = 0;
    }
    CGpsLog::instance()->write(3, 10, mTime, &mTemp, sizeof mTemp);
    changed();
    notifyListeners(this, 0x21008);
    return 0;
}

int CProcessCh5_hfs::processId14(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    unsigned short ts = 0;
    unsigned char valid = 0;
    memcpy(&ts, msg + 10, 2);
    mRev.time = mTime;
    mRev.valid = valid;
    mRev.b5 = 0;
    mRev.b6 = msg[9];
    CGpsLog::instance()->write(3, 7, mTime, &mRev, sizeof mRev);
    changed();
    notifyListeners(this, 0x21006);
    return 0;
}

int CProcessCh5_hfs::processRev(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    unsigned short ts = 0;
    unsigned char n = (flags & 1) + (flags >> 1 & 1) + (flags >> 2 & 1) + (flags >> 3 & 1);
    if (len < 1 || len > 4) {
        debugErr("CProcessCh5_hfs::processREV length error %i (setpoint: %i)\n", len, n);
        return -1;
    }
    memcpy(&ts, msg + n, 2);
    unsigned char valid = 0;
    mRev.time = mTime;
    mRev.b5 = 0;
    mRev.valid = valid;
    mRev.b6 = valid;
    if (msg[0] == 2)
        mRev.b6 = 1;
    CGpsLog::instance()->write(3, 5, mTime, &mRev, sizeof mRev);
    changed();
    notifyListeners(this, 0x21006);
    return 0;
}

int CProcessCh5_hfs::processRevGear(unsigned char id, const unsigned char *msg, unsigned short len,
                                    unsigned char flags)
{
    unsigned short ts = 0;
    unsigned char valid = 0;
    memcpy(&ts, msg + 1, 2);
    mRev.time = mTime;
    mRev.b5 = 0;
    mRev.valid = valid;
    mRev.b6 = msg[0];
    CGpsLog::instance()->write(3, 6, mTime, &mRev, sizeof mRev);
    debugStd("[%010lu]!%s %04X\n", mTime, "RevGearHfs", ts, (unsigned char)mRev.b6);
    changed();
    notifyListeners(this, 0x21006);
    return 0;
}

int CProcessCh5_hfs::processRiz(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    unsigned short ts = 0;
    unsigned char n = (flags & 1) + (flags >> 1 & 1) + (flags >> 2 & 1) + (flags >> 3 & 1);
    if (len < 1 || len > 8) {
        debugErr("CProcessCh5_hfs::processRIZ length error %i (setpoint: %i)\n", len, n * 2);
        return -1;
    }
    const short *w = (const short *)msg;
    memcpy(&ts, msg + 8, 2);
    mRiz.time = mTime;
    mRiz.w[1].b5 = 0;
    if (n >= 1) {
        unsigned char valid = 0;
        mRiz.w[1].valid = valid;
        mRiz.w[1].value = w[0];
    } else {
        mRiz.w[1].valid = 3;
        mRiz.w[1].value = 0;
    }
    m16c.time = mRiz.time;
    m16c.w.valid = mRiz.w[1].valid;
    m16c.w.b5 = mRiz.w[1].b5;
    m16c.w.value = mRiz.w[1].value;
    mRiz.w[0].b5 = 0;
    if (n >= 2) {
        mRiz.w[0].valid = 0;
        mRiz.w[0].value = w[1];
    } else {
        mRiz.w[0].valid = 3;
        mRiz.w[0].value = 0;
    }
    m164.time = mRiz.time;
    m164.w.valid = mRiz.w[0].valid;
    m164.w.b5 = mRiz.w[0].b5;
    m164.w.value = mRiz.w[0].value;
    mRiz.w[3].b5 = 0;
    if (n >= 3) {
        mRiz.w[3].valid = 0;
        mRiz.w[3].value = w[2];
    } else {
        mRiz.w[3].valid = 3;
        mRiz.w[3].value = 0;
    }
    m17c.time = mRiz.time;
    m17c.w.valid = mRiz.w[3].valid;
    m17c.w.b5 = mRiz.w[3].b5;
    m17c.w.value = mRiz.w[3].value;
    mRiz.w[2].b5 = 0;
    if (n >= 4) {
        mRiz.w[2].valid = 0;
        mRiz.w[2].value = w[3];
    } else {
        mRiz.w[2].valid = 3;
        mRiz.w[2].value = 0;
    }
    m174.time = mRiz.time;
    m174.w.valid = mRiz.w[2].valid;
    m174.w.b5 = mRiz.w[2].b5;
    m174.w.value = mRiz.w[2].value;
    CGpsLog::instance()->write(3, 4, mTime, &mRiz, sizeof mRiz);
    changed();
    notifyListeners(this, 0x21001);
    changed();
    notifyListeners(this, 0x21002);
    changed();
    notifyListeners(this, 0x21003);
    changed();
    notifyListeners(this, 0x21004);
    changed();
    notifyListeners(this, 0x21005);
    return 0;
}

int CProcessCh5_hfs::processExternalGyro(unsigned char id, const unsigned char *msg, unsigned short len,
                                         unsigned char flags)
{
    if (len != 8) {
        debugErr("CProcessCh5::processExternalGYRO length error data/length received %i/%i\n", len, 8);
        return -1;
    }
    const Ch5ExtGyroMsg *m = (const Ch5ExtGyroMsg *)msg;
    if (mExtInit != 0) {
        unsigned short dv = m->value - mExtValue;
        m100.valid = 0;
        m100.b5 = 0;
        int d = (m->time - mExtTime) - dv * 0x8000;
        if (mb8 & 1)
            mExtAngle += d * 10;
        else
            mExtAngle -= d * 10;
    } else
        mExtInit = 1;
    m100.time = mTime;
    m100.value = m->value;
    m100.angle = mExtAngle;
    m100.angle = m->ticks;
    unsigned short ts = 0;
    memcpy(&ts, msg + 8, 2);
    debugStd("[%010lu]!%s %04X %04X %08X %04X\n", getTimeMs(), "IGyHfs", ts, m->value, m->time, m->ticks);
    changed();
    notifyListeners(this, 0x21007);
    return 0;
}
