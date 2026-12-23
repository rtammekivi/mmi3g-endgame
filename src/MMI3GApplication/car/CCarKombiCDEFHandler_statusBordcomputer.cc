/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceBordcomputer __asm__("d_09cfe5e8");
extern const char sBordcomputerRecord[] __asm__("s_09673fdc");
extern const char sBordcomputer[] __asm__("s_09674014");
extern const char sBordcomputerOilLevel[] __asm__("s_09674030");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *bordcomputerBits(const void *element) __asm__("FUN_0809baa4");
const char *oilLevelName(int state) __asm__("FUN_08865220");

struct SBordcomputerCapabilities {
    int a0;
    int a1;
    int a2;
    int a3;
};

struct SBordcomputerDisplay {
    int a[16];
};

struct SSpeedWarning {
    int active;
    int kmh;
    unsigned char speed;
};

void dumpBordcomputerCapabilities(const char *where, const SBordcomputerCapabilities &d) __asm__("FUN_088658ec");
void dumpBordcomputerDisplay(const char *where, const SBordcomputerDisplay &d) __asm__("FUN_08865620");
void dumpSpeedWarning(const char *where, const SSpeedWarning &d) __asm__("FUN_08865858");

class CCarKombiService {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void updateOilLevel(int on);
    void setAttributeValid(int attribute) __asm__("FUN_0915625c");
    const int &oilLevel() const { return m_oilLevel; }

    char m_pad4[184];
    SBordcomputerDisplay m_display;
    SSpeedWarning m_speedWarning;
    int m_oilLevel;
    char m_pad10c[36];
    SBordcomputerCapabilities m_bordcomputerCapabilities;
    char m_pad140[72];
    int m_menuCapabilities[16];
};

class CCarKombiModel;

char *bordcomputerRecord(CCarKombiModel *model) __asm__("FUN_091e457e");

class CCarKombiCDEFHandler {
public:
    void processStatusBordcomputer(int pos, int error) __asm__("FUN_08864244");
    int handleBit(unsigned char *which, unsigned char e) __asm__("FUN_08862f6c");
    int dispatchBit(unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088632e8");
    int dispatchBordcomputer(char *rec, unsigned int idx);

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    int m_bordcomputerReceived;
    char m_pad32[48];
    unsigned char m_bits[4];
};

inline int CCarKombiCDEFHandler::dispatchBordcomputer(char *rec, unsigned int idx)
{
    const SBits *bits = bordcomputerBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchBit(m_bits, idx, bits, e);
}

static inline int isCapsPos(int pos)
{
    return (unsigned int)(pos + 1) <= 2 || pos == 3;
}

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

void CCarKombiCDEFHandler::processStatusBordcomputer(int pos, int error)
{
    CHBTrace trace(&traceBordcomputer);
    if (error == 0) {
        char *rec = bordcomputerRecord(m_model);
        trace.info(sBordcomputerRecord, pos);
        m_bordcomputerReceived = 1;
        if (m_service) {
            if (isCapsPos(pos) || pos == 1) {
                SBordcomputerCapabilities *caps = &m_service->m_bordcomputerCapabilities;
                int state = propByte(rec + 0x1f0);
                handleBit(m_bits, state);
                caps->a0 = dispatchBordcomputer(rec, 27);
                caps->a1 = dispatchBordcomputer(rec, 26);
                caps->a2 = (propByte(rec + 0x220) & 1) ? dispatchBordcomputer(rec, 24) : 0;
                caps->a3 = ((unsigned int)propByte(rec + 0x220) >> 1 & 1) ? dispatchBordcomputer(rec, 24) : 0;
                m_service->setAttributeValid(0xc0000011);
                dumpBordcomputerCapabilities(sBordcomputer, *caps);
                int *menu = m_service->m_menuCapabilities;
                menu[8] = 2;
                menu[10] = 2;
                menu[0] = 2;
                menu[4] = 2;
                menu[1] = 2;
                menu[5] = 2;
                menu[12] = 2;
                menu[9] = 2;
                menu[11] = 2;
                menu[2] = 2;
                menu[6] = 2;
                menu[3] = 2;
                menu[7] = 2;
                menu[13] = 0;
                menu[14] = 0;
                menu[15] = 0;
                m_service->setAttributeValid(0xc0000014);
            }
            if (isEitherPos(pos, -1, 4) || isEitherPos(pos, 5, 6)) {
                SBordcomputerDisplay *d = &m_service->m_display;
                d->a[0] = (((unsigned char)propByte(rec + 0x238) >> 1) & 1) ? 1 : 0;
                d->a[1] = (((unsigned char)propByte(rec + 0x238) >> 2) & 1) ? 1 : 0;
                d->a[2] = (((unsigned char)propByte(rec + 0x238) >> 3) & 1) ? 1 : 0;
                d->a[3] = (((unsigned char)propByte(rec + 0x238) >> 4) & 1) ? 1 : 0;
                d->a[4] = (((unsigned char)propByte(rec + 0x250) >> 1) & 1) ? 1 : 0;
                d->a[5] = (((unsigned char)propByte(rec + 0x250) >> 2) & 1) ? 1 : 0;
                d->a[6] = (((unsigned char)propByte(rec + 0x250) >> 3) & 1) ? 1 : 0;
                d->a[7] = (((unsigned char)propByte(rec + 0x250) >> 4) & 1) ? 1 : 0;
                d->a[8] = (((unsigned char)propByte(rec + 0x238) >> 5) & 1) ? 1 : 0;
                d->a[9] = (((unsigned char)propByte(rec + 0x238) >> 6) & 1) ? 1 : 0;
                d->a[10] = (((unsigned char)propByte(rec + 0x250) >> 5) & 1) ? 1 : 0;
                d->a[11] = (((unsigned char)propByte(rec + 0x250) >> 6) & 1) ? 1 : 0;
                d->a[12] = 0;
                d->a[13] = ((unsigned char)propByte(rec + 0x268) & 1) ? 1 : 0;
                d->a[14] = (((unsigned char)propByte(rec + 0x268) >> 1) & 1) ? 1 : 0;
                d->a[15] = (((unsigned char)propByte(rec + 0x268) >> 2) & 1) ? 1 : 0;
                m_service->setAttributeValid(0xc0000005);
                dumpBordcomputerDisplay(sBordcomputer, *d);
            }
            if (isEitherPos(pos, -1, 7) || pos == 8) {
                SSpeedWarning *w = &m_service->m_speedWarning;
                unsigned char *speed = &w->speed;
                w->active = ((unsigned char)propByte(rec + 0x280) & 1) ? 1 : 0;
                w->kmh = (((unsigned char)propByte(rec + 0x280) >> 1) ^ 1) & 1;
                int value = propByte(rec + 0x298);
                w->speed = value;
                int kmh = w->kmh;
                unsigned int rest = (unsigned char)value;
                if (kmh == 1) {
                    rest %= 5;
                    if ((unsigned char)rest != 0)
                        *speed = value - rest + 5;
                    if (*speed > 150)
                        *speed = 150;
                } else {
                    rest %= 10;
                    if ((unsigned char)rest != 0)
                        *speed = value - rest + 10;
                    if (*speed > 240)
                        *speed = 240;
                }
                m_service->setAttributeValid(0xc0000008);
                dumpSpeedWarning(sBordcomputer, *w);
            }
            if (isEitherPos(pos, -1, 9)) {
                while (false) {
                }
                int on = propByte(rec + 0x2b0) != 0;
                m_service->updateOilLevel(on);
                trace.info(sBordcomputerOilLevel, oilLevelName(m_service->oilLevel()));
            }
        }
    }
}
