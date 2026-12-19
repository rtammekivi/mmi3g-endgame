/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInnenLichtDaten __asm__("d_09cfe9a0");
extern const char s_09676178[];

int propByte(const void *element) __asm__("FUN_0809d03c");

class CCarLightModel {
public:
    char *innenLichtConfig() __asm__("FUN_091f37e6");
    char *innenLichtDaten() __asm__("FUN_091f380e");
};

class CCarLightService {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void updateIntLightBrightness(unsigned char value);
    virtual void updateIntLightStandard(unsigned char value);
    virtual void updateIntLightHighway(unsigned char value);
    virtual void updateIntLightCity(unsigned char value);
    virtual void updateIntLightCockpit(unsigned char value);
    virtual void updateIntLightFond(unsigned char value);
    virtual void updateIntLightAddOn(unsigned char value);
};

class CCarLightCDEFHandler {
public:
    void processStatusInnenLichtDaten(int error) __asm__("FUN_088679b8");

    char m_pad0[16];
    CCarLightService *m_service;
    char m_pad20[4];
    CCarLightModel *m_model;
    char m_pad28[8];
    int m_innenLichtDatenReceived;
};

void CCarLightCDEFHandler::processStatusInnenLichtDaten(int error)
{
    CHBTrace trace(&traceInnenLichtDaten);
    if (error == 0) {
        m_innenLichtDatenReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->innenLichtDaten();
            if ((unsigned char)propByte(m_model->innenLichtConfig() + 0x1a8) == 1) {
                unsigned char v1a8 = (unsigned char)propByte(rec + 0x1a8) / 10;
                m_service->updateIntLightBrightness(v1a8);
            } else {
                unsigned char v1a8 = (unsigned char)propByte(rec + 0x1a8) / 10;
                m_service->updateIntLightStandard(v1a8);
                unsigned char v1c0 = (unsigned char)propByte(rec + 0x1c0) / 10;
                m_service->updateIntLightHighway(v1c0);
                unsigned char v1d8 = (unsigned char)propByte(rec + 0x1d8) / 10;
                m_service->updateIntLightCity(v1d8);
                unsigned char v1f0 = (unsigned char)propByte(rec + 0x1f0) / 10;
                m_service->updateIntLightCockpit(v1f0);
                unsigned char v208 = (unsigned char)propByte(rec + 0x208) / 10;
                m_service->updateIntLightFond(v208);
                unsigned char v220 = (unsigned char)propByte(rec + 0x220) / 10;
                m_service->updateIntLightAddOn(v220);
            }
            int a = (unsigned char)propByte(rec + 0x1a8);
            int b = (unsigned char)propByte(rec + 0x1c0);
            int c = (unsigned char)propByte(rec + 0x1d8);
            int d = (unsigned char)propByte(rec + 0x1f0);
            int e = (unsigned char)propByte(rec + 0x208);
            int f = (unsigned char)propByte(rec + 0x220);
            trace.info(s_09676178, a, b, c, d, e, f);
        }
    }
}
