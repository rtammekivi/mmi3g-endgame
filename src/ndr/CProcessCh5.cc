/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops */
/* asmtree-syms: _ZN6CValueC1Et=0x08048534 _ZTV11CProcessCh5=0x0808ef90 _ZN11CProcessCh5C1EiPKcS1_=0x0805c56c _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN6CValueC1Ev=0x08048910 _ZN11CProcessCh5D1Ev=0x0805c690 _ZN11CProcessCh5D0Ev=0x0805c6c4 _ZN10CContainerD2Ev=0x0804621c _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1EjPKvi=0x08048894 _ZN6CValueC1Es=0x080485b4 */
#define CVALUE_IMPL
#include <string.h>
#include "CContainer.h"
#include "CGpsLog.h"
#include "CTrace.h"

struct Ch5Acc {
    int time;
    int x;
    int y;
    int z;
    unsigned short ticks;
};

struct Ch5AccRec {
    int time;
    int x;
    int y;
    int z;
    unsigned short count;
};

struct Ch5AccCfg {
    int r0[3];
    unsigned uref;
    unsigned bits;
    unsigned sens;
};

class CProcessCh5 : public CContainer {
public:
    CProcessCh5(int id, const char *name, const char *b);
    virtual ~CProcessCh5();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0805c704");
    virtual const char *className() __asm__("FUN_0805c544");
    virtual int reconstruct(const CValue &v) __asm__("FUN_0805eb48");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0805ec30");

    void clearMembers() __asm__("FUN_08045fce");
    int interpretBuffer(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805e914");
    int processGyro(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805cdbc");
    int processRev(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805d7e0");
    int processRiz(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805cabc");
    int processSteeringAngle(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805c988");
    int processExternalGyro(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805d084");
    int processBrakeLightEsp(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805d6a8");
    int processWiper(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805db54");
    int processTemperature(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805e374");
    int process3DAcceleration(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805dde0");
    int processTimeDate(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805e748");
    int processProtocol(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805e614");
    int processOutsideTemp(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805c8ac");
    int processSpeedoPulse(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805c72c");
    int processGearPosition(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805d290");
    int processRevGear(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805d3dc");
    int processCurvetronic(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805da7c");
    int processTractionBrake(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805d50c");
    int processRainSens(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805dcc4");

    int mRizErrors;
    int mRevErrors;
    int mTempErrors;
    int mGyroInit;
    unsigned mGyroTime;
    unsigned mGyroRest;
    unsigned mGyroTicks;
    int mPulseIds[4];
    int mAccInit;
    Ch5Acc mAcc;
    Ch5Acc mAccPrev;
    Ch5AccRec mAccRec;
    Ch5AccCfg mAccCfg;
    unsigned mAccScale;
    float mAccFactor;
    unsigned mTime;
    unsigned short mTime10;
    short m11e;
    int mRizTime;
    int mExtGyroInit;
    unsigned short mExtGyroTicks;
    short m12a;
    unsigned mExtGyroTime;
    int mExtGyroVal;
    char m134;
    char m135;
    CValue m138;
};

extern CClassInfo processCh5Class __asm__("d_0809b500");
static inline long bitSet(unsigned char v, int mask)
{
    return (v & mask) != 0;
}

extern int ch5StdTrace __asm__("d_0809977c");
extern unsigned short prevRizTs __asm__("d_080997a4");
CContainer *rootObject() __asm__("FUN_08048abc");

const char *CProcessCh5::className()
{
    const char *n = processCh5Class.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CProcessCh5::CProcessCh5(int id, const char *name, const char *b)
    : CContainer(id, name, b),
      mRizErrors(0), mRevErrors(0), mTempErrors(0), mGyroInit(0), mGyroTime(0), mGyroRest(0), mGyroTicks(0),
      mAccInit(0), mAccScale(0), mTime(0), mTime10(0), mRizTime(0),
      mExtGyroInit(0), mExtGyroTicks(0), mExtGyroTime(0), mExtGyroVal(0),
      m134(1), m135(1)
{
    mPulseIds[0] = 0x200d2;
    mPulseIds[1] = 0x200d3;
    mPulseIds[2] = 0x200d4;
    mPulseIds[3] = 0x200d5;
    memset(&mAccRec, 0, sizeof mAccRec);
    CIOSObject *o1 = rootObject()->member(0x2021b);
    o1->addListener(this, -1);
    m134 = o1->value(-1).ucharValue();
    CIOSObject *o2 = rootObject()->member(0x2025f);
    o2->addListener(this, -1);
    m135 = o2->value(-1).ucharValue();
}

CProcessCh5::~CProcessCh5()
{
}

CIOSObject *CProcessCh5::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &processCh5Class, 1))
        return this;
    return CContainer::cast(info);
}

void CProcessCh5::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    switch (arg) {
    case 0x7c000002:
        mTime = getTimeMs();
        mTime10 = (mTime + 5) / 10;
        update(src->value(-1), -1);
        notifyListeners();
        clearMembers();
        break;
    case 0x2021b:
        m134 = src->value(-1).ucharValue();
        break;
    case 0x2025f:
        m135 = src->value(-1).ucharValue();
        break;
    }
}

int CProcessCh5::processOutsideTemp(unsigned char id, const unsigned char *msg, unsigned short len,
                                    unsigned char flags)
{
    if (len != 1) {
        debugErr("CProcessCh5::processOutsideTemp length error %i/%i\n", len, 1);
        return -1;
    }
    unsigned char t = *msg++;
    unsigned short ts = 0;
    memcpy(&ts, msg, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X\n", getTimeMs(), "Tempr", ts, t);
    else
        debugStd("[%010lu]!%s %04X %02X\n", getTimeMs(), "Tempr", ts, t);
    m138.assign(-80);
    member(0x204a6)->update(m138, -1);
    return 0;
}

struct Ch5GyroMsg {
    unsigned time;
    unsigned short ticks;
};

struct Ch5GyroRec {
    int value;
    unsigned short count;
};

int CProcessCh5::processRiz(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (len < 1 || len > 8) {
        if (++mRizErrors <= 10 || mRizErrors % 10 == 0)
            debugErr("CProcessCh5::processRIZ length error %u/%i/%ld\n", len, 8, mRizErrors);
        return -1;
    }
    unsigned char i = 0;
    unsigned short v = i;
    const unsigned char *p = msg;
    unsigned short ts = i;
    unsigned short w[4] = { 0, 0, 0, 0 };
    m138.assign(mTime10);
    member(0x200d9)->update(m138, -1);
    unsigned char f = flags;
    do {
        if (f & 1) {
            memcpy(&v, p, 2);
            m138.assign(v);
            member(mPulseIds[i])->update(m138, -1);
        }
        memcpy(&w[i], p, 2);
        i++;
        f >>= 1;
        p += 2;
    } while (i < 4);
    memcpy(&ts, p, 2);
    int own = mTime - mRizTime;
    int ioc = ts - prevRizTs;
    unsigned short count = 0;
    memcpy(&count, msg + 8, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %04X %04X %04X %04X\n", getTimeMs(), "RizW4", count, w[0], w[1], w[2], w[3]);
    else
        debugStd("[%010lu]!%s %04X %04X %04X %04X %04X\n", getTimeMs(), "RizW4", count, w[0], w[1], w[2], w[3]);
    if (own < 60 || own > 150)
        debugErr("RIZ: JITTER OWN CPU [%d] ms, prev/current [%d/%d], mNaviTimestamp [%d]\n", own, mRizTime, mTime,
                 mTime10);
    if (ioc < 60 || ioc > 150) {
        if (ioc + 0xffff < 60 || ioc + 0xffff > 150)
            debugErr("RIZ: JITTER IOC [%d] ms, prev/current [%d/%d], mNaviTimestamp [%d]\n", ioc, prevRizTs, ts,
                     mTime10);
    }
    mRizTime = mTime;
    prevRizTs = ts;
    return 0;
}

int CProcessCh5::processGyro(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (len != 6) {
        debugErr("CProcessCh5::processGYRO length error data/length received %i/%i\n", len, 6);
        return -1;
    }
    const Ch5GyroMsg *g = (const Ch5GyroMsg *)msg;
    m138.assign(mTime10);
    member(0x200de)->update(m138, -1);
    CIOSObject *angle = member(0x200dc);
    short a = angle->value(-1).shortValue();
    CIOSObject *count = member(0x200dd);
    unsigned short n = count->value(-1).ushortValue();
    if (mGyroInit) {
        unsigned short d = g->ticks - mGyroTicks;
        if (d != 0) {
            unsigned t = g->time - mGyroTime + mGyroRest;
            if (m134 & 1)
                a += (short)(t / d - 512);
            else
                a -= (short)(t / d - 512);
            mGyroRest = t - t / d * d;
            n++;
        }
        m138.assign((int)a);
        angle->update(m138, -1);
    } else
        mGyroInit = 1;
    mGyroTicks = g->ticks;
    mGyroTime = g->time;
    m138.assign(n);
    count->update(m138, -1);
    unsigned short ts = 0;
    memcpy(&ts, msg + 6, 2);
    member(0x21100)->update(CValue(ts), -1);
    Ch5GyroRec rec;
    rec.value = a;
    rec.count = n;
    CGpsLog::instance()->write(2, 1, mTime, &rec, sizeof rec);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %04X %08X\n", getTimeMs(), "IGyro", ts, g->ticks, g->time);
    else
        debugStd("[%010lu]!%s %04X %04X %08X\n", getTimeMs(), "IGyro", ts, g->ticks, g->time);
    return 0;
}

struct Ch5StrAngle {
    unsigned short a;
    unsigned char b;
};

struct Ch5Brake {
    unsigned char a;
    unsigned char b;
};

int CProcessCh5::processSteeringAngle(unsigned char id, const unsigned char *msg, unsigned short len,
                                      unsigned char flags)
{
    if (len != 3) {
        debugErr("CProcessCh5::processSTR_ANGLE length error data/length received %i/%i\n", len, 3);
        return -1;
    }
    const Ch5StrAngle *p = (const Ch5StrAngle *)msg;
    m138.assign(mTime10);
    member(0x20367)->update(m138, -1);
    m138.assign(p->a);
    member(0x20366)->update(m138, -1);
    unsigned short ts = 0;
    memcpy(&ts, msg + 3, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %04X %02X\n", getTimeMs(), "StWhe", ts, p->a, p->b);
    else
        debugStd("[%010lu]!%s %04X %04X %02X\n", getTimeMs(), "StWhe", ts, p->a, p->b);
    return 0;
}

int CProcessCh5::processBrakeLightEsp(unsigned char id, const unsigned char *msg, unsigned short len,
                                      unsigned char flags)
{
    if (len != 2) {
        debugErr("CProcessCh5::processBrakeLightESP length error %i/%i\n", len, 2);
        return -1;
    }
    const Ch5Brake *p = (const Ch5Brake *)msg;
    m138.assign(p->a);
    member(0x20395)->update(m138, -1);
    m138.assign(p->b);
    member(0x20396)->update(m138, -1);
    unsigned short ts = 0;
    memcpy(&ts, msg + 2, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X %02X\n", getTimeMs(), "BrESP", ts, p->a, p->b);
    else
        debugStd("[%010lu]!%s %04X %02X %02X\n", getTimeMs(), "BrESP", ts, p->a, p->b);
    return 0;
}

int CProcessCh5::processWiper(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (len != 1) {
        debugErr("CProcessCh5::processWiper length %i/%i\n", len, 1);
        return -1;
    }
    unsigned char v = *msg++;
    long a = v & 1;
    long b = bitSet(v, 2);
    long c = bitSet(v >> 2, 1);
    m138.assign(a);
    member(0x2039d)->update(m138, -1);
    m138.assign(b);
    member(0x203a1)->update(m138, -1);
    m138.assign(c);
    member(0x203ac)->update(m138, -1);
    unsigned short ts = 0;
    memcpy(&ts, msg, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X %02X %02X\n", getTimeMs(), "WipSt", ts, a, b, c);
    else
        debugStd("[%010lu]!%s %04X %02X %02X %02X\n", getTimeMs(), "WipSt", ts, a, b, c);
    return 0;
}

struct Ch5ExtGyro {
    unsigned time;
    unsigned short a;
    unsigned short ticks;
};

int CProcessCh5::processExternalGyro(unsigned char id, const unsigned char *msg, unsigned short len,
                                     unsigned char flags)
{
    if (len != 8) {
        debugErr("CProcessCh5::processExternalGYRO length error data/length received %i/%i\n", len, 8);
        return -1;
    }
    const Ch5ExtGyro *g = (const Ch5ExtGyro *)msg;
    if (mExtGyroInit != 0) {
        unsigned short dt = g->ticks - mExtGyroTicks;
        int d = (g->time - mExtGyroTime) - ((unsigned)dt * 0x8000);
        if (m135 & 1)
            mExtGyroVal += d * 10;
        else
            mExtGyroVal -= d * 10;
    } else {
        mExtGyroInit = 1;
    }
    mExtGyroTicks = g->ticks;
    mExtGyroTime = g->time;
    m138.assign(mTime10);
    member(0x200e2)->update(m138, -1);
    m138.assignInt(mExtGyroVal);
    member(0x200df)->update(m138, -1);
    m138.assign(g->a);
    member(0x200e0)->update(m138, -1);
    m138.assign(g->ticks);
    member(0x200e1)->update(m138, -1);
    unsigned short ts = 0;
    memcpy(&ts, msg + 8, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %04X %08X %04X\n", getTimeMs(), "EGyro", ts, g->ticks, g->time, g->a);
    else
        debugStd("[%010lu]!%s %04X %04X %08X %04X\n", getTimeMs(), "EGyro", ts, g->ticks, g->time, g->a);
    return 0;
}

int CProcessCh5::processTimeDate(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (len != 7) {
        debugErr("CProcessCh5::processTIMEDATE length error %i/%i\n", len, 7);
        return -1;
    }
    const unsigned char *p = msg;
    const unsigned char *q = msg + 6;
    m138.assign(mTime10);
    member(0x2036a)->update(m138, -1);
    m138.setBytes(msg, 6);
    member(0x20368)->update(m138, -1);
    m138.assign(*q);
    member(0x20369)->update(m138, -1);
    unsigned short ts = 0;
    memcpy(&ts, msg + 7, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X %02X %02X %02X %02X %02X %02X\n", getTimeMs(), "TimeD", ts,
                  p[0], p[1], p[2], p[3], p[4], p[5], *q);
    else
        debugStd("[%010lu]!%s %04X %02X %02X %02X %02X %02X %02X %02X\n", getTimeMs(), "TimeD", ts,
                 p[0], p[1], p[2], p[3], p[4], p[5], *q);
    return 0;
}

int CProcessCh5::processTemperature(unsigned char id, const unsigned char *msg, unsigned short len,
                                    unsigned char flags)
{
    if (len != 16) {
        if (++mTempErrors <= 10 || mTempErrors % 10 == 0)
            debugErr("CProcessCh5::processTEMPERATURE length error %u/%i/%ld\n", len, 16, mTempErrors);
        return -1;
    }
    m138.assign(mTime10);
    member(0x20316)->update(m138, -1);
    unsigned short ts = 0;
    if (msg != 0)
        memcpy(&ts, msg + 16, 2);
    short t[8] = { 0 };
    const unsigned char *p = msg;
    unsigned char i = 0;
    unsigned char f = flags;
    do {
        if (f & 1) {
            memcpy(&t[i], p, 2);
            member(0x20307)->value(-1).setElement(&CValue(t[i]), i);
        }
        i++;
        f >>= 1;
        p += 2;
    } while (i < 8);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i)\n",
                  getTimeMs(), "Temperature", ts, (unsigned short)t[0], t[0], (unsigned short)t[1], t[1],
                  (unsigned short)t[2], t[2], (unsigned short)t[3], t[3], (unsigned short)t[4], t[4],
                  (unsigned short)t[5], t[5], (unsigned short)t[6], t[6], (unsigned short)t[7], t[7]);
    else
        debugStd("[%010lu]!%s %04X %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i)\n",
                 getTimeMs(), "Temperature", ts, (unsigned short)t[0], t[0], (unsigned short)t[1], t[1],
                 (unsigned short)t[2], t[2], (unsigned short)t[3], t[3], (unsigned short)t[4], t[4],
                 (unsigned short)t[5], t[5], (unsigned short)t[6], t[6], (unsigned short)t[7], t[7]);
    return 0;
}

int CProcessCh5::processProtocol(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (len != 4) {
        debugErr("CProcessCh5::processPROTOCOL length error %i/%i\n", len, 4);
        return -1;
    }
    const unsigned short *p = (const unsigned short *)msg;
    m138.assign(mTime10);
    member(0x2036c)->update(m138, -1);
    m138.setBytes(msg, 4);
    member(0x2036b)->update(m138, -1);
    unsigned short ts = 0;
    memcpy(&ts, msg + 4, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %04X %04X\n", getTimeMs(), "PrVer", ts, p[0], p[1]);
    else
        debugStd("[%010lu]!%s %04X %04X %04X\n", getTimeMs(), "PrVer", ts, p[0], p[1]);
    return 0;
}

int CProcessCh5::processSpeedoPulse(unsigned char id, const unsigned char *msg, unsigned short len,
                                    unsigned char flags)
{
    if (len != 2) {
        debugErr("CProcessCh5::processSpeedoPulse length error %i/%i\n", len, 2);
        return -1;
    }
    m138.assign(mTime10);
    member(0x200d9)->update(m138, -1);
    unsigned short pulses = 0;
    memcpy(&pulses, msg, 2);
    unsigned short ts = 0;
    memcpy(&ts, msg + 2, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X\n", getTimeMs(), "SpeedoPulse", ts, pulses);
    else
        debugStd("[%010lu]!%s %04X %02X\n", getTimeMs(), "SpeedoPulse", ts, pulses);
    m138.assign(pulses);
    member(mPulseIds[0])->update(m138, -1);
    member(mPulseIds[1])->update(m138, -1);
    member(mPulseIds[2])->update(m138, -1);
    member(mPulseIds[3])->update(m138, -1);
    return 0;
}

struct Ch5Gear {
    char data[9];
    unsigned char gear;
};

int CProcessCh5::processGearPosition(unsigned char id, const unsigned char *msg, unsigned short len,
                                     unsigned char flags)
{
    if (len != 10) {
        debugErr("CProcessCh5::processGearPosition length error-is: %i, should:%i, sizeof:%i\n", len, 10, 10);
        return -1;
    }
    m138.assign(mTime10);
    member(0x200db)->update(m138, -1);
    Ch5Gear g;
    memcpy(&g, msg, 10);
    unsigned short ts = 0;
    memcpy(&ts, msg + 10, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X\n", getTimeMs(), "GearPosition", ts, g.gear);
    else
        debugStd("[%010lu]!%s %04X %02X\n", getTimeMs(), "GearPosition", ts, g.gear);
    m138.assign(g.gear);
    rootObject()->member(0x200da)->update(m138, -1);
    return 0;
}

int CProcessCh5::processRev(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (len < 1 || len > 4) {
        if (++mRevErrors <= 10 || mRevErrors % 10 == 0)
            debugErr("CProcessCh5::processREV length error %u/%i/%ld\n", len, 4, mRevErrors);
        return -1;
    }
    unsigned char i = 0;
    unsigned char rl = 0;
    unsigned char rr = 0;
    unsigned char fl = 0;
    unsigned char fr = 0;
    const unsigned char *p = msg;
    m138.assign(mTime10);
    member(0x200db)->update(m138, -1);
    unsigned char dir = 0;
    unsigned char f = flags;
    for (i = 0; i < 4; i++, f >>= 1, p++) {
        switch (i) {
        case 0:
            rl = 0;
            if (f & 1) {
                rl = *p;
                if (rl == 2)
                    dir = 1;
            }
            break;
        case 1:
            rr = 0;
            if (f & 1) {
                rr = *p;
                if (rr == 2)
                    dir = 1;
            }
            break;
        case 2:
            fl = 0;
            if (f & 1) {
                fl = *p;
                if (fl == 2)
                    dir = 1;
            }
            break;
        case 3:
            fr = 0;
            if (f & 1) {
                fr = *p;
                if (fr == 2)
                    dir = 1;
            }
            break;
        }
    }
    unsigned short ts = 0;
    memcpy(&ts, msg + 4, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X\n", getTimeMs(), "RevW4", ts, dir);
    else
        debugStd("[%010lu]!%s %04X %02X\n", getTimeMs(), "RevW4", ts, dir);
    m138.assign(dir);
    member(0x200da)->update(m138, -1);
    m138.assign(rl);
    member(0x200e3)->update(m138, -1);
    m138.assign(rr);
    member(0x200e4)->update(m138, -1);
    m138.assign(fl);
    member(0x200e5)->update(m138, -1);
    m138.assign(fr);
    member(0x200e6)->update(m138, -1);
    return 0;
}

int CProcessCh5::processRevGear(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (len != 1) {
        debugErr("CProcessCh5::processRevGear length error %i/%i\n", len, 1);
        return -1;
    }
    m138.assign(mTime10);
    rootObject()->member(0x20202)->update(m138, -1);
    unsigned char rev = *msg++;
    unsigned short ts = 0;
    memcpy(&ts, msg, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X\n", getTimeMs(), "RevGear", ts, rev);
    else
        debugStd("[%010lu]!%s %04X %02X\n", getTimeMs(), "RevGear", ts, rev);
    m138.assign(rev);
    rootObject()->member(0x200da)->update(m138, -1);
    return 0;
}

int CProcessCh5::processCurvetronic(unsigned char id, const unsigned char *msg, unsigned short len,
                                    unsigned char flags)
{
    if (len != 1) {
        debugErr("CProcessCh5::processCURVETRONIC length error %i/%i\n", len, 1);
        return -1;
    }
    unsigned char c = *msg++;
    unsigned short ts = 0;
    memcpy(&ts, msg, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %02X\n", getTimeMs(), "Curve", c);
    else
        debugStd("[%010lu]!%s %02X\n", getTimeMs(), "Curve", c);
    m138.assign((long)(c & 1));
    member(0x20102)->update(m138, -1);
    return 0;
}

int CProcessCh5::processTractionBrake(unsigned char id, const unsigned char *msg, unsigned short len,
                                      unsigned char flags)
{
    if (len != 1) {
        debugErr("CProcessCh5::processTractionBrake length error %i/%i\n", len, 1);
        return -1;
    }
    unsigned char a = msg[0] & 3;
    unsigned char b = (msg[0] & 0xc) >> 2;
    unsigned char c = (msg[0] & 0x30) >> 4;
    unsigned char d = (msg[0] & 0xc0) >> 6;
    m138.assign(a);
    member(0x20398)->update(m138, -1);
    m138.assign(b);
    member(0x20399)->update(m138, -1);
    m138.assign(c);
    member(0x2039a)->update(m138, -1);
    m138.assign(d);
    member(0x2039b)->update(m138, -1);
    unsigned short ts = 0;
    memcpy(&ts, msg + 1, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X %02X %02X %02X \n", getTimeMs(), "TrBrk", ts, a, b, c, d);
    else
        debugStd("[%010lu]!%s %04X %02X %02X %02X %02X \n", getTimeMs(), "TrBrk", ts, a, b, c, d);
    return 0;
}

int CProcessCh5::processRainSens(unsigned char id, const unsigned char *msg, unsigned short len,
                                 unsigned char flags)
{
    if (len != 1) {
        debugErr("CProcessCh5::processRainSens length error %i/%i\n", len, 1);
        return -1;
    }
    unsigned char r = *msg++;
    unsigned short ts = 0;
    memcpy(&ts, msg, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X\n", getTimeMs(), "RSens", ts, r);
    else
        debugStd("[%010lu]!%s %04X %02X\n", getTimeMs(), "RSens", ts, r);
    long rain = bitSet(r, 0x10);
    m138.assign((unsigned short)(r & 7));
    member(0x2039f)->update(m138, -1);
    m138.assign(rain);
    member(0x203a0)->update(m138, -1);
    return 0;
}

int CProcessCh5::interpretBuffer(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (msg == 0) {
        debugErr("CProcessCh5::interpretBuffer null pointer tag/subtag/length %u/%u/%u \n", id, flags, len);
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
    case 4:
        processSteeringAngle(id, msg, len, flags);
        break;
    case 5:
        processExternalGyro(id, msg, len, flags);
        break;
    case 6:
        processBrakeLightEsp(id, msg, len, flags);
        break;
    case 7:
        processTractionBrake(id, msg, len, flags);
        break;
    case 8:
        processOutsideTemp(id, msg, len, flags);
        break;
    case 9:
        processRainSens(id, msg, len, flags);
        break;
    case 10:
        processWiper(id, msg, len, flags);
        break;
    case 11:
        processCurvetronic(id, msg, len, flags);
        break;
    case 12:
        processRevGear(id, msg, len, flags);
        break;
    case 13:
        processSpeedoPulse(id, msg, len, flags);
        break;
    case 14:
        processGearPosition(id, msg, len, flags);
        break;
    case 15:
        processTemperature(id, msg, len, flags);
        break;
    case 16:
        process3DAcceleration(id, msg, len, flags);
        break;
    case 0xf0:
        processTimeDate(id, msg, len, flags);
        break;
    case 0xff:
        processProtocol(id, msg, len, flags);
        break;
    default:
        debugErr("no valid ch5 ID! %i\n", id);
        return 0;
    }
    return 0;
}

int CProcessCh5::process3DAcceleration(unsigned char id, const unsigned char *msg, unsigned short len,
                                       unsigned char flags)
{
    if (len != 14) {
        debugErr("CProcessCh5::process3DAcceleration length error %i(is),/%i(should)\n", len, 14);
        return -1;
    }
    if (mAccInit != 0) {
        memcpy(&mAcc.x, msg, 14);
        unsigned d;
        if (mAcc.ticks > mAccPrev.ticks)
            d = mAcc.ticks - mAccPrev.ticks;
        else
            d = mAcc.ticks - mAccPrev.ticks + 0x10000;
        unsigned half = mAccScale >> 1;
        float v = ((float)(mAcc.x - mAccPrev.x) / (float)d - (float)half) * mAccFactor;
        if (v >= 0)
            mAccRec.x = (int)(v + 0.5);
        else
            mAccRec.x = -(int)(-v + 0.5);
        v = ((float)(mAcc.y - mAccPrev.y) / (float)d - (float)half) * mAccFactor;
        if (v >= 0)
            mAccRec.y = (int)(v + 0.5);
        else
            mAccRec.y = -(int)(-v + 0.5);
        v = ((float)(mAcc.z - mAccPrev.z) / (float)d - (float)half) * mAccFactor;
        if (v >= 0)
            mAccRec.z = (int)(v + 0.5);
        else
            mAccRec.z = -(int)(-v + 0.5);
        mAccRec.time = mTime10;
        mAccRec.count++;
        memcpy(&mAccPrev, &mAcc, sizeof mAcc);
        rootObject()->member(0x20649)->update(CValue(sizeof mAccRec, &mAccRec, 0), -1);
        unsigned short ts = 0;
        memcpy(&ts, msg + 14, 2);
        if (ch5StdTrace == 0)
            debugInfo("[%010lu]!%s %04X %04d,%04d,%04d,%04d\n", getTimeMs(), "3D-Acceleration", ts, mAccRec.x,
                      mAccRec.y, mAccRec.z, mAccRec.count);
        else
            debugInfo("[%010lu]!%s %04X %04d,%04d,%04d,%04d\n", getTimeMs(), "3D-Acceleration", ts, mAccRec.x,
                      mAccRec.y, mAccRec.z, mAccRec.count);
    } else {
        int n = rootObject()->member(0x2064a)->value(-1).size();
        if (n == 24)
            memcpy(&mAccCfg, rootObject()->member(0x2064a)->value(-1).payload(), 24);
        else
            debugErr("CProcessCh5::process3DAcceleration config length error config/idconfig %i/%i\n", 24, n);
        int ok = 1;
        if (mAccCfg.bits >= 8 && mAccCfg.bits <= 16) {
            if (mAccScale == 0)
                mAccScale = 1 << mAccCfg.bits;
        } else {
            ok = 0;
            debugErr("CProcessCh5::process3DAcceleration adc resolution error: %i, possible range(%i-%i)\n",
                     mAccCfg.bits, 8, 16);
        }
        if (mAccCfg.uref < 200 || mAccCfg.uref > 3300) {
            ok = 0;
            debugErr("CProcessCh5::process3DAcceleration adc URef error: %i, possible range(%i-%i)\n",
                     mAccCfg.uref, 200, 3300);
        }
        if (mAccCfg.sens < 100 || mAccCfg.sens > 1000) {
            ok = 0;
            debugErr("CProcessCh5::process3DAcceleration adc sensitivity error: %i, possible range(%i-%i)\n",
                     mAccCfg.sens, 100, 1000);
        }
        if (ok == 1) {
            mAccInit = ok;
            mAccFactor = (float)mAccCfg.uref * 1000.0f / (float)mAccScale / (float)mAccCfg.sens;
            memcpy(&mAccPrev.x, msg, 14);
        }
    }
    return 0;
}

int CProcessCh5::reconstruct(const CValue &v)
{
    int off = 0;
    const unsigned char *p = (const unsigned char *)((CValue &)v).payload();
    unsigned char tag = p[0];
    unsigned short len = (p[3] << 8) + p[2];
    if (tag == 0) {
        unsigned char count = p[1];
        const unsigned char *q = p + 4;
        short i = tag;
        __asm__("" : "+r"(i));
        for (; i < count; i++) {
            if (off >= len)
                break;
            const unsigned char *h = q;
            unsigned char t = *h++;
            unsigned char s = *h;
            unsigned short l = (q[3] << 8) + q[2];
            interpretBuffer(t, q + 4, l, s);
            q += l + 6;
            off += l + 6;
        }
    } else {
        interpretBuffer(tag, p + 4, len, p[1]);
    }
    return 1;
}

void staticInit(int init, int prio) __asm__("FUN_0805ed20");
void globalInit() __asm__("FUN_0805ed88");
void globalExit() __asm__("FUN_0805eda4");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&processCh5Class, "CProcessCh5");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&processCh5Class);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
