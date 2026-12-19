/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceRDK __asm__("d_09cfdf6c");
extern const char sRDKRecord[] __asm__("s_0966e144");
extern const char sRDKDisplayMode[] __asm__("s_0966e174");
extern const char sRDKDisplayPressure[] __asm__("s_0966e198");
extern const char sRDKSavePressureValues[] __asm__("s_0966e1c0");
extern const char sRDKEducateSensors[] __asm__("s_0966e1ec");
extern const char sRDKSystem[] __asm__("s_0966e214");
extern const char sTrue[] __asm__("s_0966e234");
extern const char sFalse[] __asm__("s_0966e23c");
extern const char sRDKFrontLeftTire[] __asm__("s_0966e244");
extern const char sRDKFrontRightTire[] __asm__("s_0966e26c");
extern const char sRDKSpareWheel[] __asm__("s_0966e294");
extern const char sRDKError[] __asm__("s_0966e2b8");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *rdkBits(const void *element) __asm__("FUN_0809baa4");
const char *rdkStateName(int v) __asm__("FUN_08857604");

struct RDKCapabilities {
    int displayMode;
    int displayPressure;
    int savePressureValues;
    int educateSensors;
    int system;
    int frontLeftTire;
    int frontRightTire;
    int rearLeftTire;
    int rearRightTire;
    int spareWheel;
};

struct RDKTireValues {
    int frontLeftTire;
    int frontRightTire;
    int rearLeftTire;
    int rearRightTire;
    int spareWheel;
    int unit;
};

struct RDKTireStates {
    int frontLeftTire;
    int frontRightTire;
    int rearLeftTire;
    int rearRightTire;
    int spareWheel;
};

class DSICarComfortListener {
public:
    virtual void v0();

    void setAttributeValid(int attribute) __asm__("FUN_0914c9ac");

    char m_pad4[0xdc - 4];
    RDKCapabilities m_rdkCapabilities;
    RDKTireValues m_rdkSollDruck;
    RDKTireValues m_rdkIstDruck;
    RDKTireValues m_rdkTemperature;
    RDKTireStates m_rdkTireState;
    RDKTireStates m_rdkTireStateValid;
};

class CCarComfortModel;

char *rdkRecord(CCarComfortModel *model) __asm__("FUN_091e442a");

class CCarComfortBAPHandler {
public:
    void processStatusRDK(int pos, int error) __asm__("FUN_0885616c");
    int handleZone(const unsigned char *which, unsigned char e) __asm__("FUN_08854994");
    int dispatchZone(const unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088550f0");
    int dispatchRdk(char *rec, unsigned int idx);

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[8];
    CCarComfortModel *m_model;
    int m_rdkReceived;
    char m_pad52[12];
    unsigned char m_rdk;
};

inline int CCarComfortBAPHandler::dispatchRdk(char *rec, unsigned int idx)
{
    const SBits *bits = rdkBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchZone(&m_rdk, idx, bits, e);
}

static inline int isCapsPos(int pos)
{
    return (unsigned int)(pos + 1) <= 2 || pos == 33;
}

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

static inline const char *boolName(int v)
{
    return v ? sTrue : sFalse;
}

static inline void tireState(int *state, int *valid, int i, int v)
{
    switch (v) {
    case 0:
        state[i] = 1;
        break;
    case 1:
        state[i] = 3;
        valid[i] = 0;
        break;
    case 2:
        state[i] = 4;
        break;
    case 3:
        state[i] = 5;
        break;
    case 4:
        state[i] = 2;
        break;
    case 5:
        state[i] = 0;
        valid[i] = 0;
        break;
    }
}

void CCarComfortBAPHandler::processStatusRDK(int pos, int error)
{
    CHBTrace trace(&traceRDK);
    if (error == 0) {
        char *rec = rdkRecord(m_model);
        trace.info(sRDKRecord, pos);
        m_rdkReceived = 1;
        unsigned char e0 = propByte(rec + 0x1f0);
        handleZone(&m_rdk, e0);
        if (m_listener) {
            if (isCapsPos(pos)) {
                RDKCapabilities *caps = &m_listener->m_rdkCapabilities;
                caps->displayMode = dispatchRdk(rec, 29);
                caps->displayPressure = dispatchRdk(rec, 25);
                caps->savePressureValues = dispatchRdk(rec, 31);
                caps->educateSensors = dispatchRdk(rec, 30);
                caps->system = dispatchRdk(rec, 21);
                caps->frontLeftTire = 1;
                caps->frontRightTire = 1;
                caps->rearLeftTire = 1;
                caps->rearRightTire = 1;
                caps->spareWheel = 1;
                m_listener->setAttributeValid(0xc000000e);
                trace.info(sRDKDisplayMode, rdkStateName(caps->displayMode));
                trace.info(sRDKDisplayPressure, rdkStateName(caps->displayPressure));
                trace.info(sRDKSavePressureValues, rdkStateName(caps->savePressureValues));
                trace.info(sRDKEducateSensors, rdkStateName(caps->educateSensors));
                trace.info(sRDKSystem, rdkStateName(caps->system));
                trace.info(sRDKFrontLeftTire, boolName(caps->frontLeftTire));
                trace.info(sRDKFrontRightTire, boolName(caps->frontRightTire));
                trace.info(sRDKSpareWheel, boolName(caps->spareWheel));
            }
            if (isEitherPos(pos, -1, 15) || isEitherPos(pos, 16, 17) || isEitherPos(pos, 18, 19) || pos == 20) {
                RDKTireValues *v = &m_listener->m_rdkSollDruck;
                int fl = (unsigned char)propByte(rec + 0x358);
                int fr = (unsigned char)propByte(rec + 0x370);
                int rl = (unsigned char)propByte(rec + 0x388);
                int rr = (unsigned char)propByte(rec + 0x3a0);
                int sp = (unsigned char)propByte(rec + 0x3b8);
                if (propByte(rec + 0x340) == 0) {
                    if (fl > 63) fl = 63;
                    if (fr > 63) fr = 63;
                    if (rl > 63) rl = 63;
                    if (rr > 63) rr = 63;
                    if (sp > 63) sp = 63;
                    v->unit = 0;
                }
                if (propByte(rec + 0x340) == 1) {
                    fl = fl > 199 ? 1000 : fl * 5;
                    fr = fr > 199 ? 1000 : fr * 5;
                    rl = rl > 199 ? 1000 : rl * 5;
                    rr = rr > 199 ? 1000 : rr * 5;
                    sp = sp > 199 ? 1000 : sp * 5;
                    v->unit = 1;
                }
                if (propByte(rec + 0x340) == 2) {
                    fl = fl > 62 ? 6300 : fl * 100;
                    fr = fr > 62 ? 6300 : fr * 100;
                    rl = rl > 62 ? 6300 : rl * 100;
                    rr = rr > 62 ? 6300 : rr * 100;
                    sp = sp > 62 ? 6300 : sp * 100;
                    v->unit = 2;
                }
                v->frontLeftTire = fl;
                v->frontRightTire = fr;
                v->rearLeftTire = rl;
                v->rearRightTire = rr;
                v->spareWheel = sp;
                m_listener->setAttributeValid(0xc000000f);
            }
            if (isEitherPos(pos, -1, 27) || isEitherPos(pos, 28, 29) || isEitherPos(pos, 30, 31) || pos == 32) {
                RDKTireValues *v = &m_listener->m_rdkIstDruck;
                int fl = (unsigned char)propByte(rec + 0x478);
                int fr = (unsigned char)propByte(rec + 0x490);
                int rl = (unsigned char)propByte(rec + 0x4a8);
                int rr = (unsigned char)propByte(rec + 0x4c0);
                int sp = (unsigned char)propByte(rec + 0x4d8);
                if (propByte(rec + 0x460) == 0) {
                    if (fl > 63) fl = 63;
                    if (fr > 63) fr = 63;
                    if (rl > 63) rl = 63;
                    if (rr > 63) rr = 63;
                    if (sp > 63) sp = 63;
                    v->unit = 0;
                }
                if (propByte(rec + 0x460) == 1) {
                    fl = fl > 199 ? 1000 : fl * 5;
                    fr = fr > 199 ? 1000 : fr * 5;
                    rl = rl > 199 ? 1000 : rl * 5;
                    rr = rr > 199 ? 1000 : rr * 5;
                    sp = sp > 199 ? 1000 : sp * 5;
                    v->unit = 1;
                }
                if (propByte(rec + 0x460) == 2) {
                    fl = fl > 62 ? 6300 : fl * 100;
                    fr = fr > 62 ? 6300 : fr * 100;
                    rl = rl > 62 ? 6300 : rl * 100;
                    rr = rr > 62 ? 6300 : rr * 100;
                    sp = sp > 62 ? 6300 : sp * 100;
                    v->unit = 2;
                }
                v->frontLeftTire = fl;
                v->frontRightTire = fr;
                v->rearLeftTire = rl;
                v->rearRightTire = rr;
                v->spareWheel = sp;
                m_listener->setAttributeValid(0xc0000010);
            }
            if (isEitherPos(pos, -1, 21) || isEitherPos(pos, 22, 23) || isEitherPos(pos, 24, 25) || pos == 26) {
                RDKTireValues *v = &m_listener->m_rdkTemperature;
                if (propByte(rec + 0x3d0) == 1) {
                    v->unit = 1;
                    v->frontLeftTire = (unsigned char)propByte(rec + 0x3e8) > 229 ? 382 : (unsigned char)propByte(rec + 0x3e8) * 2 - 76;
                    v->frontRightTire = (unsigned char)propByte(rec + 0x400) > 229 ? 382 : (unsigned char)propByte(rec + 0x400) * 2 - 76;
                    v->rearLeftTire = (unsigned char)propByte(rec + 0x418) > 229 ? 382 : (unsigned char)propByte(rec + 0x418) * 2 - 76;
                    v->rearRightTire = (unsigned char)propByte(rec + 0x430) > 229 ? 382 : (unsigned char)propByte(rec + 0x430) * 2 - 76;
                    v->spareWheel = (unsigned char)propByte(rec + 0x448) > 229 ? 382 : (unsigned char)propByte(rec + 0x448) * 2 - 76;
                } else {
                    v->unit = 0;
                    v->frontLeftTire = (unsigned char)propByte(rec + 0x3e8) - 60;
                    v->frontRightTire = (unsigned char)propByte(rec + 0x400) - 60;
                    v->rearLeftTire = (unsigned char)propByte(rec + 0x418) - 60;
                    v->rearRightTire = (unsigned char)propByte(rec + 0x430) - 60;
                    v->spareWheel = (unsigned char)propByte(rec + 0x448) - 60;
                }
                m_listener->setAttributeValid(0xc0000011);
            }
            if (isEitherPos(pos, -1, 4) || isEitherPos(pos, 6, 8) || isEitherPos(pos, 10, 12)) {
                RDKTireStates *valid = &m_listener->m_rdkTireStateValid;
                RDKTireStates *state = &m_listener->m_rdkTireState;
                valid->frontLeftTire = 1;
                valid->frontRightTire = 1;
                valid->rearLeftTire = 1;
                valid->rearRightTire = 1;
                valid->spareWheel = 1;
                tireState(&state->frontLeftTire, &valid->frontLeftTire, 0, propByte(rec + 0x238));
                tireState(&state->frontLeftTire, &valid->frontLeftTire, 1, propByte(rec + 0x268));
                tireState(&state->frontLeftTire, &valid->frontLeftTire, 2, propByte(rec + 0x298));
                tireState(&state->frontLeftTire, &valid->frontLeftTire, 3, propByte(rec + 0x2c8));
                tireState(&state->frontLeftTire, &valid->frontLeftTire, 4, propByte(rec + 0x2f8));
                m_listener->setAttributeValid(0xc0000013);
                m_listener->setAttributeValid(0xc0000012);
            }
        }
    } else {
        trace.warning(sRDKError, pos);
    }
}
