/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18SSeatHeatingLevelsC1Ev=0x09144802 _ZN18SSeatHeatingLevelsD1Ev=0x0914483e _ZN17SSeatHeatingZonesC1Ev=0x0914477c _ZN17SSeatHeatingZonesD1Ev=0x091447ba memset=0x0804b7cc */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSeatHeating __asm__("d_09cfda14");
extern const CHBTraceInfo traceSeatHeat __asm__("d_09cfda38");
extern const char sCurrentData[] __asm__("s_09667b84");
extern const char sCancelBoth[] __asm__("s_09667bd4");
extern const char sActivateLeft[] __asm__("s_09667c20");
extern const char sDeactivateLeft[] __asm__("s_09667c58");
extern const char sActivateRight[] __asm__("s_09667c90");
extern const char sDeactivateRight[] __asm__("s_09667cc8");
extern const char sActivateBoth[] __asm__("s_09667d04");

extern unsigned int prevFrontLeft __asm__("d_09cfdaa4");
extern unsigned int prevFrontRight __asm__("d_09cfdaa8");
extern unsigned int prevRearLeft __asm__("d_09cfdaac");
extern unsigned int prevRearRight __asm__("d_09cfdab0");
extern char popupsActive __asm__("d_09a3bab8");

int propByte(const void *element) __asm__("FUN_0809d03c");
char *resolveSitzHeizung(int handle) __asm__("FUN_091f3608");
int toCode(unsigned int v) __asm__("FUN_08844404") __attribute__((const));
extern "C" void *memset(void *, int, unsigned int);

struct SSeatHeatingLevels {
    SSeatHeatingLevels();
    ~SSeatHeatingLevels();

    int frontLeft;
    int frontRight;
    int rearLeft;
    int rearRight;
};

struct SSeatHeatingZones {
    SSeatHeatingZones();
    ~SSeatHeatingZones();

    int a;
    int b;
    int c;
    int d;
};

class DSICarClimateListener {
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
    virtual void updateSeatHeatingZones(const SSeatHeatingZones &zones);
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void updateSeatHeatingLevels(const SSeatHeatingLevels &levels);
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void updateSeatHeatingPopups(const int &frontLeft, const int &frontRight, const int &rearLeft, const int &rearRight);
};

class CCarClimateCDEFHandler {
public:
    void processStatusSitzHeizung(int error) __asm__("FUN_0884444c");
    void processStatusSeatHeat(int error) __asm__("FUN_0884423c");

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    char m_pad20[32];
    int m_handle;
    char m_pad56[4];
    int m_sitzHeizungReceived;
    char m_pad64[24];
    int m_seatHeatReceived;
    char m_pad92[28];
    int m_popupChanged;
};

void CCarClimateCDEFHandler::processStatusSitzHeizung(int error)
{
    CHBTrace trace(&traceSeatHeating);
    SSeatHeatingLevels levels;
    if (error == 0) {
        m_sitzHeizungReceived = 1;
        if (m_listener != 0) {
            char *seat = resolveSitzHeizung(m_handle);
            SSeatHeatingZones zones;
            if (trace.isEnabled(64)) {
                int curFrontLeft = propByte(seat + 0x1a8);
                int curFrontRight = propByte(seat + 0x1c0);
                int curRearLeft = propByte(seat + 0x1d8);
                int curRearRight = propByte(seat + 0x1f0);
                unsigned char multiPopups = propByte(seat + 0x264);
                trace.debug(sCurrentData, curFrontLeft, curFrontRight, curRearLeft, curRearRight, multiPopups);
            }
            if ((unsigned char)propByte(seat + 0x264) != 3) {
                unsigned char mode = propByte(seat + 0x264);
                if (mode == 0 && popupsActive == 3) {
                    m_listener->updateSeatHeatingPopups(toCode((unsigned char)prevFrontLeft),
                                                        toCode((unsigned char)prevFrontRight),
                                                        toCode((unsigned char)prevRearLeft),
                                                        toCode((unsigned char)prevRearRight));
                    memset(&levels, 0, sizeof levels);
                    m_listener->updateSeatHeatingLevels(levels);
                    popupsActive = mode;
                    m_popupChanged = 1;
                    trace.info(sCancelBoth, prevFrontLeft, prevFrontRight, prevRearLeft, prevRearRight);
                } else {
                    unsigned char left = propByte(seat + 0x264) & 1;
                    if (left) {
                        levels.frontLeft = toCode((unsigned char)propByte(seat + 0x1a8));
                        levels.frontRight = 0;
                        levels.rearLeft = toCode((unsigned char)propByte(seat + 0x1d8));
                        levels.rearRight = 0;
                        m_listener->updateSeatHeatingLevels(levels);
                        popupsActive |= 1;
                        prevFrontLeft = propByte(seat + 0x1a8);
                        prevRearLeft = propByte(seat + 0x1d8);
                        trace.info(sActivateLeft, prevFrontLeft, prevRearLeft);
                    } else if ((~propByte(seat + 0x264) & 1) && (popupsActive & 1)) {
                        m_listener->updateSeatHeatingPopups(toCode((unsigned char)prevFrontLeft), left,
                                                            toCode((unsigned char)prevRearLeft), left);
                        levels.frontLeft = left;
                        levels.frontRight = toCode((unsigned char)propByte(seat + 0x1c0));
                        levels.rearLeft = left;
                        levels.rearRight = toCode((unsigned char)propByte(seat + 0x1f0));
                        m_listener->updateSeatHeatingLevels(levels);
                        popupsActive &= ~1;
                        m_popupChanged = 1;
                        trace.info(sDeactivateLeft, prevFrontLeft, prevRearLeft);
                    }
                    unsigned char right = (unsigned)propByte(seat + 0x264) >> 1 & 1;
                    if (right) {
                        levels.frontLeft = 0;
                        levels.frontRight = toCode((unsigned char)propByte(seat + 0x1c0));
                        levels.rearLeft = 0;
                        levels.rearRight = toCode((unsigned char)propByte(seat + 0x1f0));
                        m_listener->updateSeatHeatingLevels(levels);
                        prevFrontRight = propByte(seat + 0x1c0);
                        prevRearRight = propByte(seat + 0x1f0);
                        popupsActive |= 2;
                        trace.info(sActivateRight, prevFrontRight, prevRearRight);
                    } else if (((unsigned char)propByte(seat + 0x264) & 2) == 0 && (popupsActive & 2)) {
                        m_listener->updateSeatHeatingPopups(right, toCode((unsigned char)prevFrontRight),
                                                            right, toCode((unsigned char)prevRearRight));
                        levels.frontLeft = toCode((unsigned char)propByte(seat + 0x1a8));
                        levels.frontRight = right;
                        levels.rearLeft = toCode((unsigned char)propByte(seat + 0x1d8));
                        levels.rearRight = right;
                        m_listener->updateSeatHeatingLevels(levels);
                        popupsActive &= ~2;
                        m_popupChanged = 1;
                        trace.info(sDeactivateRight, prevFrontRight, prevRearRight);
                    }
                }
            } else {
                levels.frontLeft = toCode((unsigned char)propByte(seat + 0x1a8));
                levels.frontRight = toCode((unsigned char)propByte(seat + 0x1c0));
                levels.rearLeft = toCode((unsigned char)propByte(seat + 0x1d8));
                levels.rearRight = toCode((unsigned char)propByte(seat + 0x1f0));
                m_listener->updateSeatHeatingLevels(levels);
                popupsActive |= 3;
                prevFrontLeft = propByte(seat + 0x1a8);
                prevRearLeft = propByte(seat + 0x1d8);
                prevFrontRight = propByte(seat + 0x1c0);
                prevRearRight = propByte(seat + 0x1f0);
                trace.info(sActivateBoth, prevFrontLeft, prevFrontRight, prevRearLeft, prevRearRight);
            }
            zones.a = (unsigned char)propByte(seat + 0x208);
            zones.b = (unsigned char)propByte(seat + 0x238);
            zones.c = (unsigned char)propByte(seat + 0x220);
            m_listener->updateSeatHeatingZones(zones);
        }
    }
}

void CCarClimateCDEFHandler::processStatusSeatHeat(int error)
{
    CHBTrace trace(&traceSeatHeat);
    if (!error)
        m_seatHeatReceived = 1;
}
