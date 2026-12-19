/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceACMaster __asm__("d_09cfdbbc");
extern const char sACMasterRecord[] __asm__("s_0966a24c");
extern const char sACMasterEcon[] __asm__("s_0966a280");
extern const char sACMasterAirCirculationUnexpected[] __asm__("s_0966a294");
extern const char sACMasterAirCirculation[] __asm__("s_0966a2c8");
extern const char sACMasterIndirectVentilation[] __asm__("s_0966a2e4");
extern const char sACMasterSolar[] __asm__("s_0966a30c");
extern const char sACMasterMiddleExhaustion[] __asm__("s_0966a320");
extern const char sACMasterError[] __asm__("s_0966a348");

int propByte(const void *element) __asm__("FUN_0809d03c");

class DSICarClimateListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void updateTemperatureLeft(int value);
    virtual void updateTemperatureRight(int value);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void updateEcon(int on);
    virtual void updateAirCirculation(int on);
    virtual void updateMiddleExhaustion(int value);
    virtual void updateIndirectVentilation(int on);
    virtual void updateSolar(int on);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void updateState50(const int &state);
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void updateLevel35(unsigned char level);
    virtual void updateLevel45(unsigned char level);
    virtual void v37();
    virtual void v38();
    virtual void updateLevel36(unsigned char level);
    virtual void updateLevel46(unsigned char level);
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void updateACMaster(int on);

    char m_pad4[0x140 - 4];
    int m_econ;
    int m_airCirculation;
    int m_middleExhaustion;
    int m_indirectVentilation;
    int m_solar;
};

class CCarClimateModel;

char *acMasterRecord(CCarClimateModel *model) __asm__("FUN_091e43b4");

class CCarClimateBAPHandler {
public:
    void processStatusACMaster(int pos, int error) __asm__("FUN_0884cd2c");
    void reset() __asm__("FUN_0884b0a8");
    void processPos3() __asm__("FUN_0884a2e0");
    void processCapabilities() __asm__("FUN_0884c93c");
    int lookupState(unsigned char *which, unsigned char e) __asm__("FUN_0884a1c8");
    void processCapsB() __asm__("FUN_0884c34c");
    void processCapsC() __asm__("FUN_0884c67c");
    const char *onOffName(int value) __asm__("FUN_0884a200");
    void processPos18() __asm__("FUN_0884ad5c");
    void processPos31() __asm__("FUN_0884afb8");
    void processPos41() __asm__("FUN_0884aec8");
    void processPos29() __asm__("FUN_0884b234");
    void processPos39() __asm__("FUN_0884b16c");
    void processClimaUnit() __asm__("FUN_0884c7b4");
    void applyRangeFlag() __asm__("FUN_0884a220");
    void processPopup(int pos) __asm__("FUN_0884a4c0");

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
    char m_pad24[4];
    int m_acMasterReceived;
    char m_pad32[4];
    unsigned char m_state;
};

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

static inline int isACMasterCapsPos(int pos)
{
    return (unsigned int)(pos + 1) <= 2 || pos == 50;
}

static inline int isACMasterPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

void CCarClimateBAPHandler::processStatusACMaster(int pos, int error)
{
    CHBTrace trace(&traceACMaster);
    if (error == 0) {
        trace.info(sACMasterRecord, pos);
        char *rec = acMasterRecord(m_model);
        if (!m_acMasterReceived)
            reset();
        m_acMasterReceived = 1;
        if (m_listener) {
            if (isEitherPos(pos, -1, 3) || pos == 8)
                processPos3();
            if (isACMasterCapsPos(pos) || isEitherPos(pos, 51, 4) || pos == 5) {
                processCapabilities();
                unsigned char e = propByte(rec + 0x1f0);
                int state = lookupState(&m_state, e);
                if (isEitherPos(state, 1, 15) || state == 2)
                    m_listener->updateACMaster(0);
                if (state == 0)
                    m_listener->updateACMaster(1);
            }
            if ((unsigned int)(pos + 1) <= 2)
                processCapsB();
            if ((unsigned int)(pos + 1) <= 2)
                processCapsC();
            if (isACMasterPos(pos, 11)) {
                int on = (unsigned char)propByte(rec + 0x2e0) != 0;
                m_listener->updateEcon(on);
                trace.info(sACMasterEcon, onOffName(m_listener->m_econ));
            }
            if (isACMasterPos(pos, 10)) {
                if (propByte(rec + 0x2c8) == 0)
                    m_listener->updateAirCirculation(0);
                else if (propByte(rec + 0x2c8) == 2)
                    m_listener->updateAirCirculation(1);
                else
                    trace.info(sACMasterAirCirculationUnexpected);
                trace.info(sACMasterAirCirculation, onOffName(m_listener->m_airCirculation));
            }
            if (isACMasterPos(pos, 25)) {
                int on = propByte(rec + 0x430) != 0;
                m_listener->updateIndirectVentilation(on);
                trace.info(sACMasterIndirectVentilation, onOffName(m_listener->m_indirectVentilation));
            }
            if (isACMasterPos(pos, 12)) {
                int on = propByte(rec + 0x2f8) != 0;
                m_listener->updateSolar(on);
                trace.info(sACMasterSolar, onOffName(m_listener->m_solar));
            }
            if (isACMasterPos(pos, 13)) {
                int value = (unsigned char)propByte(rec + 0x310) - 6;
                m_listener->updateMiddleExhaustion(value);
                trace.info(sACMasterMiddleExhaustion, m_listener->m_middleExhaustion);
            }
            if (isACMasterPos(pos, 18) || isEitherPos(pos, 19, 20))
                processPos18();
            if (isACMasterPos(pos, 27)) {
                if (propByte(rec + 0x478) == 0) {
                    int value = ((unsigned char)propByte(rec + 0x460) - 55) / 5;
                    m_listener->updateTemperatureLeft(value);
                } else {
                    int value = ((unsigned char)propByte(rec + 0x460) - 36) / 4;
                    m_listener->updateTemperatureLeft(value);
                }
            }
            if (isACMasterPos(pos, 37)) {
                if (propByte(rec + 0x478) == 0) {
                    int value = ((unsigned char)propByte(rec + 0x550) - 55) / 5;
                    m_listener->updateTemperatureRight(value);
                } else {
                    int value = ((unsigned char)propByte(rec + 0x550) - 36) / 4;
                    m_listener->updateTemperatureRight(value);
                }
            }
            if (isEitherPos(pos, -1, 31) || isEitherPos(pos, 32, 33) || pos == 34)
                processPos31();
            if (isEitherPos(pos, -1, 41) || isEitherPos(pos, 42, 43) || pos == 44)
                processPos41();
            if (isEitherPos(pos, -1, 29) || isEitherPos(pos, 30, 34))
                processPos29();
            if (isEitherPos(pos, -1, 39) || isEitherPos(pos, 40, 44))
                processPos39();
            if (isACMasterPos(pos, 35))
                {
                unsigned char level = propByte(rec + 0x520);
                m_listener->updateLevel35(level);
            }
            if (isACMasterPos(pos, 45))
                {
                unsigned char level = propByte(rec + 0x610);
                m_listener->updateLevel45(level);
            }
            if (isACMasterPos(pos, 36))
                {
                unsigned char level = propByte(rec + 0x538);
                m_listener->updateLevel36(level);
            }
            if (isACMasterPos(pos, 46))
                {
                unsigned char level = propByte(rec + 0x628);
                m_listener->updateLevel46(level);
            }
            if (isACMasterPos(pos, 28) || pos == 38)
                processClimaUnit();
            if (isACMasterPos(pos, 50)) {
                if (propByte(rec + 0x688) == 0)
                    m_listener->updateState50(0);
                if (propByte(rec + 0x688) == 2)
                    m_listener->updateState50(1);
            }
            if (isEitherPos(pos, -1, 15) || pos == 14)
                applyRangeFlag();
            if (isEitherPos(pos, -1, 60) || isEitherPos(pos, 61, 62) || isEitherPos(pos, 63, 64) || isEitherPos(pos, 65, 67) || pos == 68)
                processPopup(pos);
        }
    } else {
        trace.warning(sACMasterError, pos);
    }
}
