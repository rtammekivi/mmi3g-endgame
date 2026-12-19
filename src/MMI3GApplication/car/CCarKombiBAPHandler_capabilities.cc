/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *kombiBits(const void *element) __asm__("FUN_0809baa4");
int propBit(const void *element, int index) __asm__("FUN_08c58078");

class CCarKombiService {
public:
    void setAttributeValid(int attribute) __asm__("FUN_09163cc4");

    char m_pad0[0xc8];
    int m_capabilities[15];
    int m_f104;
    int m_f108;
    int m_f10c;
    int m_f110;
    int m_f114;
    int m_f118;
    int m_f11c;
    int m_f120;
};

class CCarKombiModel;

char *kombiStatusRecord(CCarKombiModel *model) __asm__("FUN_091e4740");

class CCarKombiBAPHandler {
public:
    void processStatusCapabilities(int pos, int error) __asm__("FUN_08877af0");
    void setCapability(int id, const SBits *bits, const unsigned char &state, int *cap, int available, int x) __asm__("FUN_088779fc");

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[8];
    int m_received;
};

static inline int isCapsPos(int pos)
{
    return (unsigned int)(pos + 1) <= 7 || pos == 8;
}

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

static inline int isPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

void CCarKombiBAPHandler::processStatusCapabilities(int pos, int error)
{
    if (error == 0) {
        m_received = 1;
        char *rec = kombiStatusRecord(m_model);
        if (m_service) {
            int state = propByte(rec + 0x28c);
            const SBits *bits = kombiBits(rec + 0x1ac);
            if (isCapsPos(pos) || isEitherPos(pos, 9, 15) || isEitherPos(pos, 11, 13)) {
                int *caps = m_service->m_capabilities;
                switch (propByte(rec + 0x1f0)) {
                case 0:
                    caps[0] = 0;
                    break;
                case 1:
                    caps[0] = 1;
                    break;
                }
                switch (propByte(rec + 0x208)) {
                case 0:
                    caps[1] = 0;
                    break;
                case 1:
                    caps[1] = 1;
                    break;
                case 2:
                    caps[1] = 2;
                    break;
                case 3:
                    caps[1] = 3;
                    break;
                }
                {
                    int available = propByte(rec + 0x31c) == 0;
                    setCapability(25, bits, state, &caps[2], available, 1);
                }
                {
                    int available = propByte(rec + 0x34c) == 0;
                    setCapability(26, bits, state, &caps[3], available, 1);
                }
                {
                    int available = propByte(rec + 0x37c) == 0;
                    setCapability(27, bits, state, &caps[4], available, 1);
                }
                {
                    int available = propBit(rec + 0x220, 0) && propBit(rec + 0x2bc, 0);
                    setCapability(22, bits, state, &caps[5], available, 1);
                }
                {
                    int available = propBit(rec + 0x220, 1) && propBit(rec + 0x2bc, 1);
                    setCapability(22, bits, state, &caps[6], available, 1);
                }
                {
                    int available = propBit(rec + 0x220, 2) && propBit(rec + 0x2bc, 2);
                    setCapability(22, bits, state, &caps[7], available, 1);
                }
                {
                    int available = propBit(rec + 0x220, 3) && propBit(rec + 0x2bc, 3);
                    setCapability(22, bits, state, &caps[8], available, 1);
                }
                {
                    int available = propBit(rec + 0x220, 4) && propBit(rec + 0x2bc, 4);
                    setCapability(22, bits, state, &caps[10], available, 1);
                }
                {
                    int available = propBit(rec + 0x220, 5) && propBit(rec + 0x2bc, 5);
                    setCapability(22, bits, state, &caps[11], available, 1);
                }
                {
                    int available = propBit(rec + 0x220, 6) && propBit(rec + 0x2bc, 6);
                    setCapability(22, bits, state, &caps[9], available, 1);
                }
                {
                    int available = propBit(rec + 0x244, 0) && propBit(rec + 0x2e0, 0);
                    setCapability(22, bits, state, &caps[12], available, 1);
                }
                {
                    int available = propBit(rec + 0x244, 1) && propBit(rec + 0x2e0, 1);
                    setCapability(22, bits, state, &caps[13], available, 1);
                }
                {
                    int available = propBit(rec + 0x244, 2) && propBit(rec + 0x2e0, 2);
                    setCapability(22, bits, state, &caps[14], available, 1);
                }
                m_service->setAttributeValid(0xc0000006);
            }
            if (isPos(pos, 7)) {
                int *v = &m_service->m_f104;
                switch (propByte(rec + 0x2a4)) {
                case 0:
                    *v = 0;
                    break;
                case 1:
                    *v = 4;
                    break;
                case 2:
                    *v = 5;
                    break;
                case 3:
                    *v = 6;
                    break;
                case 4:
                    *v = 7;
                    break;
                case 5:
                    *v = 1;
                    break;
                case 6:
                    *v = 2;
                    break;
                case 7:
                    *v = 3;
                    break;
                case 8:
                    *v = 8;
                    break;
                case 9:
                    *v = 9;
                    break;
                case 10:
                    *v = 10;
                    break;
                }
                m_service->setAttributeValid(0xc0000007);
            }
            if (isPos(pos, 16)) {
                int *v = &m_service->m_f108;
                switch (propByte(rec + 0x394)) {
                case 0:
                    *v = 0;
                    break;
                case 1:
                    *v = 1;
                    break;
                case 2:
                    *v = 2;
                    break;
                case 3:
                    *v = 3;
                    break;
                case 4:
                    *v = 4;
                    break;
                case 5:
                    *v = 5;
                    break;
                }
                m_service->setAttributeValid(0xc0000008);
            }
            if (isPos(pos, 17)) {
                int *v = &m_service->m_f10c;
                switch (propByte(rec + 0x3ac)) {
                case 0:
                    *v = 0;
                    break;
                case 1:
                    *v = 1;
                    break;
                case 2:
                    *v = 2;
                    break;
                case 3:
                    *v = 3;
                    break;
                case 4:
                    *v = 4;
                    break;
                case 5:
                    *v = 5;
                    break;
                }
                m_service->setAttributeValid(0xc0000009);
            }
            if (isPos(pos, 18)) {
                int *a = &m_service->m_f110;
                int *b = &m_service->m_f114;
                switch (propByte(rec + 0x3c4)) {
                case 0:
                    *a = 0;
                    *b = 0;
                    break;
                case 1:
                    *a = 0;
                    *b = 1;
                    break;
                case 2:
                    *a = 1;
                    *b = 0;
                    break;
                }
                m_service->setAttributeValid(0xc000000a);
                m_service->setAttributeValid(0xc000000b);
            }
            if (isPos(pos, 14)) {
                int *v = &m_service->m_f118;
                if (propByte(rec + 0x364) == 0)
                    *v = 0;
                if (propByte(rec + 0x364) == 1)
                    *v = 1;
                m_service->setAttributeValid(0xc000000c);
            }
            if (isPos(pos, 10)) {
                int *v = &m_service->m_f11c;
                if (propByte(rec + 0x304) == 0)
                    *v = 0;
                if (propByte(rec + 0x304) == 1)
                    *v = 1;
                m_service->setAttributeValid(0xc000000d);
            }
            if (isPos(pos, 12)) {
                int *v = &m_service->m_f120;
                if (propByte(rec + 0x334) == 0)
                    *v = 0;
                if (propByte(rec + 0x334) == 1)
                    *v = 1;
                m_service->setAttributeValid(0xc000000e);
            }
        }
    }
}
