/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVierCLConfig __asm__("d_09cff21c");
extern const char s_0967e6c8[];
extern const char s_0967e6d8[];
extern const char s_0967e6ec[];

int propInt(const void *element) __asm__("FUN_0809e6ec");

class CCarSuspensionControlModel {
public:
    char *vierCLConfig() __asm__("FUN_091f375a");
};

struct AirSuspensionCapabilities {
    int value[15];
};

class CCarSuspensionControlService {
public:
    void setAttributeValid(int attribute) __asm__("FUN_09163cc4");

    char m_pad0[200];
    AirSuspensionCapabilities m_capabilities;
};

class CCarSuspensionControlCDEFHandler {
public:
    void processStatusVierCLConfig(int error) __asm__("FUN_088763e0");

    char m_pad0[16];
    CCarSuspensionControlService *m_service;
    char m_pad20[4];
    CCarSuspensionControlModel *m_model;
    char m_pad28[4];
    int m_vierCLConfigReceived;
};

void CCarSuspensionControlCDEFHandler::processStatusVierCLConfig(int error)
{
    CHBTrace trace(&traceVierCLConfig);
    if (error == 0) {
        m_vierCLConfigReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->vierCLConfig();
            AirSuspensionCapabilities *caps = &m_service->m_capabilities;
            caps->value[3] = propInt(rec + 0x1bc) ? 2 : 0;
            if (propInt(rec + 0x234) == 1) {
                caps->value[1] = 2;
                trace.info(s_0967e6c8);
            } else if (propInt(rec + 0x220) == 1) {
                caps->value[1] = 1;
                trace.info(s_0967e6d8);
            } else {
                caps->value[1] = 0;
                trace.info(s_0967e6ec);
            }
            caps->value[0] = 0;
            caps->value[11] = propInt(rec + 0x1f8) ? 2 : 1;
            caps->value[10] = propInt(rec + 0x20c) ? 2 : 1;
            caps->value[12] = 0;
            caps->value[13] = 0;
            caps->value[14] = 0;
            caps->value[9] = propInt(rec + 0x1e4) ? 2 : 1;
            caps->value[5] = propInt(rec + 0x1d0) ? 2 : 1;
            caps->value[6] = propInt(rec + 0x270) ? 2 : 1;
            caps->value[7] = propInt(rec + 0x248) ? 2 : 1;
            caps->value[8] = propInt(rec + 0x25c) ? 2 : 1;
            caps->value[2] = propInt(rec + 0x1a8) ? 2 : 1;
            caps->value[3] = propInt(rec + 0x1bc) ? 2 : 1;
            if (propInt(rec + 0x298) && propInt(rec + 0x284))
                caps->value[4] = 2;
            else if (propInt(rec + 0x298) && !propInt(rec + 0x284))
                caps->value[4] = 1;
            else
                caps->value[4] = 0;
            m_service->setAttributeValid(0xc0000006);
        }
    }
}
