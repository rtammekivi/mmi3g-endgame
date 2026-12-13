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
    int processOutsideTemp(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805c8ac");
    int processSpeedoPulse(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
        __asm__("FUN_0805c72c");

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
extern int ch5StdTrace __asm__("d_0809977c");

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
