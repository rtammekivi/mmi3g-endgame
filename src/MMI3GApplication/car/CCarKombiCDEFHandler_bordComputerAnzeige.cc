/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceBordComputerAnzeige __asm__("d_09cfe4ac");
extern const char s_09672e50[];

int propInt(const void *element) __asm__("FUN_0809e6ec");
int propByte(const void *element) __asm__("FUN_0809d03c");

struct SBordComputerDisplayData {
    int value[13];
};

struct SBCCapabilities {
    int value[4];
};

struct SBCMenueDisplayCapabilities {
    int value[16];
};

void traceBordComputerDisplayData(const char *where, const SBordComputerDisplayData &data) __asm__("FUN_08865620");

class CCarKombiModel {
public:
    char *bordComputerAnzeige() __asm__("FUN_091f38fe");
};

class CCarKombiService {
public:
    void setAttributeValid(int attribute) __asm__("FUN_0915625c");

    char m_pad0[188];
    SBordComputerDisplayData m_displayData;
    char m_pad240[64];
    SBCCapabilities m_bcCapabilities;
    char m_pad320[72];
    SBCMenueDisplayCapabilities m_menueCapabilities;
};

class CCarKombiCDEFHandler {
public:
    void processStatusBordComputerAnzeige(int error) __asm__("FUN_0885f800");

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    int m_bordComputerAnzeigeReceived;
};

void CCarKombiCDEFHandler::processStatusBordComputerAnzeige(int error)
{
    CHBTrace trace(&traceBordComputerAnzeige);
    if (error == 0) {
        m_bordComputerAnzeigeReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->bordComputerAnzeige();
            SBordComputerDisplayData *data = &m_service->m_displayData;
            data->value[0] = propInt(rec + 0x1a8);
            data->value[1] = propInt(rec + 0x1bc);
            data->value[2] = propInt(rec + 0x1d0);
            data->value[3] = propInt(rec + 0x1e4);
            data->value[4] = propInt(rec + 0x1f8);
            data->value[5] = propInt(rec + 0x20c);
            data->value[6] = propInt(rec + 0x220);
            data->value[7] = propInt(rec + 0x234);
            data->value[8] = propInt(rec + 0x248);
            data->value[9] = propInt(rec + 0x25c);
            data->value[11] = propInt(rec + 0x25c);
            data->value[10] = propInt(rec + 0x248);
            if (propByte(rec + 0x270) == 0)
                data->value[12] = 0;
            else
                data->value[12] = 1;
            m_service->setAttributeValid(0xc0000005);
            traceBordComputerDisplayData(s_09672e50, *data);
            SBCCapabilities *caps = &m_service->m_bcCapabilities;
            caps->value[0] = 0;
            caps->value[1] = 2;
            caps->value[3] = caps->value[2] = propInt(rec + 0x288) ? 2 : 0;
            m_service->setAttributeValid(0xc0000011);
            SBCMenueDisplayCapabilities *menue = &m_service->m_menueCapabilities;
            menue->value[2] = 0;
            menue->value[6] = 0;
            menue->value[8] = 2;
            menue->value[10] = 2;
            menue->value[0] = 2;
            menue->value[4] = 2;
            menue->value[1] = 2;
            menue->value[5] = 2;
            menue->value[12] = 2;
            menue->value[9] = 2;
            menue->value[11] = 2;
            menue->value[3] = 2;
            menue->value[7] = 2;
            menue->value[13] = 0;
            menue->value[14] = 0;
            menue->value[15] = 0;
            m_service->setAttributeValid(0xc0000014);
        }
    }
}
