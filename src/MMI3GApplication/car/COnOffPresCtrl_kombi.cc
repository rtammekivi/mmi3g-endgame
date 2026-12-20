/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tiKombiEvent __asm__("d_09d01c80");
extern const char sValid[] __asm__("s_096a7980");
extern const char sInvalid[] __asm__("s_096a7988");
extern const char sClockTime[] __asm__("s_096a7990");
extern const char sClockDate[] __asm__("s_096a79d8");
extern const char sKombiUnknownId[] __asm__("s_096a7a20");
extern const char sTimeLine[] __asm__("s_096a7a54");
extern const char sTime[] __asm__("s_096a7a88");

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
};

unsigned hbMktime(struct tm *t) __asm__("FUN_0804ad30");

struct SOnOffEvent {
    int pad[6];
    int type;
    unsigned id;
    const unsigned &getId() const { return id; }
};

struct SClockTime {
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    int extra;
    SClockTime &operator=(const SClockTime &o) __asm__("FUN_09154a98");
};

struct SClockDate {
    unsigned char year;
    unsigned char month;
    unsigned char day;
    SClockDate &operator=(const SClockDate &o) __asm__("FUN_091549e8");
};

struct SKombiStatus {
    char pad[0x8c];
    SClockDate date;
    SClockTime time;
    char pad2[0x1d0 - 0x98];
    int dateState;
    int timeState;
};

struct CKombiListener {
    int m_0[4];
};

struct CKombi;
void registerKombiAttribute(CKombi *k, unsigned id, CKombiListener *l) __asm__("FUN_091579a4");
void unregisterKombiAttribute(CKombi *k, unsigned id, CKombiListener *l) __asm__("FUN_091579b8");

struct CTimeService;
CTimeService *findTimeService(const char *name) __asm__("FUN_090503d0");
void setSystemTime(CTimeService *s, const struct tm *t, const int &mode) __asm__("FUN_09050498");

struct SPresCtrlRefs {
    int broker;
    char pad[36];
    SKombiStatus *kombi;
    CTimeService *timeService;
};

struct COnOffPresCtrlBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void clockChanged();
    char pad[1056 - 4];
};

struct SClockValid {
    int pad0;
    int timeExtra;
    int pad[2];
    int time;
    int date;
};

struct COnOffPresCtrl : COnOffPresCtrlBase, CKombiListener {
    char pad1[1148 - 1072];
    SPresCtrlRefs refs;
    char pad2[2028 - 1196];
    SClockDate date;
    SClockTime time;
    int clockActive;
    int timeValid;
    int dateValid;
    char pad3[2144 - 2052];
    struct tm clock;
    char pad4[2172 - 2168];
    SClockValid valid;
    void processCarKombiEvent(const SOnOffEvent *e) __asm__("FUN_088d8df8");
};

inline void registerKombi(COnOffPresCtrl *self, unsigned id)
{
    CKombiListener *l = self;
    registerKombiAttribute((CKombi *)self->refs.kombi, id, l);
}

inline void unregisterKombi(COnOffPresCtrl *self, unsigned id)
{
    CKombiListener *l = self;
    unregisterKombiAttribute((CKombi *)self->refs.kombi, id, l);
}

void COnOffPresCtrl::processCarKombiEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiKombiEvent);
    switch (e->id) {
    case 0xc0000003: {
        const SClockTime &src = refs.kombi->time;
        time = src;
        int ok = refs.kombi->timeState == 2;
        valid.time = ok;
        if (ok) {
            clock.tm_hour = src.hour;
            clock.tm_min = src.minute;
            clock.tm_sec = src.second;
            int extra = src.extra;
            timeValid = ok;
            valid.timeExtra = extra;
            if (clockActive)
                clockChanged();
        }
        t.info(sClockTime, valid.time ? sValid : sInvalid);
        break;
    }
    case 0xc0000002: {
        const SClockDate &src = refs.kombi->date;
        date = src;
        valid.date = refs.kombi->dateState == 2;
        if (valid.date) {
            clock.tm_year = src.year + 100;
            clock.tm_mon = src.month - 1;
            clock.tm_mday = src.day;
            dateValid = valid.time;
            if (clockActive)
                clockChanged();
        }
        t.info(sClockDate, valid.date ? sValid : sInvalid);
        break;
    }
    case 0xc0000016: {
        valid.date = 0;
        valid.time = 0;
        registerKombi(this, 0xc0000003);
        registerKombi(this, 0xc0000002);
        break;
    }
    default:
        t.error(sKombiUnknownId, e->getId());
        return;
    }
    if (valid.date && valid.time) {
        unsigned secs = hbMktime(&clock);
        t.info(sTimeLine, clock.tm_year, clock.tm_mon, clock.tm_mday, clock.tm_hour, clock.tm_min, clock.tm_sec, secs);
        if (!refs.timeService)
            refs.timeService = findTimeService(sTime);
        if (refs.timeService) {
            setSystemTime(refs.timeService, &clock, 2);
            unregisterKombi(this, 0xc0000003);
            unregisterKombi(this, 0xc0000002);
        }
    }
}
