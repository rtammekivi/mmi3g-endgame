/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceGeschwindigkeitsWarnung __asm__("d_09cfe494");
extern const char s_09672d78[];
extern const char s_09672db0[];
extern const char s_09672de4[];
extern const char s_09672e08[];
extern const char s_09672e2c[];

int propByte(const void *element) __asm__("FUN_0809d03c");
int propValue(const void *element) __asm__("FUN_0809e6ec");

struct SSpeedWarning {
    int active;
    int unit;
    unsigned char speed;
};

class CCarKombiModel {
public:
    char *geschwindigkeitsWarnung() __asm__("FUN_091f3926");
};

class CCarKombiService {
public:
    void setAttributeValid(int attribute) __asm__("FUN_0915625c");

    char m_pad0[252];
    SSpeedWarning m_speedWarning;
};

class CCarKombiCDEFHandler {
public:
    void processStatusGeschwindigkeitsWarnung(int error) __asm__("FUN_0885f658");

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[4];
    int m_geschwindigkeitsWarnungReceived;
};

void CCarKombiCDEFHandler::processStatusGeschwindigkeitsWarnung(int error)
{
    CHBTrace trace(&traceGeschwindigkeitsWarnung);
    if (error == 0) {
        m_geschwindigkeitsWarnungReceived = 1;
        if (m_service != 0) {
            SSpeedWarning *w = &m_service->m_speedWarning;
            w->speed = propByte(m_model->geschwindigkeitsWarnung() + 0x1bc);
            w->active = propValue(m_model->geschwindigkeitsWarnung() + 0x1a8);
            if (propByte(m_model->geschwindigkeitsWarnung() + 0x1d4) == 1) {
                w->unit = 1;
                if (w->speed % 5 != 0) {
                    trace.info(s_09672d78, 5 - w->speed % 5);
                    w->speed += 5 - w->speed % 5;
                }
                if (w->speed > 150)
                    w->speed = 150;
            } else {
                w->unit = 0;
                if (w->speed % 10 != 0) {
                    trace.info(s_09672db0, 10 - w->speed % 10);
                    w->speed += 10 - w->speed % 10;
                }
                if (w->speed > 240)
                    w->speed = 240;
            }
            trace.info(s_09672de4, w->speed);
            trace.info(s_09672e08, w->unit);
            trace.info(s_09672e2c, w->active);
        }
        m_service->setAttributeValid(0xc0000008);
    }
}
