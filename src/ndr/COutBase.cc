/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
/* asmtree-syms: _ZTV8COutBase=0x0808fa30 _ZN8COutBaseC1EiPKcS1_=0x0805f348 _ZN8COutBaseC2EiPKcS1_=0x0805f31c _ZN8COutBaseD0Ev=0x0805f3b4 _ZN8COutBaseD1Ev=0x0805f394 _ZN8COutBaseD2Ev=0x0805f374 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN10CValueIterC1ERK6CValue=0x08046884 _ZN6CValueD1Ev=0x08046a20 */
#include "CContainer.h"
#include <string.h>
#include "CTrace.h"

class CResMgr {
public:
    static CResMgr *instance() __asm__("FUN_08083a4c");
    int send(const void *buf, unsigned n, const char *dev) __asm__("FUN_080831d0");
};

class CValueIter {
public:
    CValueIter(const CValue &v);
    void reset(int recurse) __asm__("FUN_0804681c");
    int done() __asm__("FUN_0804680a");
    CValue next(int *key) __asm__("FUN_080468b8");

    CValue mValue;
    char *mCur;
    char *mEnd;
    int mDone;
    int mRecurse;
};

struct OutMsg {
    int type;
    union {
        unsigned short w[0xd8];
        int l[0x6c];
    };
};

unsigned short sensorMsgSize(const void *msg, int n) __asm__("FUN_0807cd34");

extern const char coldMsg[] __asm__("d_0808fb94");
extern int gOldGyrCalc __asm__("d_08099558");
extern int gGyrSumFactor __asm__("d_080997a8");
extern unsigned short gGyrLastDt __asm__("d_080997ac");
extern unsigned short gGyrLastCount __asm__("d_080997ae");

class COutBase : public CContainer {
public:
    COutBase(int id, const char *name, const char *b);
    virtual ~COutBase();
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0805fc00");
    virtual void send(const void *data, unsigned short len) __asm__("FUN_0805f3e0");

    int sendWheel(CValue &v) __asm__("FUN_0805f484");
    int sendGyro(CValue &v) __asm__("FUN_0805f414");

    int sendGyrSum(CValue &v) __asm__("FUN_0805f644");
    int sendStatus(CValue &v) __asm__("FUN_0805f8b4");
    unsigned short toTemp(int t) __asm__("FUN_0805f984");
    int sendTemp(CValue &v) __asm__("FUN_0805f9cc");
    int sendGps(CValue &v) __asm__("FUN_0805f594");
    int sendRaw(CValue &v) __asm__("FUN_0805fbac");

    int m8c;
    int m90;
    int m94;
    int m98;
    short m9c;
    short mA0pad;
    unsigned short mA0;
    int mA4;
};

COutBase::COutBase(int id, const char *name, const char *b)
    : CContainer(id, name, b)
{
    mA0 = 0;
}

COutBase::~COutBase()
{
}

void COutBase::send(const void *data, unsigned short len)
{
    CResMgr::instance()->send(data, len, "MSQ");
}

int COutBase::sendGyro(CValue &v)
{
    OutMsg m;
    m.type = 27;
    v.get(20, &m8c);
    m.w[0] = m8c;
    m.l[2] = m90;
    m.l[3] = m94;
    m.l[4] = m98;
    m.w[1] = 7;
    m.w[2] = m9c;
    send(&m, 24);
    return 1;
}

int COutBase::sendWheel(CValue &v)
{
    OutMsg m;
    m.type = 1;
    CValueIter it(v);
    it.reset(1);
    m.w[2] = it.next(0).ushortValue();
    m.w[3] = it.next(0).ushortValue();
    m.w[4] = it.next(0).ushortValue();
    m.w[5] = it.next(0).ushortValue();
    m.w[1] = 0;
    if (mA0 != 0)
        m.w[1] = 0x8000;
    m.w[0] = it.next(0).ushortValue();
    m.w[6] = 0;
    send(&m, 18);
    return 1;
}

int COutBase::sendGps(CValue &v)
{
    OutMsg m;
    unsigned short n = sizeof(m);
    v.get(n, &m);
    switch (m.type) {
    case 21:
        if (m.w[2] > 0x100)
            debugErr("processNavGPS, wrong UBLOX Payload length = %i\n", m.w[2]);
        n = m.w[2] + 12;
        break;
    case 4:
    case 28:
        break;
    default:
        debugInfo("processNavGPS, wrong sensorUnion.mTypeid = %i)\n", m.type);
    }
    send(&m, n);
    return 1;
}

int COutBase::sendTemp(CValue &v)
{
    OutMsg m;
    int count = 0;
    m.type = 22;
    CValueIter it(v);
    it.reset(1);
    do {
        int key = 0;
        CValue e = it.next(&key);
        if (key == 0x20307) {
            if (e.type() == 9)
                memcpy(&count, e.payload(), 4);
            if (count != 8)
                debugStd("arraySize temperature error = %i)\n", count);
            short t = e.at(0).shortValue();
            m.w[1] = toTemp(t);
            m.w[2] = 1;
            send(&m, sizeof(m));
            e.at(1).shortValue();
            t = e.at(2).shortValue();
            m.w[1] = toTemp(t);
            m.w[2] = 0;
        } else if (key == 0x20316) {
            m.w[0] = e.ushortValue();
        }
    } while (!it.done());
    send(&m, 10);
    return 1;
}

int COutBase::sendRaw(CValue &v)
{
    OutMsg m;
    m.type = 5;
    v.get(0x104, m.w);
    send(&m, sensorMsgSize(&m, 4));
    return 1;
}

int COutBase::sendGyrSum(CValue &v)
{
    OutMsg m;
    m.type = 2;
    CValueIter it(v);
    it.reset(1);
    if (gOldGyrCalc == 0)
    {
        m.w[2] = it.next(0).shortValue();
        m.w[3] = it.next(0).ushortValue();
        m.w[0] = it.next(0).ushortValue();
        m.w[1] = 0;
    }
    else
    {
        if (mA4 != 0)
        {
            short sum = it.next(0).shortValue();
            m.w[3] = it.next(0).ushortValue();
            m.w[0] = it.next(0).ushortValue();
            unsigned short count = it.next(0).ushortValue();
            unsigned short dt;
            if (count > gGyrLastCount)
            {
                dt = count - gGyrLastCount;
            }
            else
            {
                dt = count + 0x10000 - gGyrLastCount;
            }
            if (dt != gGyrLastDt || gGyrSumFactor == 0)
            {
                debugErr("COutNavCore old calcedGyrSumFactor = %i\n", gGyrSumFactor);
                gGyrSumFactor = dt * 1000u / 160;
                debugErr("COutNavCore new calcedGyrSumFactor = %i\n", gGyrSumFactor);
            }
            m.w[2] = sum * 1000 / gGyrSumFactor;
            gGyrLastCount = count;
            gGyrLastDt = dt;
        }
        else
        {
            it.next(0);
            it.next(0);
            it.next(0);
            gGyrLastCount = it.next(0).ushortValue();
            mA4 = 1;
            return 1;
        }
    }
    send(&m, 12);
    return 1;
}

int COutBase::sendStatus(CValue &v)
{
    OutMsg m;
    m.type = 3;
    CValueIter it(v);
    it.reset(1);
    m.l[1] = it.next(0).intValue();
    m.w[4] = it.next(0).ushortValue();
    m.w[0] = it.next(0).ushortValue();
    m.w[1] = 0;
    send(&m, 16);
    return 1;
}

unsigned short COutBase::toTemp(int t)
{
    unsigned short r = 0xffff;
    if (t >= -400)
        r = t + 400;
    else
        debugStd(coldMsg, t);
    return r;
}

void COutBase::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    CValue &v = src->value(-1);
    debugInfo("COutNavCore: id=(%08x)\n", arg);
    switch (arg) {
    case 0x10c0002:
        sendWheel(v);
        break;
    case 0x10c0003: {
        CValueIter it(v);
        it.reset(1);
        int on = it.next(0).isTrue();
        mA0 = on == 1;
        debugInfo("COutNavCore: rev=%s\n", mA0 == 1 ? "true" : "false");
        break;
    }
    case 0x10c0004:
        sendGyrSum(v);
        break;
    case 0x10c000a:
        sendStatus(v);
        break;
    case 0x10c000e:
        sendTemp(v);
        break;
    case 0x20649:
        sendGyro(v);
        break;
    case 0x205c2:
        sendRaw(v);
        break;
    case 0x2066a:
        sendGps(v);
        break;
    }
}

