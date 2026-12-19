/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c atexit=0x0804bfac _ZN13SParkCapsBaseC1Ev=0x0915c828 _ZN13SParkCapsBaseD1Ev=0x0915c876 _ZGVZN27CCarParkingSystemBAPHandler34handleBapParkingSystemCapabilitiesEiE8lastCaps=0x09cfef94 _ZZN27CCarParkingSystemBAPHandler34handleBapParkingSystemCapabilitiesEiE8lastCaps=0x09cfef9c __tcf_0=0x0886f800 */
#include "CHBTrace.h"

struct SBits;

class SParkCapsBase {
public:
    SParkCapsBase();
    ~SParkCapsBase();
    bool operator!=(const SParkCapsBase &o) const __asm__("FUN_0915c8dc");
    SParkCapsBase &operator=(const SParkCapsBase &o) __asm__("FUN_0915c846");

    int front;
    int rear;
    int optical;
    int rearView;
    int mute;
    int any;
};

class CCarParkingSink {
public:
    char pad[108];
    SParkCapsBase caps;
};

class CCarParkingSystemBAPHandler {
public:
    void handleBapParkingSystemCapabilities(int error) __asm__("FUN_0886fdfc");
    int dispatchCap(char *obj, unsigned int idx);

    int pad[4];
    CCarParkingSink *sink;
    int pad1;
    int handle;
    int pad2;
    int ready;
    int pad3[3];
    char bits[4];
};

extern const CHBTraceInfo traceParkingCaps __asm__("d_09cfee8c");
extern const char sParkingSetup[] __asm__("s_0967a75c");
extern const char sParkingCaps[] __asm__("s_0967a7b0");
extern const char sParkingSaved[] __asm__("s_0967a814");
extern const char sParkingNoStatus[] __asm__("s_0967a854");
extern int rvcStandaloneStatus __asm__("d_09a3bb58");
extern int rvcCapsReceived __asm__("d_09a3bb40");
extern int rvcSetupSaved __asm__("d_09a3bb50");

int resolveParking(int handle) __asm__("FUN_091e44b6");
int resolveParkingLight(int handle) __asm__("FUN_091e4728");
int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *parkingBits(const void *element) __asm__("FUN_0809baa4");
int dispatchParkingBit(void *self, void *bits, unsigned int idx, const SBits *b, unsigned char e) __asm__("FUN_0886fd88");
int lookupParkingCode(void *self, void *bits, unsigned char e) __asm__("FUN_0886f81c");
int setParkingSeedA(char *obj, unsigned char v) __asm__("FUN_0886cb90");
int setParkingSeedB(char *obj, unsigned char v) __asm__("FUN_0886cbd0");
int commitParking(char *obj, int a) __asm__("FUN_08c5ae20");
void notifyParkingSink(CCarParkingSink *sink, int id) __asm__("FUN_0915d290");

inline int CCarParkingSystemBAPHandler::dispatchCap(char *obj, unsigned int idx)
{
    const SBits *b = parkingBits(obj + 0x1ac);
    unsigned char e = propByte(obj + 0x1f0);
    return dispatchParkingBit(this, bits, idx, b, e);
}

static inline int isCapsError(int error)
{
    return error == -1 || error == 2;
}

void CCarParkingSystemBAPHandler::handleBapParkingSystemCapabilities(int error)
{
    CHBTrace trace(&traceParkingCaps);
    static SParkCapsBase lastCaps;
    char *obj = (char *)resolveParking(handle);
    if (!ready)
        return;
    if (error >= -1 && error <= 2) {
        SParkCapsBase *caps = &sink->caps;
        char *setup = obj + 0x208;
        unsigned char said = propByte(setup);
        trace.info(sParkingSetup, 0x26f, said, rvcStandaloneStatus);
        if (isCapsError(error)) {
            char *light = (char *)resolveParkingLight(handle);
            unsigned char eeprom = propByte(light + 0x1c0);
            unsigned char saved = propByte(setup);
            trace.info(sParkingCaps, 0x276, eeprom, saved, rvcStandaloneStatus);
            rvcCapsReceived = 1;
            if (rvcStandaloneStatus) {
                if ((unsigned char)propByte(setup) && !rvcSetupSaved) {
                    setParkingSeedA(light, propByte(light + 0x1a8));
                    setParkingSeedB(light, propByte(setup));
                    commitParking(light, 0);
                    rvcSetupSaved = 1;
                    trace.info(sParkingSaved, 0x287, (unsigned char)propByte(setup));
                }
            } else {
                trace.info(sParkingNoStatus);
            }
        }
        if (!((unsigned char)propByte(obj + 0x208) & 1))
            caps->front = 0;
        else
            caps->front = dispatchCap(obj, 24);
        if (!(((unsigned char)propByte(obj + 0x208) >> 1) & 1))
            caps->rear = 0;
        else
            caps->rear = dispatchCap(obj, 25);
        if (!(propByte(obj + 0x208) & 12))
            caps->optical = 0;
        else
            caps->optical = dispatchCap(obj, 31);
        if (!(((unsigned char)propByte(obj + 0x208) >> 4) & 1))
            caps->rearView = 0;
        else
            caps->rearView = dispatchCap(obj, 31);
        const SBits *b = parkingBits(obj + 0x1ac);
        unsigned char e = propByte(obj + 0x1f0);
        caps->mute = dispatchParkingBit(this, bits, 29, b, e);
        if (((unsigned char)propByte(obj + 0x208) & 1) || (((unsigned char)propByte(obj + 0x208) >> 1) & 1))
            caps->any = lookupParkingCode(this, bits, propByte(obj + 0x1f0)) ? 1 : 2;
        else
            caps->any = 0;
        if (lastCaps != *caps) {
            lastCaps = *caps;
            notifyParkingSink(sink, 0xc0000000);
        }
    }
}
