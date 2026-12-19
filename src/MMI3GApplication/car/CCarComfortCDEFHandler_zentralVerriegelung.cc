/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23DoorLockingCapabilitiesC1Ev=0x0914b614 _ZN23DoorLockingCapabilitiesD1Ev=0x0914b68c _ZN24DoorLockingFunctionalityC1Ev=0x0914b738 _ZN24DoorLockingFunctionalityD1Ev=0x0914b788 _ZN18DoorLockingComfortC1Ev=0x0914b7d0 _ZN18DoorLockingComfortD1Ev=0x0914b814 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceZentralVerriegelung __asm__("d_09cfddb0");
extern const CHBTraceInfo traceHeckRollo __asm__("d_09cfdd98");
extern const char s_0966c450[] __asm__("s_0966c450");
extern const char s_0966c474[] __asm__("s_0966c474");
extern const char s_0966c4a8[] __asm__("s_0966c4a8");
extern const char s_0966c4f8[] __asm__("s_0966c4f8");
extern const char s_0966c50c[] __asm__("s_0966c50c");
extern const CHBTraceInfo traceZentralVerriegelungSetup __asm__("d_09cfdda4");
extern const char s_0966c5e8[] __asm__("s_0966c5e8");
extern const char s_0966c620[] __asm__("s_0966c620");
extern const char s_0966c660[] __asm__("s_0966c660");
extern const char s_0966c67c[] __asm__("s_0966c67c");
extern const char s_0966c6a4[] __asm__("s_0966c6a4");

int propInt(const void *element) __asm__("FUN_0809e6ec");
int propByte(const void *element) __asm__("FUN_0809d03c");

class DoorLockingCapabilities {
public:
    DoorLockingCapabilities();
    ~DoorLockingCapabilities();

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

class DoorLockingFunctionality {
public:
    DoorLockingFunctionality();
    ~DoorLockingFunctionality();

    int coDriverDoor;
    int doorRearLeft;
    int doorRearRight;
    int oneDoor;
};

class DoorLockingComfort {
public:
    DoorLockingComfort();
    ~DoorLockingComfort();

    int front;
    int rear;
};

class CCarComfortModel {
public:
    char *zentralVerriegelung() __asm__("FUN_091f38c2");
    char *zentralVerriegelungSetup() __asm__("FUN_091f38d6");
    char *heckRollo() __asm__("FUN_091f38ea");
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
    virtual void updateDoorLockingCapabilities(const DoorLockingCapabilities &caps);
    virtual void v26();
    virtual void v27();
    virtual void updateDoorLockingHeckLock(int value);
    virtual void updateDoorLockingAutoLock(int value);
    virtual void updateDoorLockingFunctionality(const DoorLockingFunctionality &func);
    virtual void updateDoorLockingHeckrollo(int value);
    virtual void updateDoorLockingSunRoof(int value);
    virtual void updateDoorLockingComfort(const DoorLockingComfort &comfort);
};

class CCarComfortCDEFHandler {
public:
    void processStatusZentralVerriegelung(int error) __asm__("FUN_0885190c");
    void processStatusHeckRollo(int error) __asm__("FUN_08851774");
    void processStatusZentralVerriegelungSetup(int error) __asm__("FUN_08851b5c");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[24];
    int m_zentralVerriegelungReceived;
    int m_zentralVerriegelungSetupReceived;
    int m_heckRolloReceived;
};

void CCarComfortCDEFHandler::processStatusZentralVerriegelung(int error)
{
    CHBTrace trace(&traceZentralVerriegelung);
    if (error == 0) {
        m_zentralVerriegelungReceived = 1;
        if (m_listener != 0) {
            DoorLockingCapabilities caps;
            DoorLockingFunctionality func;
            trace.info(s_0966c474);
            func.coDriverDoor = propInt(m_model->zentralVerriegelung() + 0x1a8);
            func.doorRearLeft = propInt(m_model->zentralVerriegelung() + 0x1bc);
            func.doorRearRight = propInt(m_model->zentralVerriegelung() + 0x1d0);
            func.oneDoor = 0;
            trace.info(s_0966c474);
            trace.info(s_0966c4a8, func.coDriverDoor, func.doorRearLeft, func.doorRearRight, func.oneDoor);
            m_listener->updateDoorLockingFunctionality(func);
            if (trace.isEnabled(64))
                trace.debug(s_0966c4f8, propInt(m_model->zentralVerriegelung() + 0x1e4));
            int heckLock = propInt(m_model->zentralVerriegelung() + 0x1e4);
            m_listener->updateDoorLockingHeckLock(heckLock);
            caps.autoLock = propInt(m_model->zentralVerriegelungSetup() + 0x1f8) ? 2 : 0;
            caps.comfortOpenFront = propInt(m_model->zentralVerriegelungSetup() + 0x20c) ? 2 : 0;
            caps.comfortOpenRear = propInt(m_model->zentralVerriegelungSetup() + 0x220) ? 2 : 0;
            caps.comfortOpenSunRoof = propInt(m_model->zentralVerriegelungSetup() + 0x234) ? 2 : 0;
            caps.heckLock = 2;
            caps.heckRollo = propInt(m_model->heckRollo() + 0x1bc) ? 2 : 0;
            caps.mirrorProtection = 0;
            caps.numberOfDoors = (unsigned char)propByte(m_model->zentralVerriegelung() + 0x1f8);
            caps.numberOfWindows = (unsigned char)propByte(m_model->zentralVerriegelung() + 0x210);
            caps.doorlockingRearDoorLeft = 2;
            caps.doorlockingRearDoorRight = 2;
            caps.doorlockingCoDriver = 2;
            caps.theftWarning = 0;
            caps.doorlockingOneDoor = 0;
            trace.info(s_0966c50c, caps.autoLock, caps.comfortOpenFront, caps.comfortOpenRear, caps.comfortOpenSunRoof,
                       caps.heckLock, caps.heckRollo, caps.mirrorProtection, caps.numberOfDoors, caps.numberOfWindows,
                       caps.theftWarning);
            m_listener->updateDoorLockingCapabilities(caps);
        }
    }
}

void CCarComfortCDEFHandler::processStatusHeckRollo(int error)
{
    CHBTrace trace(&traceHeckRollo);
    if (error == 0) {
        m_heckRolloReceived = 1;
        if (m_listener != 0) {
            DoorLockingCapabilities caps;
            if (trace.isEnabled(64))
                trace.debug(s_0966c450, propInt(m_model->heckRollo() + 0x1a8));
            int heckRollo = propInt(m_model->heckRollo() + 0x1a8);
            m_listener->updateDoorLockingHeckrollo(heckRollo);
            caps.autoLock = propInt(m_model->zentralVerriegelungSetup() + 0x1f8) ? 2 : 0;
            caps.comfortOpenFront = propInt(m_model->zentralVerriegelungSetup() + 0x20c) ? 2 : 0;
            caps.comfortOpenRear = propInt(m_model->zentralVerriegelungSetup() + 0x220) ? 2 : 0;
            caps.comfortOpenSunRoof = propInt(m_model->zentralVerriegelungSetup() + 0x234) ? 2 : 0;
            caps.heckLock = 2;
            caps.heckRollo = propInt(m_model->heckRollo() + 0x1bc) ? 2 : 0;
            caps.mirrorProtection = 0;
            caps.numberOfDoors = (unsigned char)propByte(m_model->zentralVerriegelung() + 0x1f8);
            caps.numberOfWindows = (unsigned char)propByte(m_model->zentralVerriegelung() + 0x210);
            caps.theftWarning = 0;
            caps.doorlockingRearDoorLeft = 2;
            caps.doorlockingRearDoorRight = 2;
            caps.doorlockingOneDoor = 0;
            caps.doorlockingCoDriver = 2;
            m_listener->updateDoorLockingCapabilities(caps);
        }
    }
}

void CCarComfortCDEFHandler::processStatusZentralVerriegelungSetup(int error)
{
    CHBTrace trace(&traceZentralVerriegelungSetup);
    if (error == 0) {
        m_zentralVerriegelungSetupReceived = 1;
        if (m_listener != 0) {
            DoorLockingComfort comfort;
            DoorLockingCapabilities caps;
            comfort.front = propInt(m_model->zentralVerriegelungSetup() + 0x1bc);
            comfort.rear = propInt(m_model->zentralVerriegelungSetup() + 0x1d0);
            trace.info(s_0966c5e8);
            trace.info(s_0966c620, comfort.front, comfort.rear);
            m_listener->updateDoorLockingComfort(comfort);
            if (trace.isEnabled(64))
                trace.debug(s_0966c660, propInt(m_model->zentralVerriegelungSetup() + 0x1a8));
            int autoLock = propInt(m_model->zentralVerriegelungSetup() + 0x1a8);
            m_listener->updateDoorLockingAutoLock(autoLock);
            if (trace.isEnabled(64))
                trace.debug(s_0966c67c, propInt(m_model->zentralVerriegelungSetup() + 0x1e4));
            int sunRoof = propInt(m_model->zentralVerriegelungSetup() + 0x1e4);
            m_listener->updateDoorLockingSunRoof(sunRoof);
            caps.autoLock = propInt(m_model->zentralVerriegelungSetup() + 0x1f8) ? 2 : 0;
            caps.comfortOpenFront = propInt(m_model->zentralVerriegelungSetup() + 0x20c) ? 2 : 0;
            caps.comfortOpenRear = propInt(m_model->zentralVerriegelungSetup() + 0x220) ? 2 : 0;
            caps.comfortOpenSunRoof = propInt(m_model->zentralVerriegelungSetup() + 0x234) ? 2 : 0;
            caps.heckLock = 2;
            caps.heckRollo = propInt(m_model->heckRollo() + 0x1bc) ? 2 : 0;
            caps.mirrorProtection = 0;
            caps.numberOfDoors = (unsigned char)propByte(m_model->zentralVerriegelung() + 0x1f8);
            caps.numberOfWindows = (unsigned char)propByte(m_model->zentralVerriegelung() + 0x210);
            caps.doorlockingCoDriver = 2;
            caps.doorlockingRearDoorLeft = 2;
            caps.doorlockingRearDoorRight = 2;
            caps.theftWarning = 0;
            caps.doorlockingOneDoor = 0;
            trace.info(s_0966c6a4, caps.autoLock, caps.comfortOpenFront, caps.comfortOpenRear, caps.comfortOpenSunRoof,
                       caps.heckLock, caps.heckRollo, caps.mirrorProtection, caps.numberOfDoors, caps.numberOfWindows,
                       caps.theftWarning);
            m_listener->updateDoorLockingCapabilities(caps);
        }
    }
}
