/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAirDistributionLeft __asm__("d_09cfdb80");
extern const char msgAirDistributionLeft[] __asm__("s_09669a84");
extern const CHBTraceInfo traceAirDistributionRight __asm__("d_09cfdb74");
extern const char msgAirDistributionRight[] __asm__("s_09669a60");

int propByte(const void *element) __asm__("FUN_0809d03c");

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
    virtual void updateAirDistributionLeft(const int &distribution);
    virtual void updateAirDistributionRight(const int &distribution);

    char m_pad4[0x100 - 4];
    int m_airDistributionLeft;
    int m_airDistributionRight;
};

class CCarClimateModel;

char *acMasterRecord(CCarClimateModel *model) __asm__("FUN_091e43b4");

class CCarClimateBAPHandler {
public:
    void processAirDistributionLeft() __asm__("FUN_0884afb8");
    void processAirDistributionRight() __asm__("FUN_0884aec8");
    int airDistribution(int up, int middle, int down) __asm__("FUN_0884ae14") __attribute__((const));
    const char *airDistributionName(int distribution) __asm__("FUN_0884ae50");

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
};

void CCarClimateBAPHandler::processAirDistributionLeft()
{
    CHBTrace trace(&traceAirDistributionLeft);
    char *record = acMasterRecord(m_model);
    unsigned char up = propByte(record + 0x4c0);
    unsigned char middle = propByte(record + 0x4d8);
    unsigned char down = propByte(record + 0x4f0);
    if (~propByte(record + 0x508) & 1)
        m_listener->updateAirDistributionLeft(airDistribution(up, middle, down));
    else
        m_listener->updateAirDistributionLeft(airDistribution(0, 0, 0));
    trace.info(msgAirDistributionLeft, airDistributionName(m_listener->m_airDistributionLeft));
}

void CCarClimateBAPHandler::processAirDistributionRight()
{
    CHBTrace trace(&traceAirDistributionRight);
    char *record = acMasterRecord(m_model);
    unsigned char up = propByte(record + 0x5b0);
    unsigned char middle = propByte(record + 0x5c8);
    unsigned char down = propByte(record + 0x5e0);
    if (~propByte(record + 0x5f8) & 1)
        m_listener->updateAirDistributionRight(airDistribution(up, middle, down));
    else
        m_listener->updateAirDistributionRight(airDistribution(0, 0, 0));
    trace.info(msgAirDistributionRight, airDistributionName(m_listener->m_airDistributionRight));
}
