/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops */
/* asmtree-syms: _ZN10CLogStreamC2EPvi=0x080624f4 _ZGVZN7CGpsLog8instanceEvE3log=0x0809b52c _ZZN7CGpsLog8instanceEvE3log=0x0809b534 */
#include <string.h>
#include "CGpsLog.h"

void *operator new(unsigned) throw();

extern "C" void bitsPut(CLogBits *b, unsigned v, int bits) __asm__("FUN_08080b4c");
extern "C" int streamReset(CLogStream *s, int mode) __asm__("FUN_08081b04");
extern "C" int streamFinish(CLogStream *s) __asm__("FUN_08081b2c");
extern "C" void multicorePrintf(int module, int level, const char *fmt, ...) __asm__("FUN_0806ee38");

class CLogBuffer : public CLogStream {
public:
    CLogBuffer() : CLogStream(mData, sizeof mData) {}

    char mData[0x200];
};
class CLogFile {
public:
    static CLogFile &instance() __asm__("FUN_08063518");
    int append(CLogStream *s) __asm__("FUN_08063590");
};
extern unsigned gpsLogMask __asm__("d_080994d0");

struct LogRec {
    unsigned time;
    unsigned char valid;
    unsigned char r5;
};

struct LogRec8 {
    unsigned time;
    unsigned char valid;
    unsigned char r5;
    unsigned short value;
};

struct LogRec8b {
    unsigned time;
    unsigned char valid;
    unsigned char r5;
    unsigned char value;
};

struct LogRec8c {
    unsigned time;
    unsigned char valid;
    unsigned char r5;
    signed char value;
};

struct LogRec12 {
    unsigned time;
    unsigned char valid;
    unsigned char r5;
    unsigned value;
};

struct LogRecS {
    unsigned time;
    unsigned char valid;
    unsigned char r5;
    unsigned short value;
    unsigned a;
    unsigned b;
    unsigned c;
};

struct LogTime {
    unsigned time;
    unsigned char valid;
    unsigned char r5;
    unsigned char hour;
    unsigned char min;
    unsigned char sec;
};

struct LogDate {
    unsigned time;
    unsigned char valid;
    unsigned char r5;
    unsigned short year;
    unsigned char month;
    unsigned char day;
};

struct LogSensor {
    unsigned char a;
    unsigned char b;
    unsigned short c;
};

struct LogSensors {
    unsigned time;
    LogSensor s[4];
};

struct LogFlash {
    unsigned state;
    unsigned short count;
};

CLogStream::CLogStream(void *buf, int size)
{
    mBuf = buf;
    mSize = size;
    mPos = 0;
    m24 = 0;
    streamReset(this, 0);
}

int CLogStream::put(unsigned v, int bits)
{
    bitsPut(&mBits, v, bits);
    int r = 0;
    if (mBits.mOk == 0)
        r = -0x1000;
    return r;
}

CGpsLog *CGpsLog::instance()
{
    static CGpsLog *log = new CGpsLog;

    return log;
}

int CGpsLog::putNmea(CLogStream *s, const CLogMsg *m)
{
    for (short i = 0; i < (short)m->len; i++)
        s->put(((const char *)m->data)[i], 8);
    return 0;
}

int CGpsLog::putUbx(CLogStream *s, const CLogMsg *m)
{
    short len;
    int k = 1;
    s->put(((const char *)m->data)[0], 8);
    s->put(((const char *)m->data)[k], 8);
    memcpy(&len, (const char *)m->data + 2, 2);
    s->put(len, 16);
    short off = 4;
    for (short i = off; i < (short)(len + off + 2); i++)
        s->put(((const char *)m->data)[i], 8);
    return 0;
}

int CGpsLog::putFlash(CLogStream *s, const CLogMsg *m)
{
    const LogFlash *r = (const LogFlash *)m->data;
    s->put(r->state, 32);
    s->put(r->count, 16);
    return 0;
}

int CGpsLog::putKind2(CLogStream *s, const CLogMsg *m)
{
    if (m->id == 1)
        putFlash(s, m);
    return 0;
}

int CGpsLog::putSensors(CLogStream *s, const CLogMsg *m)
{
    const LogSensors *r = (const LogSensors *)m->data;
    s->put(r->time, 32);
    s->put(r->s[0].a, 8);
    s->put(r->s[0].b, 8);
    s->put(r->s[0].c, 16);
    s->put(r->s[1].a, 8);
    s->put(r->s[1].b, 8);
    s->put(r->s[1].c, 16);
    s->put(r->s[2].a, 8);
    s->put(r->s[2].b, 8);
    s->put(r->s[2].c, 16);
    s->put(r->s[3].a, 8);
    s->put(r->s[3].b, 8);
    s->put(r->s[3].c, 16);
    return 0;
}

#define HEAD(T) \
    const T *r = (const T *)m->data; \
    s->put(r->time, 32); \
    s->put(r->valid, 8); \
    s->put(r->r5, 8);

int CGpsLog::putKind3b(CLogStream *s, const CLogMsg *m)
{
    HEAD(LogRec8b)
    s->put(r->value, 16);
    return 0;
}

int CGpsLog::putKind3c(CLogStream *s, const CLogMsg *m)
{
    HEAD(LogRecS)
    s->put(r->value, 16);
    s->put(r->a, 32);
    return 0;
}

int CGpsLog::putKind3d(CLogStream *s, const CLogMsg *m)
{
    HEAD(LogRec8c)
    s->put(r->value, 8);
    return 0;
}

int CGpsLog::putKind3e(CLogStream *s, const CLogMsg *m)
{
    HEAD(LogRecS)
    s->put(r->value, 16);
    s->put(r->a, 32);
    s->put(r->b, 32);
    s->put(r->c, 32);
    return 0;
}

int CGpsLog::putKind3(CLogStream *s, const CLogMsg *m)
{
    switch (m->id) {
    case 4:
        putSensors(s, m);
        break;
    case 5:
    case 6:
    case 7:
        putKind3b(s, m);
        break;
    case 8:
        putKind3c(s, m);
        break;
    case 10:
        putKind3d(s, m);
        break;
    case 11:
        putKind3e(s, m);
        break;
    }
    return 0;
}

#define REC12(fn) \
int CGpsLog::fn(CLogStream *s, const CLogMsg *m) \
{ \
    HEAD(LogRec12) \
    s->put(r->value, 32); \
    return 0; \
}

#define REC8(fn) \
int CGpsLog::fn(CLogStream *s, const CLogMsg *m) \
{ \
    HEAD(LogRec8) \
    s->put(r->value, 16); \
    return 0; \
}

#define REC8B(fn) \
int CGpsLog::fn(CLogStream *s, const CLogMsg *m) \
{ \
    HEAD(LogRec8b) \
    s->put(r->value, 8); \
    return 0; \
}

REC12(put80)
REC12(put81)
REC12(put82)
REC8(put83)
REC12(put84)

int CGpsLog::put85(CLogStream *s, const CLogMsg *m)
{
    HEAD(LogTime)
    s->put(r->hour, 8);
    s->put(r->min, 8);
    s->put(r->sec, 8);
    return 0;
}

int CGpsLog::put86(CLogStream *s, const CLogMsg *m)
{
    HEAD(LogDate)
    s->put(r->year, 16);
    s->put(r->month, 8);
    s->put(r->day, 8);
    return 0;
}

REC8B(put87)
REC8(put88)
REC8(put89)
REC8(put8a)
REC8B(put8b)
REC8B(put8c)
REC8(put8d)
REC8(put8e)
REC8(put8f)
REC8(put90)
REC8(put91)
REC8(put92)
REC8(put93)

int CGpsLog::put94(CLogStream *s, const CLogMsg *m)
{
    HEAD(LogRec)
    return 0;
}

int CGpsLog::putRaw(CLogStream *s, const CLogMsg *m)
{
    for (short i = 0; i < (short)m->len; i++)
        s->put(((const char *)m->data)[i], 8);
    return 0;
}

int CGpsLog::putHfs(CLogStream *s, const CLogMsg *m)
{
    switch (m->id) {
    case 0x80: put80(s, m); break;
    case 0x81: put81(s, m); break;
    case 0x82: put82(s, m); break;
    case 0x83: put83(s, m); break;
    case 0x84: put84(s, m); break;
    case 0x85: put85(s, m); break;
    case 0x86: put86(s, m); break;
    case 0x87: put87(s, m); break;
    case 0x88: put88(s, m); break;
    case 0x89: put89(s, m); break;
    case 0x8a: put8a(s, m); break;
    case 0x8b: put8b(s, m); break;
    case 0x8c: put8c(s, m); break;
    case 0x8d: put8d(s, m); break;
    case 0x8e: put8e(s, m); break;
    case 0x8f: put8f(s, m); break;
    case 0x90: put90(s, m); break;
    case 0x91: put91(s, m); break;
    case 0x92: put92(s, m); break;
    case 0x93: put93(s, m); break;
    case 0x94: put94(s, m); break;
    case 0x96:
        if ((gpsLogMask >> 9) & 1)
            putRaw(s, m);
        break;
    }
    return 0;
}

int CGpsLog::write(int kind, int id, int time, const void *buf, int n)
{
    CLogMsg msg;
    msg.kind = kind;
    msg.id = id;
    msg.time = time;
    msg.data = buf;
    msg.len = n;
    CLogBuffer s;
    streamReset(&s, 41);
    s.put(0, 7);
    s.put(msg.kind, 8);
    s.put(msg.id, 8);
    s.put(msg.time, 32);
    s.put(msg.len, 16);
    int r = -0x1000;
    if (buf != 0) {
        switch (msg.kind) {
        case 0:
            if (gpsLogMask >> 1 & 1)
                r = instance()->putUbx(&s, &msg);
            break;
        case 1:
            if (gpsLogMask >> 2 & 1)
                r = instance()->putNmea(&s, &msg);
            break;
        case 2:
            if (gpsLogMask >> 3 & 1)
                r = instance()->putKind2(&s, &msg);
            break;
        case 3:
            if (gpsLogMask >> 4 & 1)
                r = instance()->putKind3(&s, &msg);
            break;
        case 4:
            if (gpsLogMask >> 5 & 1)
                r = instance()->putNone(&s, &msg);
            break;
        case 5:
            if (gpsLogMask >> 6 & 1)
                r = instance()->putHfs(&s, &msg);
            break;
        case 6:
            if (gpsLogMask >> 7 & 1)
                r = instance()->putNone(&s, &msg);
            break;
        }
    } else {
        if (msg.kind == 7) {
            if (gpsLogMask >> 8 & 1)
                r = instance()->putNone(&s, &msg);
        } else {
            multicorePrintf(0x72, 2, "%s, timestamp %010lu: Tag %03i: Subtag %03i", "NDR PPD error!", msg.time,
                            msg.kind, msg.id);
            streamFinish(&s);
            return 0;
        }
    }
    if (r == 0) {
        r = streamFinish(&s);
        if (r == 0)
            CLogFile::instance().append(&s);
    }
    return r;
}
