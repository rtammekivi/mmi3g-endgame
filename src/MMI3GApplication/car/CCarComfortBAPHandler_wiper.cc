/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceWiper __asm__("d_09cfdf48");
extern const char sWiperRecord[] __asm__("s_0966dff4");
extern const char sWiperServicePosition[] __asm__("s_0966e024");
extern const char sWiperWinterPosition[] __asm__("s_0966e050");
extern const char sWiperTearsWiping[] __asm__("s_0966e078");
extern const char sWiperRearWiping[] __asm__("s_0966e0a0");
extern const char sWiperRainSensor[] __asm__("s_0966e0c4");
extern const char sWiperRainSensorConfig[] __asm__("s_0966e0e8");
extern const char sWiperError[] __asm__("s_0966e114");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *wiperBits(const void *element) __asm__("FUN_0809baa4");
const char *wiperStateName(int v) __asm__("FUN_08857604");

struct WiperCapabilities {
    int servicePosition;
    int winterPosition;
    int tearsWiping;
    int rearWiping;
    int rainSensor;
    int rainSensorConfig;
};

class DSICarComfortListener {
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void updateWiperServicePosition(int position);
    virtual void updateWiperWinterPosition(int on);
    virtual void updateWiperRearWiping(int on);
    virtual void updateWiperTearsWiping(int on);
    virtual void updateWiperRainSensor(int on);
    virtual void updateWiperRainSensorConfig(const int &config);

    void setAttributeValid(int attribute) __asm__("FUN_0914c9ac");

    char m_pad4[0x1e0 - 4];
    WiperCapabilities m_wiperCapabilities;
};

class CCarComfortModel;

class CCarComfortBAPHandler {
public:
    void processStatusWiper(int pos, int error) __asm__("FUN_08855dc0");
    int handleZone(const unsigned char *which, unsigned char e) __asm__("FUN_08854994");
    int dispatchZone(const unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088550f0");
    int dispatchWiper(char *rec, unsigned int idx);

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[8];
    CCarComfortModel *m_model;
    char m_pad48[4];
    int m_wiperReceived;
    char m_pad56[8];
    unsigned char m_front;
    unsigned char m_rear;
};

char *wiperRecord(CCarComfortModel *model) __asm__("FUN_091e452e");

inline int CCarComfortBAPHandler::dispatchWiper(char *rec, unsigned int idx)
{
    const SBits *bits = wiperBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchZone(&m_rear, idx, bits, e);
}

static inline int isWiperCapsPos(int pos)
{
    return pos == -1 || pos == 0 || pos == 1 || pos == 4;
}

static inline int isWiperPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

void CCarComfortBAPHandler::processStatusWiper(int pos, int error)
{
    CHBTrace trace(&traceWiper);
    if (error == 0) {
        int one = 1;
        char *rec = wiperRecord(m_model);
        trace.info(sWiperRecord, pos);
        m_wiperReceived = one;
        handleZone(&m_rear, propByte(rec + 0x1f0));
        if (m_listener) {
            if (isWiperCapsPos(pos)) {
                WiperCapabilities *caps = &m_listener->m_wiperCapabilities;
                const SBits *bits = wiperBits(rec + 0x1ac);
                unsigned char e = propByte(rec + 0x1f0);
                int service = dispatchZone(&m_rear, 24, bits, e);
                caps->servicePosition = service;
                if (service) {
                    if (service == 2 && !((unsigned char)propByte(rec + 0x238) & 1))
                        caps->servicePosition = one;
                }
                caps->winterPosition = dispatchWiper(rec, 25);
                caps->tearsWiping = dispatchWiper(rec, 27);
                caps->rearWiping = dispatchWiper(rec, 26);
                caps->rainSensor = dispatchWiper(rec, 28);
                caps->rainSensorConfig = dispatchWiper(rec, 29);
                m_listener->setAttributeValid(0xc000001e);
                trace.info(sWiperServicePosition, wiperStateName(caps->servicePosition));
                trace.info(sWiperWinterPosition, wiperStateName(caps->winterPosition));
                trace.info(sWiperTearsWiping, wiperStateName(caps->tearsWiping));
                trace.info(sWiperRearWiping, wiperStateName(caps->rearWiping));
                trace.info(sWiperRainSensor, wiperStateName(caps->rainSensor));
                trace.info(sWiperRainSensorConfig, wiperStateName(caps->rainSensorConfig));
            }
            if (isWiperPos(pos, 3)) {
                propByte(rec + 0x220);
                m_listener->updateWiperServicePosition(0);
                if (propByte(rec + 0x220) & 1)
                    m_listener->updateWiperServicePosition(1);
            }
            if (isWiperPos(pos, 5)) {
                int on = (unsigned char)propByte(rec + 0x250) != 0;
                m_listener->updateWiperWinterPosition(on);
            }
            if (isWiperPos(pos, 6)) {
                int on = (unsigned char)propByte(rec + 0x268) != 0;
                m_listener->updateWiperTearsWiping(on);
            }
            if (isWiperPos(pos, 7)) {
                int on = (unsigned char)propByte(rec + 0x280) != 0;
                m_listener->updateWiperRearWiping(on);
            }
            if (isWiperPos(pos, 8)) {
                int on = (unsigned char)propByte(rec + 0x298) != 0;
                m_listener->updateWiperRainSensor(on);
            }
            if (isWiperPos(pos, 9)) {
                int config = 1;
                switch ((unsigned char)propByte(rec + 0x2b0)) {
                case 0:
                    config = 0;
                    break;
                case 2:
                    config = 2;
                    break;
                }
                m_listener->updateWiperRainSensorConfig(config);
            }
        }
    } else {
        trace.warning(sWiperError, pos);
    }
}
