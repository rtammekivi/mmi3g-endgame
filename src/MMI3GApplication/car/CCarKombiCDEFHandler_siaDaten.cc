/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CVMValueD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSIADaten __asm__("d_09cfe458");
extern const char s_09672eb4[];
extern const char s_09672ecc[];
extern const char s_09672f0c[];
extern const char s_09672f38[];

int propByte(const void *element) __asm__("FUN_0809d03c");
int propWord(const void *element) __asm__("FUN_0809d2a8");

class CVMValue {
public:
    ~CVMValue();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool getBytes(unsigned char *buf, int len) const;

    int m_4[3];
    int m_type;
    int m_20;
};

CVMValue errorValue(const void *element) __asm__("FUN_08409f6c");

struct SServiceIntervalData {
    int oilChangeType;
    int oilChangeUnit;
    int distance;
    int inspectionType;
    int days;
};

struct SServiceIntervalCapabilities {
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
};

void traceServiceInterval(const char *where, const SServiceIntervalData &data) __asm__("FUN_08865260");

class CCarKombiModel {
public:
    char *siaDaten() __asm__("FUN_091f398a");
};

class CCarKombiService {
public:
    void setAttributeValid(int attribute) __asm__("FUN_0915625c");

    char m_pad0[108];
    SServiceIntervalData m_serviceInterval;
    char m_pad80[192];
    SServiceIntervalCapabilities m_serviceIntervalCapabilities;
};

class CCarKombiCDEFHandler {
public:
    void processStatusSIADaten(int error) __asm__("FUN_0885fde8");

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[24];
    int m_siaDatenReceived;
};

void CCarKombiCDEFHandler::processStatusSIADaten(int error)
{
    CHBTrace trace(&traceSIADaten);
    if (error == 0) {
        m_siaDatenReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->siaDaten();
            SServiceIntervalData *sia = &m_service->m_serviceInterval;
            SServiceIntervalCapabilities *caps = &m_service->m_serviceIntervalCapabilities;
            caps->a5 = 0;
            caps->a0 = 2;
            caps->a1 = 2;
            caps->a2 = 0;
            caps->a3 = 0;
            caps->a4 = 0;
            m_service->setAttributeValid(0xc0000012);
            switch (propByte(rec + 0x1a8)) {
            case 0:
                sia->oilChangeType = 0;
                break;
            case 1:
                sia->oilChangeType = 1;
                break;
            case 2:
                sia->oilChangeType = 2;
                break;
            case 3:
                sia->oilChangeType = 3;
                break;
            }
            switch (propByte(rec + 0x1c0)) {
            case 0:
                sia->oilChangeUnit = 0;
                break;
            case 1:
                sia->oilChangeUnit = 1;
                break;
            }
            switch (propByte(rec + 0x1f0)) {
            case 0:
                sia->inspectionType = 0;
                break;
            case 1:
                sia->inspectionType = 1;
                break;
            case 2:
                sia->inspectionType = 2;
                break;
            case 3:
                sia->inspectionType = 3;
                break;
            }
            sia->distance = (unsigned short)propWord(rec + 0x1d8) * 100;
            sia->days = (unsigned short)propWord(rec + 0x208);
            m_service->setAttributeValid(0xc0000000);
            traceServiceInterval(s_09672eb4, *sia);
        }
    } else {
        char *rec = m_model->siaDaten();
        const CVMValue &value = errorValue(rec);
        unsigned char buf[2] = { 0, 0 };
        if (value.m_type == 2) {
            value.getBytes(buf, 2);
            if (buf[1] == 1)
                trace.info(s_09672ecc);
            trace.info(s_09672f0c, buf[0], buf[1]);
        } else {
            trace.info(s_09672f38);
        }
    }
}
