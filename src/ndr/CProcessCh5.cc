/* asmtree-syms: _ZTV11CProcessCh5=0x0808ef90 _ZN11CProcessCh5D1Ev=0x0805c690 _ZN11CProcessCh5D0Ev=0x0805c6c4 _ZN10CContainerD2Ev=0x0804621c _ZN6CValueD1Ev=0x08046a20 */
#include <string.h>
#include "CContainer.h"
#include "CTrace.h"

class CProcessCh5 : public CContainer {
public:
    CProcessCh5(int id, const char *name, const char *b);
    virtual ~CProcessCh5();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0805c704");
    virtual const char *className() __asm__("FUN_0805c544");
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

    char m8c[0x1c];
    int mPulseIds[4];
    char mb8[0x60];
    unsigned mTime;
    unsigned short mTime10;
    char m11e[0x16];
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
CContainer *rootObject() __asm__("FUN_08048abc");

const char *CProcessCh5::className()
{
    const char *n = processCh5Class.mName;
    if (n == 0)
        n = "unknown";
    return n;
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
