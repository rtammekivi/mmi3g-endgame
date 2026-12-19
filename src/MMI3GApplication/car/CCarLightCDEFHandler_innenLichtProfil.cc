/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInnenLichtProfil __asm__("d_09cfe9ac");
extern const char s_096761c4[];

int propByte(const void *element) __asm__("FUN_0809d03c");
int lightProfileState(int value) __asm__("FUN_0886ac64");

class CCarLightModel {
public:
    char *innenLichtConfig() __asm__("FUN_091f37e6");
    char *innenLichtProfil() __asm__("FUN_091f37fa");
};

class CCarLightService {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void updateIntLightActiveProfile(const int &profile);

    char m_pad4[136];
    int m_activeProfileState;
};

class CCarLightCDEFHandler {
public:
    void processStatusInnenLichtProfil(int error) __asm__("FUN_08867cb0");

    char m_pad0[16];
    CCarLightService *m_service;
    char m_pad20[4];
    CCarLightModel *m_model;
    char m_pad28[4];
    int m_innenLichtProfilReceived;
};

void CCarLightCDEFHandler::processStatusInnenLichtProfil(int error)
{
    CHBTrace trace(&traceInnenLichtProfil);
    if (error == 0) {
        m_innenLichtProfilReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->innenLichtProfil();
            int profile = 0;
            switch (propByte(rec + 0x1a8)) {
            case 1:
                if ((unsigned char)propByte(m_model->innenLichtConfig() + 0x1a8) > 1)
                    profile = 2;
                else if ((unsigned char)propByte(m_model->innenLichtConfig() + 0x1a8) == 1)
                    profile = 1;
                break;
            case 2:
                profile = 3;
                break;
            case 3:
                profile = 4;
                break;
            case 4:
                profile = 5;
                break;
            case 5:
                profile = 6;
                break;
            case 6:
                profile = 7;
                break;
            }
            m_service->updateIntLightActiveProfile(profile);
            int k = 0x8c;
            __asm__("" : "+r"(k));
            int state = lightProfileState(*(int *)((char *)m_service + k));
            trace.info(s_096761c4, state);
        }
    }
}
