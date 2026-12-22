/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21SClimateConfigurationC1Ev=0x091443b8 _ZN21SClimateConfigurationD1Ev=0x091443ee */
#include "CHBTrace.h"

extern const CHBTraceInfo traceConfiguration __asm__("d_09cfdba4");
extern const char msgConfiguration[] __asm__("s_09669688");

int propByte(const void *element) __asm__("FUN_0809d03c");

struct SClimateConfiguration {
    SClimateConfiguration();
    ~SClimateConfiguration();
    int type;
    int numOfZones;
    int extDisplay;
};

class DSICarClimateListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void updateConfiguration(const SClimateConfiguration &configuration);
};

class CCarClimateModel;

char *acMasterRecord(CCarClimateModel *model) __asm__("FUN_091e43b4");

class CCarClimateBAPHandler {
public:
    void processConfiguration() __asm__("FUN_0884a2e0");
    const char *yesNoName(int value) __asm__("FUN_0884a2c0") __attribute__((const));

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
};

void CCarClimateBAPHandler::processConfiguration()
{
    CHBTrace trace(&traceConfiguration);
    char *record = acMasterRecord(m_model);
    SClimateConfiguration configuration;
    configuration.type = 0;
    configuration.numOfZones = (unsigned char)propByte(record + 0x220);
    configuration.extDisplay = (unsigned char)propByte(record + 0x298) != 0;
    trace.info(msgConfiguration, configuration.numOfZones, yesNoName(configuration.extDisplay));
    m_listener->updateConfiguration(configuration);
}
