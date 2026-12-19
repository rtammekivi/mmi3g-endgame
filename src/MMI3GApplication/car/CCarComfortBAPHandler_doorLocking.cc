/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDoorLocking __asm__("d_09cfdf3c");
extern const char sDoorLockingRecord[] __asm__("s_0966dca4");
extern const char sDoorLockingAutoLock[] __asm__("s_0966dcdc");
extern const char sDoorLockingMirrorProtection[] __asm__("s_0966dd04");
extern const char sDoorLockingTheftWarning[] __asm__("s_0966dd34");
extern const char sDoorLockingComfortOpenFront[] __asm__("s_0966dd60");
extern const char sDoorLockingComfortOpenRear[] __asm__("s_0966dd90");
extern const char sDoorLockingCoDriver[] __asm__("s_0966ddc0");
extern const char sDoorLockingRearDoorLeft[] __asm__("s_0966ddf4");
extern const char sDoorLockingRearDoorRight[] __asm__("s_0966de2c");
extern const char sDoorLockingOneDoor[] __asm__("s_0966de64");
extern const char sDoorLockingNumberOfDoors[] __asm__("s_0966de98");
extern const char sDoorLockingNumberOfWindows[] __asm__("s_0966dec8");
extern const char sDoorLockingHeckRollo[] __asm__("s_0966def8");
extern const char sDoorLockingHeckLock[] __asm__("s_0966df24");
extern const char sDoorLockingComfortOpenSunRoof[] __asm__("s_0966df4c");
extern const char sIn[] __asm__("s_0966df80");
extern const char sEmpty[] __asm__("s_0966df84");
extern const char sDoorLockingMirrorProtectionActive[] __asm__("s_0966df88");
extern const char sDoorLockingError[] __asm__("s_0966dfc0");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *doorLockingBits(const void *element) __asm__("FUN_0809baa4");
const char *doorLockingStateName(int v) __asm__("FUN_08857604");

struct DoorLockingCapabilities {
    int numberOfDoors;
    int numberOfWindows;
    int heckRollo;
    int heckLock;
    int autoLock;
    int mirrorProtection;
    int theftWarning;
    int comfortOpenFront;
    int comfortOpenRear;
    int comfortOpenSunRoof;
    int doorlockingRearDoorLeft;
    int doorlockingRearDoorRight;
    int doorlockingOneDoor;
    int doorlockingCoDriver;
};

struct DoorLockingFunctionality {
    int coDriverDoor;
    int doorRearLeft;
    int doorRearRight;
    int oneDoor;
};

struct DoorLockingComfort {
    int front;
    int rear;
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
    virtual void updateDoorLockingTheftWarning(int value);
    virtual void updateDoorLockingMirrorProtection(int value);
    virtual void updateDoorLockingHeckLock(int value);
    virtual void updateDoorLockingAutoLock(int value);
    virtual void v30();
    virtual void updateDoorLockingHeckrollo(int value);
    virtual void updateDoorLockingSunRoof(int value);

    void setAttributeValid(int attribute) __asm__("FUN_0914c9ac");

    char m_pad4[0x178 - 4];
    DoorLockingCapabilities m_doorLockingCapabilities;
    int m_pad1b0;
    int m_mirrorProtection;
    char m_pad1b8[8];
    DoorLockingFunctionality m_doorLockingFunctionality;
    char m_pad1d0[8];
    DoorLockingComfort m_doorLockingComfort;

    DoorLockingCapabilities &caps() { return m_doorLockingCapabilities; }
};

class CCarComfortModel;

char *doorLockingRecord(CCarComfortModel *model) __asm__("FUN_091e4556");

class CCarComfortBAPHandler {
public:
    void processStatusDoorLocking(int pos, int error) __asm__("FUN_08855750");
    int handleZone(const unsigned char *which, unsigned char e) __asm__("FUN_08854994");
    int dispatchZone(const unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088550f0");
    int dispatchDoorLocking(char *rec, unsigned int idx);

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[8];
    CCarComfortModel *m_model;
    char m_pad48[8];
    int m_doorLockingReceived;
    char m_pad60[6];
    unsigned char m_doorLocking;
};

inline int CCarComfortBAPHandler::dispatchDoorLocking(char *rec, unsigned int idx)
{
    const SBits *bits = doorLockingBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchZone(&m_doorLocking, idx, bits, e);
}

static inline int isDoorLockingCapsPos(int pos)
{
    return (unsigned int)(pos + 1) <= 2 || pos == 8;
}

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

static inline int isDoorLockingPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

void CCarComfortBAPHandler::processStatusDoorLocking(int pos, int error)
{
    CHBTrace trace(&traceDoorLocking);
    if (error == 0) {
        char *rec = doorLockingRecord(m_model);
        trace.info(sDoorLockingRecord, pos);
        m_doorLockingReceived = 1;
        handleZone(&m_doorLocking, propByte(rec + 0x1f0));
        if (m_listener) {
            if (isDoorLockingCapsPos(pos)) {
                DoorLockingCapabilities *caps = &m_listener->m_doorLockingCapabilities;
                const SBits *bits;
                unsigned char e;
                caps->autoLock = dispatchDoorLocking(rec, 25);
                caps->mirrorProtection = dispatchDoorLocking(rec, 33);
                caps->theftWarning = dispatchDoorLocking(rec, 29);
                caps->comfortOpenFront = (bits = doorLockingBits(rec + 0x1ac), e = propByte(rec + 0x1f0), dispatchZone(&m_doorLocking, 24, bits, e));
                caps->comfortOpenRear = (unsigned char)propByte(rec + 0x238) > 3 ? dispatchDoorLocking(rec, 24) : 0;
                caps->doorlockingCoDriver = 0;
                caps->doorlockingRearDoorLeft = 0;
                caps->doorlockingRearDoorRight = 0;
                caps->doorlockingOneDoor = dispatchDoorLocking(rec, 26);
                m_listener->setAttributeValid(0xc0000015);
                trace.info(sDoorLockingAutoLock, doorLockingStateName(caps->autoLock));
                trace.info(sDoorLockingMirrorProtection, doorLockingStateName(caps->mirrorProtection));
                trace.info(sDoorLockingTheftWarning, doorLockingStateName(caps->theftWarning));
                trace.info(sDoorLockingComfortOpenFront, doorLockingStateName(caps->comfortOpenFront));
                trace.info(sDoorLockingComfortOpenRear, doorLockingStateName(caps->comfortOpenRear));
                trace.info(sDoorLockingCoDriver, doorLockingStateName(caps->doorlockingCoDriver));
                trace.info(sDoorLockingRearDoorLeft, doorLockingStateName(caps->doorlockingRearDoorLeft));
                trace.info(sDoorLockingRearDoorRight, doorLockingStateName(caps->doorlockingRearDoorRight));
                trace.info(sDoorLockingOneDoor, doorLockingStateName(caps->doorlockingOneDoor));
            }
            if (isEitherPos(pos, -1, 1) || pos == 3) {
                m_listener->caps().numberOfDoors = (unsigned char)propByte(rec + 0x220);
                m_listener->setAttributeValid(0xc0000015);
                trace.info(sDoorLockingNumberOfDoors, m_listener->caps().numberOfDoors);
            }
            if (isEitherPos(pos, -1, 1) || pos == 4) {
                m_listener->caps().numberOfWindows = (unsigned char)propByte(rec + 0x238);
                m_listener->setAttributeValid(0xc0000015);
                trace.info(sDoorLockingNumberOfWindows, m_listener->caps().numberOfWindows);
            }
            if (isEitherPos(pos, -1, 1) || isEitherPos(pos, 5, 8)) {
                DoorLockingCapabilities *caps = &m_listener->m_doorLockingCapabilities;
                int noSunRoof = ~propByte(rec + 0x250) & 1;
                caps->comfortOpenSunRoof = noSunRoof ? 0 : dispatchDoorLocking(rec, 24);
                caps->heckRollo = dispatchDoorLocking(rec, 30) && ((propByte(rec + 0x250) >> 3) & 1) ? dispatchDoorLocking(rec, 30) : 0;
                int heckLock = propByte(rec + 0x250) & 32;
                caps->heckLock = heckLock ? dispatchDoorLocking(rec, 26) : 0;
                m_listener->setAttributeValid(0xc0000015);
                trace.info(sDoorLockingHeckRollo, doorLockingStateName(caps->heckRollo));
                trace.info(sDoorLockingHeckLock, doorLockingStateName(caps->heckLock));
                trace.info(sDoorLockingComfortOpenSunRoof, doorLockingStateName(caps->comfortOpenSunRoof));
            }
            if (isEitherPos(pos, -1, 1) || pos == 6) {
                unsigned char v = propByte(rec + 0x268);
                DoorLockingComfort *comfort = &m_listener->m_doorLockingComfort;
                comfort->front = (v & 3) == 3;
                comfort->rear = (v & 12) == 12;
                m_listener->setAttributeValid(0xc000001d);
                m_listener->updateDoorLockingSunRoof((v >> 4) & 1);
            }
            if (isDoorLockingPos(pos, 7)) {
                int on = propByte(rec + 0x280) != 0;
                m_listener->updateDoorLockingAutoLock(on);
            }
            if (isDoorLockingPos(pos, 8)) {
                unsigned char v = propByte(rec + 0x298);
                DoorLockingFunctionality *func = &m_listener->m_doorLockingFunctionality;
                func->coDriverDoor = (v & 1) ? 1 : 0;
                func->doorRearLeft = (v >> 1) & 1;
                func->doorRearRight = (v >> 2) & 1;
                func->oneDoor = (v >> 4) & 1;
                m_listener->setAttributeValid(0xc000001a);
                m_listener->updateDoorLockingHeckLock((v >> 5) & 1);
            }
            if (isDoorLockingPos(pos, 11)) {
                int on = (propByte(rec + 0x2e0) & 1) ? 1 : 0;
                m_listener->updateDoorLockingTheftWarning(on);
            }
            if (isDoorLockingPos(pos, 12)) {
                int on = (propByte(rec + 0x2f8) & 4) ? 1 : 0;
                m_listener->updateDoorLockingHeckrollo(on);
            }
            if (isDoorLockingPos(pos, 17)) {
                int on = propByte(rec + 0x370) & 1;
                m_listener->updateDoorLockingMirrorProtection(on);
                trace.info(sDoorLockingMirrorProtectionActive, !m_listener->m_mirrorProtection ? sIn : sEmpty);
            }
        }
    } else {
        trace.warning(sDoorLockingError, pos);
    }
}
