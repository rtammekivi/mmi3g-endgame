/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fweb */
/* asmtree-syms: _ZN14CSensorPhalanxC2Ev=0x08071dbc _ZN14CSensorPhalanxD2Ev=0x0806f518 _ZTV9CSenProxy=0x0809101c _ZN9CSenProxyC2Ev=0x08065380 _ZN9CSenProxyD2Ev=0x080653a4 _ZN9CSenProxyD1Ev=0x080653c4 _ZN9CSenProxyD0Ev=0x080653e4 _ZTV10CDrAdapter=0x08090f98 _ZN10CDrAdapterC1Ev=0x08065f3c _ZN10CDrAdapterD1Ev=0x08065410 _ZN10CDrAdapterD0Ev=0x08065430 _ZN11CDrLogCodecC1Ei=0x080650cc _ZN6CValueC1ERKS_=0x08047778 _ZN6CValueC1Ei=0x080484b4 _ZN6CValueC1EjPKvi=0x08048894 _ZN6CValueD1Ev=0x08046a20 */
#include <stdarg.h>
#include <string.h>
#include "GpsNormalizer.h"
#include "CContainer.h"

struct SenPair {
    int a;
    int b;
};

struct SenVec {
    float x;
    float y;
    float z;
};

struct SenOdo {
    void Reset() __asm__("FUN_08064d38");
    short m0;
    short m2[3];
    short m8;
    short ma;
    int mc;
    short m10;
    short m12;
    float f0;
    float f1;
    float f2;
    float f3;
    float f4;
    float f5;
    float f6;
    float f7;
    float f8;
    float f9;
    float f10;
    float f11;
    float f12;
};

void SenOdo::Reset()
{
    m0 = 0;
    m8 = 0;
    ma = 0;
    mc = 0;
    m10 = 0;
    f0 = 0.0f;
    f1 = 0.0f;
    f2 = 0.0f;
    f3 = 0.0f;
    f4 = 0.0f;
    f5 = 0.0f;
    f6 = 0.0f;
    f7 = 0.0f;
    f8 = 0.0f;
    f9 = 0.0f;
    f10 = 0.0f;
    f11 = 0.0f;
    f12 = 0.0f;
}

struct CDrCmd {
    CDrCmd() {}
    CDrCmd(int t, unsigned short i0) { type = t; id = i0; len = 0; }
    int type;
    unsigned short id;
    unsigned short len;
    union {
        int i;
        char data[0x1b4];
    };
};

struct SenCmd {
    int type;
    union {
        int i;
        short s;
        SenPair pair;
        SenVec vec;
        SenOdo odo;
        GpsData gps;
    };
};

class CSensorPhalanx {
public:
    CSensorPhalanx();
    virtual int Command(int c) __asm__("FUN_08064e2c");
    virtual void v1() __asm__("FUN_080707b0");
    virtual void v2() __asm__("FUN_080713b8");
    virtual ~CSensorPhalanx();
    virtual unsigned Now() = 0;
    virtual void Load(char *p, int *n) = 0;
    virtual void Save(const char *p, int n) = 0;
    virtual void GetBuffer(char **p, int *n) = 0;
    virtual void v9() __asm__("FUN_08064d98");
    virtual void Log(int kind, const char *fmt, va_list ap) __asm__("FUN_08064da6");
    virtual void v11() __asm__("FUN_08064db4");
    virtual void v12() __asm__("FUN_08064dc2");
    virtual void v13(int *p) __asm__("FUN_08064dd0");
    virtual void SetX(int v);
    virtual void SetOdo(const SenOdo *o);
    virtual void SetGps(const GpsData *g);
    virtual void SetDirection(int a, int b);
    virtual void SetVec(float x, float y, float z);
    virtual void v19() __asm__("FUN_08064de2");
    virtual int v20() __asm__("FUN_08064df0");
    virtual void v21() __asm__("FUN_08064e00");
    virtual void v22() __asm__("FUN_08064e0e");
    virtual void v23() __asm__("FUN_08064e1c");
    virtual void Set24(int v);
    virtual void Set25(int v);
    virtual void Set26(short v);
    virtual void Do27();
    virtual void Do28();
    virtual void v29() __asm__("FUN_08072aac");

    int Command(int c, int arg) __asm__("FUN_0807081c");
    void Finish(int how) __asm__("FUN_08070948");
    void LoadState() __asm__("FUN_0807062c");
    int ResetSensors(int a, int b) __asm__("FUN_08072850");
    const char *Execute(const char *cmd, const char *arg) __asm__("FUN_08073184");
    void Trace(int level, const char *fmt, ...) __asm__("FUN_08064e44");
};

void CSensorPhalanx::Trace(int level, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    Log(level, fmt, ap);
    va_end(ap);
}

int CSensorPhalanx::Command(int c)
{
    return Command(c, 0);
}

void CSensorPhalanx::v9()
{
}

void CSensorPhalanx::Log(int kind, const char *fmt, va_list ap)
{
}

void CSensorPhalanx::v11()
{
}

void CSensorPhalanx::v12()
{
}

void CSensorPhalanx::v13(int *p)
{
    *p = 0;
}

void CSensorPhalanx::v19()
{
}

int CSensorPhalanx::v20()
{
    return 0;
}

void CSensorPhalanx::v21()
{
}

void CSensorPhalanx::v22()
{
}

void CSensorPhalanx::v23()
{
}

class CSenProxy : public CSensorPhalanx {
public:
    CSenProxy();
    virtual ~CSenProxy();
    virtual void SetX(int v) __asm__("FUN_08064f60");
    virtual void SetOdo(const SenOdo *o) __asm__("FUN_08064ee8");
    virtual void SetGps(const GpsData *g) __asm__("FUN_08064f24");
    virtual void SetDirection(int a, int b) __asm__("FUN_08064f88");
    virtual void SetVec(float x, float y, float z) __asm__("FUN_08064fc4");
    virtual void Set24(int v) __asm__("FUN_08065004");
    virtual void Set25(int v) __asm__("FUN_0806502c");
    virtual void Set26(short v) __asm__("FUN_08065054");
    virtual void Do27() __asm__("FUN_08065080");
    virtual void Do28() __asm__("FUN_080650a6");
    virtual void Send(SenCmd *c) = 0;
    void SetDebugLevel(int level) __asm__("FUN_08064eb0");

    char m004[0x1054 - 4];
    short mDebugLevel;
};

void senTrace(void *t, int level, const char *fmt, ...) __asm__("FUN_08064e44");

CSenProxy::CSenProxy()
{
}

CSenProxy::~CSenProxy()
{
}

void CSenProxy::SetDebugLevel(int level)
{
    if (mDebugLevel == level)
        return;
    mDebugLevel = level;
    senTrace(this, 2, "neuer SEN debuglevel=%d", (short)level);
}

void CSenProxy::SetOdo(const SenOdo *o)
{
    SenCmd c;
    c.type = 1;
    c.odo = *o;
    Send(&c);
}

void CSenProxy::SetGps(const GpsData *g)
{
    SenCmd c;
    c.type = 2;
    c.gps = *g;
    Send(&c);
}

void CSenProxy::SetX(int v)
{
    SenCmd c;
    c.type = 3;
    c.i = v;
    Send(&c);
}

void CSenProxy::SetDirection(int a, int b)
{
    SenCmd c;
    SenPair p;
    p.a = a;
    p.b = b;
    c.type = 4;
    c.pair = p;
    Send(&c);
}

void CSenProxy::SetVec(float x, float y, float z)
{
    SenVec v;
    v.x = x;
    v.y = y;
    v.z = z;
    SenCmd c;
    c.type = 5;
    c.vec = v;
    Send(&c);
}

void CSenProxy::Set24(int v)
{
    SenCmd c;
    c.type = 6;
    c.i = v;
    Send(&c);
}

void CSenProxy::Set25(int v)
{
    SenCmd c;
    c.type = 7;
    c.i = v;
    Send(&c);
}

void CSenProxy::Set26(short v)
{
    SenCmd c;
    c.type = 9;
    c.s = v;
    Send(&c);
}

void CSenProxy::Do27()
{
    SenCmd c;
    c.type = 8;
    Send(&c);
}

void CSenProxy::Do28()
{
    SenCmd c;
    c.type = 10;
    Send(&c);
}

template <class T> struct Zeroed {
    Zeroed() { memset(this, 0, sizeof *this); }
    T d;
};

struct BitWriter {
    char *buf;
    int pos;
    int size;
    int ok;
    int acc;
    int nbits;
};

void bitWriterInit(BitWriter *w, char *buf, int size) __asm__("FUN_08080b18");
void bitPut(BitWriter *w, int v, int n) __asm__("FUN_08080b4c");
char *bitFinish(BitWriter *w) __asm__("FUN_08080bf8");
char *rleEncode(char *s) __asm__("FUN_08080d54");

class CDrLogCodec {
public:
    CDrLogCodec(int period);
    void Begin(unsigned id, char *buf, int size) __asm__("FUN_08067250");
    int Finish() __asm__("FUN_080672cc");

    char *mOut;
    int mSize;
    BitWriter mBits;
    Zeroed<char[0x200]> mPrev;
    int mPrevLen;
    int mCount;
    int mPeriod;
    int mStart;
};

CDrLogCodec::CDrLogCodec(int period)
    : mOut(0), mSize(0), mBits(), mPrev(), mPrevLen(0), mCount(0), mPeriod(period & 0x7f), mStart(0)
{
}

struct SenRec {
    unsigned short a0;
    int a4;
    short a8;
    short aa;
    int ac;
    short b0;
    union {
        int b4;
        float fb4;
    };
    union {
        int c[8];
        float fc[8];
    };
    union {
        int d38;
        float fd38;
    };
    union {
        int d3c;
        float fd3c;
    };
    int d40;
    int d44;
};

struct CDrLog {
    CDrLog(int ch) : m0(0), m4(0), mCodec(ch) {}
    unsigned short crc16(const unsigned char *p, int n) __asm__("FUN_08065128");
    int Encode(const SenRec *r, char *buf, int size) __asm__("FUN_08065180");
    int m0;
    int m4;
    CDrLogCodec mCodec;
};

unsigned short CDrLog::crc16(const unsigned char *p, int n)
{
    unsigned short crc = 0;
    if (p != 0) {
        int k = n;
        while (k-- != 0) {
            crc ^= *p++ << 8;
            for (int i = 0; i < 8; i++) {
                if ((short)crc < 0)
                    crc = (crc << 1) ^ 0x1021;
                else
                    crc <<= 1;
            }
        }
    }
    return crc;
}

unsigned getTimeMs() __asm__("FUN_0804379c");

class CDrAdapter : public CSenProxy {
public:
    CDrAdapter();
    virtual ~CDrAdapter();
    virtual unsigned Now() __asm__("FUN_08065354");
    virtual void Load(char *p, int *n) __asm__("FUN_08065c2c");
    virtual void Save(const char *p, int n) __asm__("FUN_08065b88");
    virtual void GetBuffer(char **p, int *n) __asm__("FUN_08065b4c");
    virtual void v9() __asm__("FUN_08065b3c");
    virtual void Log(int kind, const char *fmt, va_list ap) __asm__("FUN_08065acc");
    virtual void v11() __asm__("FUN_08065336");
    virtual void v12() __asm__("FUN_08065344");
    virtual void v13(int *p) __asm__("FUN_08065324");
    virtual int v20() __asm__("FUN_08065314");
    void SetMapFeedback(int on) __asm__("FUN_08065cec");
    void Close() __asm__("FUN_08065b68");
    void dispatch(CDrCmd *c) __asm__("FUN_080636fc");
    virtual void Send(SenCmd *c) __asm__("FUN_08065a74");
    void LogOdo(const SenRec *r) __asm__("FUN_080654f8");
    void SetGpsData(GpsData *g) __asm__("FUN_0806545c");
    virtual void v29() __asm__("FUN_080671c4");
    void Init() __asm__("FUN_08066588");
    void RegisterCommands() __asm__("FUN_08065e84");

    char m1056[0x10cc - 0x1056];
    short m10cc;
    int m10d0;
    Zeroed<SenOdo> mOdo;
    Zeroed<GpsData> mGps;
    int m12cc;
    int m12d0;
    int m12d4;
    int mMapFeedback;
    CDrLog mLog;
};

static char drBuffer[2000] __asm__("d_0809b550");

CDrAdapter::CDrAdapter()
    : m10cc(0), m10d0(0), mOdo(), mGps(), m12cc(0), m12d0(0), m12d4(0), mMapFeedback(0), mLog(10)
{
    RegisterCommands();
}

CDrAdapter::~CDrAdapter()
{
}

unsigned CDrAdapter::Now()
{
    return getTimeMs() / 10;
}

void CDrAdapter::GetBuffer(char **p, int *n)
{
    *p = drBuffer;
    *n = 2000;
}

void CDrAdapter::v9()
{
}

int multicoreActive() __asm__("FUN_0806d7ac");
void multicoreOutput(int module, int kind, const char *fmt, va_list ap) __asm__("FUN_0806edf4");

void CDrAdapter::v11()
{
}

void CDrAdapter::v12()
{
}

void CDrAdapter::v13(int *p)
{
    *p = 0;
}

int CDrAdapter::v20()
{
    return 0;
}

void CDrAdapter::SetMapFeedback(int on)
{
    if (on == 0)
        mMapFeedback = on;
    else if (on == 1)
        mMapFeedback = on;
}

void aclineClose() __asm__("FUN_0806e200");

void CDrAdapter::Close()
{
    Finish(1);
    aclineClose();
}

CContainer *rootObject() __asm__("FUN_08048abc");
void traceOut(int module, int kind, const char *fmt, ...) __asm__("FUN_0806ee38");
int getTraceLevel(int module) __asm__("FUN_0806d7c4");

void gpsReset(const char *why) __asm__("FUN_08065d18");
void gpsReset(const char *why)
{
    rootObject()->member(0x200f9)->update(CValue(0), 0x200f9);
    traceOut(50, 2, "GPS Reset %s", why);
}

void sendDataToGps(const char *data, int len) __asm__("FUN_08065d90");
void sendDataToGps(const char *data, int len)
{
    if ((len < 1 || data == 0) != 0) {
        traceOut(50, 1, "Sensors_SendDataToGps IGNORED len = %d, data = %p", len, data);
        return;
    }
    CIOSObject *o = rootObject()->member(0x200f8);
    CValue v(len, data, 0);
    o->update(v, 0x200f8);
    if (getTraceLevel(50) > 1) {
        char buf[20];
        int n = len;
        if (n > 19)
            n = 19;
        memcpy(buf, data, n);
        buf[n] = 0;
        traceOut(50, 2, "Sensors_SendDataToGps len = %d, data = %s", len, buf);
    }
}

int rootInt(int def) __asm__("FUN_0806713c");
int rootInt(int def)
{
    CValue v(rootObject()->member(0x205dc)->value(-1));
    if (v.type() == 3)
        return v.boolValue();
    return def;
}

void setGpsTx(void (*f)(const char *data, int len)) __asm__("FUN_0807d518");
void setGpsReset(void (*f)(const char *why)) __asm__("FUN_0807d530");

void CDrAdapter::v29()
{
    memset(&mGps, 0, sizeof mGps);
    mOdo.d.Reset();
    SetDebugLevel(2);
    mMapFeedback = rootInt(mMapFeedback);
    Init();
    CSensorPhalanx::v29();
    setGpsTx(sendDataToGps);
    setGpsReset(gpsReset);
}

static CDrAdapter *gSensor __asm__("d_080997cc");
extern unsigned short gResetId __asm__("d_080997ca");
extern int gMapFeedbackOff __asm__("d_08099570");
void aclineRegister(const char *name, int (*f)(const char *, const char *), const char *help) __asm__("FUN_0806d4a4");

int cmdSensorReset(const char *arg, const char *arg2) __asm__("FUN_08065fcc");
int cmdSensorReset(const char *arg, const char *arg2)
{
    if (gSensor != 0) {
        CIOSObject *o = rootObject()->member(0x7c000003);
        o->lock(-1);
        traceOut(48, 2, "SEKRES_aclineCmd : %s", arg ? arg : "?");
        gSensor->ResetSensors(0, 0);
        o->unlock();
    } else {
        traceOut(48, 2, "SEKRES command ignored NULL SensorAdapter ptr");
    }
    return 0;
}

int cmdKalmanReset(const char *arg, const char *arg2) __asm__("FUN_08066078");
int cmdKalmanReset(const char *arg, const char *arg2)
{
    if (gSensor != 0) {
        CIOSObject *o = rootObject()->member(0x7c000003);
        o->lock(-1);
        traceOut(48, 2, "SEKR_aclineCmd : %s", arg ? arg : "?");
        CDrCmd c(2, gResetId);
        gSensor->dispatch(&c);
        o->unlock();
    } else {
        traceOut(48, 2, "SEKR command ignored NULL SensorAdapter ptr");
    }
    return 0;
}

int cmdMismatch(const char *arg, const char *arg2) __asm__("FUN_08066148");
int cmdMismatch(const char *arg, const char *arg2)
{
    if (gSensor != 0) {
        CIOSObject *o = rootObject()->member(0x7c000003);
        o->lock(-1);
        traceOut(48, 2, "SEMISS_aclineCmd : %s", arg ? arg : "?");
        CDrCmd c(3, gResetId);
        c.i = 0;
        gSensor->dispatch(&c);
        o->unlock();
    } else {
        traceOut(48, 2, "SEMISS command ignored NULL SensorAdapter ptr");
    }
    return 0;
}
int cmdSensor(const char *arg, const char *arg2) __asm__("FUN_0806621c");
int cmdSensor(const char *arg, const char *arg2)
{
    if (gSensor != 0) {
        CIOSObject *o = rootObject()->member(0x7c000003);
        o->lock(-1);
        traceOut(48, 2, "SE_aclineCmd : %s", arg ? arg : "?");
        const char *r = gSensor->Execute(arg, arg2);
        traceOut(48, 2, "SE result : %s", r ? r : "?");
        o->unlock();
    } else {
        traceOut(48, 2, "SE... command ignored NULL SensorAdapter ptr");
    }
    return 0;
}

int cmdDrSave(const char *arg, const char *arg2) __asm__("FUN_08066300");
int cmdDrSave(const char *arg, const char *arg2)
{
    if (gSensor != 0) {
        CIOSObject *o = rootObject()->member(0x7c000003);
        o->lock(-1);
        traceOut(48, 2, "DRSAVE_aclineCmd : %s", arg ? arg : "?");
        gSensor->Finish(1);
        o->unlock();
    } else {
        traceOut(48, 2, "DRSAVE command ignored NULL SensorAdapter ptr");
    }
    return 0;
}

int cmdDrLoad(const char *arg, const char *arg2) __asm__("FUN_080663a8");
int cmdDrLoad(const char *arg, const char *arg2)
{
    if (gSensor != 0) {
        CIOSObject *o = rootObject()->member(0x7c000003);
        o->lock(-1);
        traceOut(48, 2, "DRLOAD_aclineCmd : %s", arg ? arg : "?");
        gSensor->LoadState();
        o->unlock();
    } else {
        traceOut(48, 2, "DRLOAD command ignored NULL SensorAdapter ptr");
    }
    return 0;
}

int cmdMapFeedback(const char *arg, const char *arg2) __asm__("FUN_08066450");
int cmdMapFeedback(const char *arg, const char *arg2)
{
    if (gSensor != 0) {
        CIOSObject *o = rootObject()->member(0x7c000003);
        o->lock(-1);
        traceOut(48, 2, "MAPF_aclineCmd : %s", arg ? arg : "?");
        const char *p = arg + 4;
        while (*p == ' ')
            p++;
        switch (*p) {
        case '0':
            gMapFeedbackOff = 1;
            break;
        case 0:
        case '\n':
        case '\r':
            break;
        default:
            traceOut(48, 2, "Unexpected parameter to MAPF command %s - ", p);
            break;
        case '1':
            gMapFeedbackOff = 0;
            break;
        }
        traceOut(48, 2, "Map Matching Feedback is %s", gMapFeedbackOff ? "DISABLED" : "ENABLED");
        o->unlock();
    } else {
        traceOut(48, 2, "MAPF command ignored NULL SensorAdapter ptr");
    }
    return 0;
}

void CDrAdapter::RegisterCommands()
{
    gSensor = this;
    aclineRegister("SEKRES", cmdSensorReset, "SEnsor RESet");
    aclineRegister("SEKR", cmdKalmanReset, "SEnsor Kalman RESet");
    aclineRegister("SEKMISS", cmdMismatch, "SEnsor map mismatch reflection");
    aclineRegister("SE", cmdSensor, "SEnsoric commands");
    aclineRegister("DR-SAVE", cmdDrSave, "Save DR Callibration & position");
    aclineRegister("DR-LOAD", cmdDrLoad, "Load DR Callibration & position");
    aclineRegister("MAPF", cmdMapFeedback, "Map Feedback on/off/display (1/0/ )");
}

void CDrAdapter::SetGpsData(GpsData *g)
{
    mGps.d = *g;
    m12d4 = 1;
    CValue v(sizeof(GpsData), &mGps.d, 0);
    rootObject()->member(0x205c5)->update(v, -1);
    rootObject()->member(0x205c5)->notifyListeners();
}

void CDrAdapter::Send(SenCmd *c)
{
    switch (c->type) {
    case 1:
        LogOdo((const SenRec *)&c->odo);
        break;
    case 2:
        SetGpsData(&c->gps);
        break;
    case 3:
        m10d0 = c->i;
        break;
    case 4:
        return;
    case 5:
        return;
    case 6:
        return;
    case 7:
        return;
    case 8:
        return;
    case 9:
        return;
    case 10:
        return;
    }
}

void CDrAdapter::Log(int kind, const char *fmt, va_list ap)
{
    if (!multicoreActive())
        return;
    switch (kind) {
    case 0:
        multicoreOutput(97, 1, fmt, ap);
        break;
    case 1:
        multicoreOutput(50, 1, fmt, ap);
        break;
    case 2:
    case 3:
        multicoreOutput(50, 2, fmt, ap);
        break;
    case 4:
        multicoreOutput(50, 1, fmt, ap);
        break;
    case 5:
        multicoreOutput(50, 1, fmt, ap);
        break;
    case 6:
        multicoreOutput(50, 2, fmt, ap);
        break;
    }
}

extern unsigned gLastLog __asm__("d_080997d0");

struct DrRaw {
    int lat;
    int lon;
    int head;
    float b4;
    int c7;
    int ac;
    int aa;
    int a8;
    int a4;
    int a0;
    float c[7];
};

void CDrAdapter::LogOdo(const SenRec *r)
{
    int prev = mOdo.d.mc;
    unsigned now = getTimeMs();
    char buf[0x200];
    if (mLog.Encode(r, buf, 0x200))
        traceOut(50, 2, "%s", buf);
    if (mMapFeedback == 0 || now - gLastLog > 2000 || m12d4 != 0) {
        GpsData *g = &mGps.d;
        gLastLog = now;
        m12d4 = 0;

        traceOut(50, 2, "POS DR  %10.10u %11.11u %5.5u %5.5u %u\n", (unsigned)(r->fd38 * 100000.0f),
                 (unsigned)(r->fd3c * 100000.0f), r->b0, (int)(r->fc[7] + 0.5f), prev);
        traceOut(50, 2, "POS GPS %10.10u %11.11u %5.5u %5.5u\n", g->m_x30 / 10, g->m_x34 / 10,
                 (short)(g->m_x48 / 10), g->m_x40 / 100);
        unsigned long a[11];
        int idx = 0;
        a[idx] = (int)(r->fd38 * 100000.0f);
        a[1] = (int)(r->fd3c * 100000.0f);
        int h = 90 - r->b0;
        if (h < 0)
            h += 360;
        a[2] = h * 100;
        a[3] = (int)(r->fc[7] + 0.5);
        a[4] = r->ac;
        a[5] = r->aa;
        a[6] = r->a0;
        a[7] = g->m_x30 / 10;
        a[8] = g->m_x34 / 10;
        a[9] = g->m_x48 * 10;
        a[10] = rootObject()->member(0x200ae)->value(-1).intValue();
        CValue v(sizeof a, a, 0);
        rootObject()->member(0x2028a)->update(v, -1);
        traceOut(50, 2, "DR %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", a[0], a[1], a[2], a[3], a[4], a[5],
                 a[6], a[7], a[8], a[9], a[10]);
        DrRaw s;
        s.lat = (int)(r->fd38 * 100000.0f);
        s.lon = (int)(r->fd3c * 100000.0f);
        s.head = r->b0 * 100;
        s.b4 = r->fb4;
        s.c7 = (int)(r->fc[7] + 0.5);
        s.ac = r->ac;
        s.aa = r->aa;
        s.a8 = r->a8;
        s.a4 = r->a4;
        s.a0 = r->a0;
        s.c[0] = r->fc[0];
        s.c[1] = r->fc[1];
        s.c[2] = r->fc[2];
        s.c[3] = r->fc[3];
        s.c[4] = r->fc[4];
        s.c[5] = r->fc[5];
        s.c[6] = r->fc[6];
        gResetId = r->a0;
        CValue raw(sizeof s, &s, 0);
        rootObject()->member(0x20317)->update(v, -1);
        rootObject()->member(0x2028a)->notifyListeners();
        rootObject()->member(0x20317)->notifyListeners();
    }
    mOdo.d = *(const SenOdo *)r;
    CValue v(sizeof(SenOdo), &mOdo.d, 0);
    rootObject()->member(0x205c4)->update(v, -1);
    rootObject()->member(0x205c4)->notifyListeners();
}
