/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fweb -funswitch-loops */
/* asmtree-syms: _ZGVZN9CDrEngine8instanceEvE1e=0x0809b538 _ZZN9CDrEngine8instanceEvE1e=0x0809b540 */
/* asmtree-syms: _ZTV17COutDeadReckoning=0x080909d8 _ZN17COutDeadReckoningC1EiPKcS1_=0x080637a4 _ZN17COutDeadReckoningD1Ev=0x08063838 _ZN17COutDeadReckoningD0Ev=0x08063880 _ZN8COutBaseC2EiPKcS1_=0x0805f31c _ZN8COutBaseD2Ev=0x0805f374 _ZN10CDrAdapterC1Ev=0x08065f3c _ZN10CDrAdapterD1Ev=0x08065410 _ZTV8CDrFrame=0x08090d14 _ZN8CDrFrameC1Ev=0x08063efc _ZN8CDrFrameD1Ev=0x08063f38 _ZN8CDrFrameD0Ev=0x08063f50 */
#include <semaphore.h>
#include <string.h>
#include <stdio.h>
#include "CContainer.h"
#include "CTrace.h"

void *operator new(unsigned n) throw();

struct CDrCmd {
    CDrCmd(int t, unsigned short i0 = 0) : type(t), id(i0), len(0) {}
    int type;
    unsigned short id;
    unsigned short len;
    union {
        int i;
        float f;
        char data[0x1b4];
    };
};

class CDrKalman {
public:
    void start() __asm__("FUN_08074308");
    void stop() __asm__("FUN_08074348");
    void reset() __asm__("FUN_08077630");
    void reset(int v) __asm__("FUN_0807608c");
    void setX(int v) { mX = v; }
    void setF(float v) { mF = v; }
    char m0[0x448];
    float mF;
    int mX;
};

class CDrAdapter {
public:
    CDrAdapter();
    virtual ~CDrAdapter();
    void Close() __asm__("FUN_08065b68");
    void SetMapFeedback(int v) __asm__("FUN_08065cec");
    void shutdown() __asm__("FUN_08070ab8");
    void start() __asm__("FUN_080671c4");
    void setIgnition(int on) __asm__("FUN_080635f4");
    void setX(int v) __asm__("FUN_08063660");
    void setF(float v) __asm__("FUN_0806367a");
    void resetKalman(unsigned short id) __asm__("FUN_08063694");
    void resetKalman(unsigned short id, int v) __asm__("FUN_080636c8");
    void data(const void *p, unsigned short len) __asm__("FUN_08072698");
    void dispatch(CDrCmd *c) __asm__("FUN_080636fc");

    char m4[0x5a4 - 4];
    CDrKalman mKalman;
    char m5a4[0xcac - 0x5a4 - sizeof(CDrKalman)];
    int mIgnition;
    char mcb0[0xfc4 - 0xcb0];
    short mResetId;
};

void CDrAdapter::setIgnition(int on)
{
    if (on == 1) {
        if (mIgnition != 1)
            mKalman.start();
        mIgnition = on;
    } else {
        if (mIgnition == 1)
            mKalman.stop();
        mIgnition = 0;
    }
}

void CDrAdapter::setX(int v)
{
    mKalman.setX(v);
}

void CDrAdapter::setF(float v)
{
    mKalman.setF(v);
}

void CDrAdapter::resetKalman(unsigned short id)
{
    if ((unsigned short)(mResetId - id) < 100)
        mKalman.reset();
}

void CDrAdapter::resetKalman(unsigned short id, int v)
{
    if ((unsigned short)(mResetId - id) < 100)
        mKalman.reset(v);
}

void CDrAdapter::dispatch(CDrCmd *c)
{
    switch (c->type) {
    case 1:
        data(c->data, c->len);
        break;
    case 2:
        resetKalman(c->id);
        break;
    case 3:
        resetKalman(c->id, c->i);
        break;
    case 4:
        setX(c->i);
        break;
    case 5:
        setIgnition(c->i);
        break;
    case 6:
        setF(c->f);
        break;
    }
}

class CDrCore {
public:
    CDrCore() { init(); }
    void init() __asm__("FUN_08081858");
    char m[0x400];
};

void multicoreLog(int module, int kind, const char *fmt, ...) __asm__("FUN_0806ee38");
int drCoreRun(void *core, const char *cmd, char *buf, int size, int *len) __asm__("FUN_08081658");

class CDrEngine {
public:
    CDrEngine(CDrCore *core) : mCore(core) {}
    static CDrEngine *instance() __asm__("FUN_08063518");
    int run(const char *cmd) __asm__("FUN_08063590");
    CDrCore *mCore;
};


CDrEngine *CDrEngine::instance()
{
    static CDrEngine *e = new CDrEngine(new CDrCore);

    return e;
}

int CDrEngine::run(const char *cmd)
{
    char buf[0x16e4];
    int len;
    int r = drCoreRun(mCore, cmd, buf, 0x16e3, &len);
    if (r == 0)
        multicoreLog(114, 2, "%s", buf);
    return r;
}

class COutBase : public CContainer {
public:
    COutBase(int id, const char *name, const char *b);
    virtual ~COutBase();
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0805fc00");
    virtual void send(const void *data, unsigned short len) __asm__("FUN_0805f3e0");
    char m8c[0xa0 - 0x8c];
    short mA0;
};

class COutDeadReckoning : public COutBase {
public:
    COutDeadReckoning(int id, const char *name, const char *b);
    virtual ~COutDeadReckoning();
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08063944");
    virtual void send(const void *data, unsigned short len) __asm__("FUN_080638d0");
    virtual int waitData() __asm__("FUN_08063e54");
    virtual void close() __asm__("FUN_08063e6c");

    int wait() __asm__("FUN_08063e04");
    static unsigned short now10() __asm__("FUN_08063ecc");

    int mA4;
    sem_t mSem;
    int mClosed;
    CDrAdapter mAdapter;
};

COutDeadReckoning::COutDeadReckoning(int id, const char *name, const char *b)
    : COutBase(id, name, b), mClosed(0)
{
    int r = sem_init(&mSem, 0, 0);
    if (r != 0)
        debugErr("COutDeadReckoning::sem_init() error (%s)\n", strerror(r));
    mAdapter.start();
}

COutDeadReckoning::~COutDeadReckoning()
{
    mAdapter.shutdown();
}

int COutDeadReckoning::wait()
{
    int r = sem_wait(&mSem);
    if (r != 0) {
        debugErr("COutDeadReckoning::sem_wait() error (%s)\n", strerror(r));
        return r;
    }
    return 0;
}

int COutDeadReckoning::waitData()
{
    wait();
    return 1;
}

void COutDeadReckoning::close()
{
    if (mClosed)
        return;
    int r = sem_destroy(&mSem);
    if (r == 0) {
        mClosed = 1;
    } else {
        printf("COutDeadReckoning::sem_destroy() error (%s)\n", strerror(r));
        mClosed = 1;
    }
}

unsigned short COutDeadReckoning::now10()
{
    return (getTimeMs() + 5) / 10;
}

extern int drNoMapMatch __asm__("d_08099570");

struct CDrState {
    unsigned value;
    int id;
};

struct CDrMapData {
    int a;
    int b;
    int c;
    int d;
    unsigned short e;
    short f;
};

struct CDrMapMatch {
    unsigned long v[8];
};

void COutDeadReckoning::notify(CIOSObject *src, int id)
{
    if (id == -1)
        id = src->id();
    CValue &v = src->value(-1);
    debugInfo("COutDeadReckoning: id=(%08x)\n", id);
    switch (id) {
        case 0x20318: {
            CDrState m;
            src->value(-1).get(8, (void *)&m);
            switch (m.value) {
                case 0: {
                    multicoreLog(50, 2, "DEAD_RECKONING_CMD : DR_CMD_RESET_KALMAN\n");
                    CDrCmd c(2, m.id);
                    mAdapter.dispatch(&c);
                    break;
                }
                case 1: {
                    multicoreLog(50, 2, "DEAD_RECKONING_CMD : DR_CMD_MAP_MISSMATCH\n");
                    CDrCmd c(3, m.id);
                    c.i = 1;
                    mAdapter.dispatch(&c);
                    break;
                }
            default:
                debugErr("COutDeadReckoning: unknown command %08X\n", m.value);
                break;
            }
            break;
        }
        case 0x20319: {
            CDrState m;
            src->value(-1).get(8, (void *)&m);
            switch (m.value) {
                case 0: {
                    multicoreLog(50, 2, "DEAD_RECKONING_OPERATION_MODE : DR_MODE_NORMAL\n");
                    CDrCmd c(4, m.id);
                    c.i = 0;
                    mAdapter.dispatch(&c);
                    CDrCmd c2(5, m.id);
                    c.i = 0;
                    mAdapter.dispatch(&c2);
                    break;
                }
                case 1: {
                    multicoreLog(50, 2, "DEAD_RECKONING_OPERATION_MODE : DR_MODE_FERRY_TRAIN\n");
                    CDrCmd c(5, m.id);
                    c.i = 0;
                    mAdapter.dispatch(&c);
                    CDrCmd c2(4, m.id);
                    c2.i = 1;
                    mAdapter.dispatch(&c2);
                    break;
                }
                case 2: {
                    multicoreLog(50, 2, "DEAD_RECKONING_OPERATION_MODE : DR_MODE_OFF_ROAD\n");
                    CDrCmd c(4, m.id);
                    c.i = 0;
                    mAdapter.dispatch(&c);
                    CDrCmd c2(5, m.id);
                    c2.i = 1;
                    mAdapter.dispatch(&c2);
                    break;
                }
            default:
                debugErr("COutDeadReckoning: unknown operationMode %08X\n", m.value);
                break;
            }
            break;
        }
        case 0x20289: {
            CDrMapMatch mm;
            src->value(-1).get(32, &mm);
            CDrCmd c(1, mm.v[4]);
            CDrMapData *d = (CDrMapData *)c.data;
            c.i = 26;
            c.len = 20;
            d->c = mm.v[1];
            d->d = mm.v[0];
            d->e = mm.v[2] / 100;
            d->f = mm.v[3] == 1;
            d->b = mm.v[4];
            if (mm.v[3] != 0 && drNoMapMatch == 0) {
                multicoreLog(50, 2, "MAP MATCH (%lu %lu) %lu (%lu) DR %lu (%lu %lu) %lu", mm.v[0], mm.v[1], mm.v[2],
                    mm.v[3], mm.v[4], mm.v[5], mm.v[6], mm.v[7]);
                mAdapter.dispatch(&c);
            } else {
                multicoreLog(50, 2, "NO MAP MATCH (%lu %lu) %lu (%lu) DR %lu (%lu %lu) %lu", mm.v[0], mm.v[1], mm.v[2],
                    mm.v[3], mm.v[4], mm.v[5], mm.v[6], mm.v[7]);
            }
            break;
        }
        case 0x205dd: {
            int x;
            src->value(-1).get(4, &x);
            mAdapter.SetMapFeedback(x);
            break;
        }
        case 0x2066a: {
            char buf[0x1b4];
            v.get(0x1b4, buf);
            send(buf, 0x1b4);
            break;
        }
        case 0x70000003: {
            int r = 0;
            switch (v.type()) {
            case 1:
                r = v.charValue();
                break;
            case 6:
                r = v.intValue();
                break;
            case 7:
                r = v.isTrue();
                break;
            case 4:
                r = v.shortValue();
                break;
            case 5:
                r = v.ushortValue();
                break;
            case 2:
                r = v.ucharValue();
                break;
            }
            if (r == 1)
                mAdapter.Close();
            break;
        }
    default:
        COutBase::notify(src, -1);
        break;
    }
}

void COutDeadReckoning::send(const void *data, unsigned short len)
{
    if (len == 0)
        return;
    CDrCmd c(1, 0);
    memcpy(c.data, data, len);
    c.len = len;
    mAdapter.dispatch(&c);
}

extern short drDisplacement __asm__("d_080997c8");
extern int drTimeDebug __asm__("d_080997c4");

class CDrFrame {
public:
    CDrFrame();
    virtual ~CDrFrame();
    unsigned short convert(unsigned short senTime, int sync) __asm__("FUN_08063f6c");
    unsigned short m4;
    int m8;
    int mC;
    short m10[32];
    unsigned short m50;
    short m52;
};

CDrFrame::CDrFrame()
{
    m4 = 0;
    m8 = 0;
    mC = 0;
    m50 = 0;
    m52 = 0;
    for (int i = 0; i < 32; i++)
        m10[i] = 0;
}

CDrFrame::~CDrFrame()
{
}

unsigned short CDrFrame::convert(unsigned short senTime, int sync)
{
    unsigned short raw = senTime;
    unsigned short now = COutDeadReckoning::now10();
    mC++;
    if (m8 == 0) {
        if (sync != 0) {
            m4 = now - senTime;
            m8 = 1;
            debugInfo("TimeOffset is %d Displacement is %d\n", m4, drDisplacement);
        }
    }
    if (senTime == 0xffff) {
        senTime = COutDeadReckoning::now10();
    } else {
        senTime = drDisplacement + m4 + senTime;
        if (sync != 0) {
            short diff = senTime - now;
            if (drTimeDebug != 0)
                debugInfo("tmr_sec100: %u SenTime: %u Offset: %u Diff: %d\n", now, raw, m4, diff);
            if ((unsigned short)(diff + 99) > 198) {
                m4 = now - raw;
                senTime = drDisplacement + now;
                for (int i = 0; i < 32; i++)
                    m10[i] = 0;
                m50 = 0;
                m52 = 0;
                debugInfo("TimeResynch is %d diff was %d\n", m4, diff);
            } else {
                m52 -= m10[m50];
                m10[m50] = diff;
                m52 += diff;
                m50 = (m50 + 1) & 31;
                if (m52 > 160) {
                    m4 -= 5;
                    debugInfo("Clock drift compensation: offset decreased. New offset is %d\n", m4);
                } else if (m52 < -640) {
                    m4 += 20;
                    debugInfo("Clock drift compensation: offset increased. New offset is %d\n", m4);
                }
            }
        }
    }
    return senTime;
}
