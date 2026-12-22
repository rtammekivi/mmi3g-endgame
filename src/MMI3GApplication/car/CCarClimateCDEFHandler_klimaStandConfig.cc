/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16SAuxCapabilitiesC1Ev=0x09144570 _ZN16SAuxCapabilitiesD1Ev=0x091445d4 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceKlimaStandConfig __asm__("d_09cfd9d8");
extern const char sKlimaStandConfig[] __asm__("s_09667fc8");
extern const char sAuxHeater[] __asm__("s_09667ffc");
extern const char sAuxVentilation[] __asm__("s_09668048");
extern const char sOperationTime[] __asm__("s_09668094");
extern const char sTimer[] __asm__("s_096680e0");
extern const char sZuheizer[] __asm__("s_0966812c");
extern const char sQuickheater[] __asm__("s_0966817c");

int propValue(const void *element) __asm__("FUN_0809e6ec");
char *resolveKlimaStandConfig(int handle) __asm__("FUN_091f3692");

struct SAuxCapabilities {
    SAuxCapabilities();
    ~SAuxCapabilities();

    int auxHeater;
    int auxVentilation;
    int operationTime;
    int timer;
    int m_16;
    int m_20;
    int quickheater;
};

struct SClimateCapabilities {
    int m_0[24];
    int zuheizer;
};

class DSICarClimateListener {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void updateAuxCapabilities(const SAuxCapabilities &capabilities);

    void setAttributeValid(unsigned id) __asm__("FUN_09145a24");

    int m_4[29];
    SClimateCapabilities m_capabilities;
};

class CCarClimateCDEFHandler {
public:
    void processStatusKlimaStandConfig(int error) __asm__("FUN_08844d1c");

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    char m_pad20[32];
    int m_handle;
    char m_pad56[36];
    int m_klimaStandConfigReceived;
};

void CCarClimateCDEFHandler::processStatusKlimaStandConfig(int error)
{
    CHBTrace trace(&traceKlimaStandConfig);
    trace.info(sKlimaStandConfig, error);
    if (error == 0) {
        m_klimaStandConfigReceived = 1;
        if (m_listener != 0) {
            char *config = resolveKlimaStandConfig(m_handle);
            SAuxCapabilities capabilities;
            SClimateCapabilities *climate = &m_listener->m_capabilities;
            capabilities.auxHeater = propValue(config + 0x1a8) == 0 ? 0 : 2;
            capabilities.auxVentilation = propValue(config + 0x1bc) == 0 ? 0 : 2;
            capabilities.operationTime = propValue(config + 0x1d0) == 0 ? 0 : 2;
            capabilities.timer = propValue(config + 0x1e4) == 0 ? 0 : 2;
            capabilities.quickheater = 0;
            m_listener->updateAuxCapabilities(capabilities);
            if (climate->zuheizer != (propValue(config + 0x20c) == 0 ? 0 : 2)) {
                climate->zuheizer = propValue(config + 0x20c) == 0 ? 0 : 2;
                m_listener->setAttributeValid(0xc0000004);
            }
            trace.info(sAuxHeater, capabilities.auxHeater);
            trace.info(sAuxVentilation, capabilities.auxVentilation);
            trace.info(sOperationTime, capabilities.operationTime);
            trace.info(sTimer, capabilities.timer);
            trace.info(sZuheizer, climate->zuheizer);
            trace.info(sQuickheater, capabilities.quickheater);
        }
    }
}
