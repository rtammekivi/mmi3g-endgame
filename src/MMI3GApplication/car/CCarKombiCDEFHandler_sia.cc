/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSIA __asm__("d_09cfe5c4");
extern const char sSiaRecord[] __asm__("s_09673f20");
extern const char sSiaName[] __asm__("s_09673f50");
extern const char sSiaError[] __asm__("s_09673f64");
extern unsigned short siaDays __asm__("d_09a3bb24");
extern unsigned short siaDistance __asm__("d_09a3bb26");
extern unsigned short siaOilDistance __asm__("d_09a3bb28");
extern unsigned short siaOilDays __asm__("d_09a3bb2a");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
int propWord(const void *element) __asm__("FUN_0809d2a8");
const SBits *siaBits(const void *element) __asm__("FUN_0809baa4");
unsigned short filterSiaValue(unsigned short *last, const unsigned short &v) __asm__("FUN_08862fbc");

struct SServiceIntervalData {
    int oilChangeType;
    int oilChangeUnit;
    int distance;
    int inspectionType;
    int days;
};

struct SServiceIntervalOil {
    int type;
    int days;
    int unit;
    int distance;
    int flag;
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
void traceServiceOil(const char *where, const SServiceIntervalOil &data) __asm__("FUN_08865300");
void traceServiceCapabilities(const char *where, const SServiceIntervalCapabilities &data) __asm__("FUN_08865984");

class CCarKombiModel {
public:
    char *sia() __asm__("FUN_091e460a");
};

class CCarKombiService {
public:
    void setAttributeValid(int attribute) __asm__("FUN_0915625c");

    char m_pad0[108];
    SServiceIntervalData m_serviceInterval;
    SServiceIntervalOil m_serviceOil;
    char m_pad94[172];
    SServiceIntervalCapabilities m_serviceIntervalCapabilities;
};

class CCarKombiCDEFHandler {
public:
    void processStatusSIA(int pos, int error) __asm__("FUN_0886396c");
    int handleBit(unsigned char *which, unsigned char e) __asm__("FUN_08862f6c");
    int dispatchBit(unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088632e8");
    int dispatchSia(char *rec, unsigned int idx);

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[8];
    int m_siaReceived;
    char m_pad40[36];
    unsigned char m_bits[4];
};

inline int CCarKombiCDEFHandler::dispatchSia(char *rec, unsigned int idx)
{
    const SBits *bits = siaBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchBit(m_bits, idx, bits, e);
}

static inline int isSiaPos(int pos, int a, int b, int c, int d, int e, int f)
{
    return pos == a || pos == b || pos == c || pos == d || pos == e || pos == f;
}

void CCarKombiCDEFHandler::processStatusSIA(int pos, int error)
{
    CHBTrace trace(&traceSIA);
    if (error == 0) {
        char *rec = m_model->sia();
        trace.info(sSiaRecord, pos);
        m_siaReceived = 1;
        if (m_service) {
            if (pos == -1 || pos == 0 || pos == 1) {
                SServiceIntervalCapabilities *caps = &m_service->m_serviceIntervalCapabilities;
                handleBit(m_bits, propByte(rec + 0x1f0));
                caps->a0 = dispatchSia(rec, 26);
                caps->a1 = dispatchSia(rec, 27);
                caps->a2 = dispatchSia(rec, 24);
                caps->a3 = dispatchSia(rec, 25);
                caps->a4 = dispatchSia(rec, 28);
                caps->a5 = 1;
                m_service->setAttributeValid(0xc0000012);
                traceServiceCapabilities(sSiaName, *caps);
            }
            if (isSiaPos(pos, -1, 3, 4, 5, 6, 7)) {
                SServiceIntervalOil *oil = &m_service->m_serviceOil;
                switch ((unsigned char)propByte(rec + 0x268)) {
                case 0:
                    oil->type = 0;
                    break;
                case 1:
                    oil->type = 1;
                    break;
                case 2:
                    oil->type = 2;
                    break;
                case 3:
                    oil->type = 3;
                    break;
                }
                switch ((unsigned char)propByte(rec + 0x220)) {
                case 0:
                    oil->unit = 0;
                    break;
                case 1:
                    oil->unit = 1;
                    break;
                case 2:
                    oil->unit = 2;
                    break;
                case 3:
                    oil->unit = 3;
                    break;
                }
                oil->days = filterSiaValue(&siaOilDays, propWord(rec + 0x280));
                oil->distance = filterSiaValue(&siaOilDistance, propWord(rec + 0x250)) * 100;
                oil->flag = propByte(rec + 0x238) & 1;
                m_service->setAttributeValid(0xc0000001);
                traceServiceOil(sSiaName, *oil);
            }
        }
        if (m_service && isSiaPos(pos, -1, 8, 9, 10, 11, 12)) {
            SServiceIntervalData *sia = &m_service->m_serviceInterval;
            switch ((unsigned char)propByte(rec + 0x298)) {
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
            sia->oilChangeUnit = propByte(rec + 0x2b0) & 1;
            sia->distance = filterSiaValue(&siaDistance, propWord(rec + 0x2c8)) * 100;
            switch ((unsigned char)propByte(rec + 0x2e0)) {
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
            sia->days = filterSiaValue(&siaDays, propWord(rec + 0x2f8));
            m_service->setAttributeValid(0xc0000000);
            traceServiceInterval(sSiaName, *sia);
        }
    } else {
        trace.info(sSiaError);
    }
}
