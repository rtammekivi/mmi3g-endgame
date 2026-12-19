/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13SAuxTimerDataC1Ev=0x0914463a _ZN13SAuxTimerDataD1Ev=0x09144690 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAuxTimerStatus __asm__("d_09cfdb2c");
extern const char sAuxTimerOff[] __asm__("s_09669678");
extern const char sAuxTimer1[] __asm__("s_09669b84");
extern const char sAuxTimer2[] __asm__("s_09669b88");
extern const char sAuxTimer3[] __asm__("s_09669b8c");
extern const char sAuxTimerUnknown[] __asm__("s_09669a18");
extern const char sAuxTimerStatus[] __asm__("s_09669b90");
extern const char sAuxTimerStatusDefault[] __asm__("s_09669bb4");
extern const char sAuxTimerStatusPos[] __asm__("s_09669bf0");

int propByte(const void *element) __asm__("FUN_0809d03c");

struct SAuxTimerData {
    SAuxTimerData();
    ~SAuxTimerData();

    int hour;
    int minute;
    int day;
    int month;
    int year;
};

class DSICarClimateListener {
public:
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void updateAuxTimerState(const int &state);
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void updateAuxTimer1(const SAuxTimerData &timer);
    virtual void updateAuxTimer2(const SAuxTimerData &timer);
    virtual void updateAuxTimer3(const SAuxTimerData &timer);
};

class CCarClimateModel;

char *auxTimerRecord(CCarClimateModel *model) __asm__("FUN_091e43da");

class CCarClimateBAPHandler {
public:
    void processStatusAuxTimer(int pos) __asm__("FUN_0884b3bc");

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
};

static inline const char *auxTimerStateName(int state)
{
    if (state == 0)
        return sAuxTimerOff;
    if (state == 1)
        return sAuxTimer1;
    if (state == 2)
        return sAuxTimer2;
    if (state == 3)
        return sAuxTimer3;
    return sAuxTimerUnknown;
}

void CCarClimateBAPHandler::processStatusAuxTimer(int pos)
{
    CHBTrace trace(&traceAuxTimerStatus);
    int state = 0;
    SAuxTimerData timer;
    char *rec = auxTimerRecord(m_model);
    switch (pos) {
    case 8:
        switch (propByte(rec + 0x298)) {
        case 0:
            state = 0;
            break;
        case 1:
            state = 1;
            break;
        case 2:
            state = 2;
            break;
        case 3:
            state = 3;
            break;
        }
        trace.info(sAuxTimerStatus, auxTimerStateName(state));
        m_listener->updateAuxTimerState(state);
        break;
    case -1:
        switch (propByte(rec + 0x298)) {
        case 0:
            state = 0;
            break;
        case 1:
            state = 1;
            break;
        case 2:
            state = 2;
            break;
        case 3:
            state = 3;
            break;
        default:
            state = 0;
            trace.info(sAuxTimerStatusDefault);
            break;
        }
        trace.info(sAuxTimerStatusPos, pos, auxTimerStateName(state));
        m_listener->updateAuxTimerState(state);
        timer.hour = (unsigned char)propByte(rec + 0x2f8);
        timer.minute = (unsigned char)propByte(rec + 0x310);
        timer.day = (unsigned char)propByte(rec + 0x2e0);
        timer.month = (unsigned char)propByte(rec + 0x2c8);
        timer.year = (unsigned char)propByte(rec + 0x2b0);
        m_listener->updateAuxTimer1(timer);
        timer.hour = (unsigned char)propByte(rec + 0x388);
        timer.minute = (unsigned char)propByte(rec + 0x3a0);
        timer.day = (unsigned char)propByte(rec + 0x370);
        timer.month = (unsigned char)propByte(rec + 0x358);
        timer.year = (unsigned char)propByte(rec + 0x340);
        m_listener->updateAuxTimer2(timer);
        timer.hour = (unsigned char)propByte(rec + 0x418);
        timer.minute = (unsigned char)propByte(rec + 0x430);
        timer.day = (unsigned char)propByte(rec + 0x400);
        timer.month = (unsigned char)propByte(rec + 0x3e8);
        timer.year = (unsigned char)propByte(rec + 0x3d0);
        m_listener->updateAuxTimer3(timer);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        timer.hour = (unsigned char)propByte(rec + 0x2f8);
        timer.minute = (unsigned char)propByte(rec + 0x310);
        timer.day = (unsigned char)propByte(rec + 0x2e0);
        timer.month = (unsigned char)propByte(rec + 0x2c8);
        timer.year = (unsigned char)propByte(rec + 0x2b0);
        m_listener->updateAuxTimer1(timer);
        break;
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        timer.hour = (unsigned char)propByte(rec + 0x388);
        timer.minute = (unsigned char)propByte(rec + 0x3a0);
        timer.day = (unsigned char)propByte(rec + 0x370);
        timer.month = (unsigned char)propByte(rec + 0x358);
        timer.year = (unsigned char)propByte(rec + 0x340);
        m_listener->updateAuxTimer2(timer);
        break;
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        timer.hour = (unsigned char)propByte(rec + 0x418);
        timer.minute = (unsigned char)propByte(rec + 0x430);
        timer.day = (unsigned char)propByte(rec + 0x400);
        timer.month = (unsigned char)propByte(rec + 0x3e8);
        timer.year = (unsigned char)propByte(rec + 0x3d0);
        m_listener->updateAuxTimer3(timer);
        break;
    }
}
