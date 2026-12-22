/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN31CSPHCarSuspensionControlSAEventnwEj=0x0807e738 _ZN31CSPHCarSuspensionControlSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7ee00");
extern const char sourceFile[] __asm__("s_099a5588");
extern const char charismaCapabilitiesUpdate[] __asm__("s_099a6874");
extern const char charismaDriveConceptUpdate[] __asm__("s_099a68b4");
extern const char charismaSteeringUpdate[] __asm__("s_099a68f4");
extern const char charismaSuspensionControlUpdate[] __asm__("s_099a6930");
extern const char charismaQuattroSportUpdate[] __asm__("s_099a6974");
extern const char charismaActiveProfileUpdate[] __asm__("s_099a69b4");
extern const char charismaAmbienceLightUpdate[] __asm__("s_099a69f4");
extern const char charismaActiveSeatUpdate[] __asm__("s_099a6a34");
extern const char charismaSteeringLightUpdate[] __asm__("s_099a6a70");
extern const char charismaSoundUpdate[] __asm__("s_099a6ab0");
extern const char charismaBeltPretensionerUpdate[] __asm__("s_099a6ae8");
extern const char charismaACCUpdate[] __asm__("s_099a6b2c");
extern const char airSuspensionCapabilitiesUpdate[] __asm__("s_099a6b64");
extern const char airSuspensionActiveProfileUpdate[] __asm__("s_099a6ba8");
extern const char airSuspensionActualNiveauUpdate[] __asm__("s_099a6bec");
extern const char airSuspensionTargetNiveauUpdate[] __asm__("s_099a6c30");
extern const char airSuspensionLiftVehicleUpdate[] __asm__("s_099a6c74");
extern const char airSuspensionSinkVehicleUpdate[] __asm__("s_099a6cb8");
extern const char airSuspensionLoadingModeUpdate[] __asm__("s_099a6cfc");
extern const char airSuspensionTrailerModeUpdate[] __asm__("s_099a6d40");
extern const char airSuspensionCarJackModeUpdate[] __asm__("s_099a6d84");
extern const char unknownEvent[] __asm__("s_099a6dc8");

struct CharismaCapabilities {
    int m_0[12];
};

struct AirSuspensionCapabilities {
    int m_0[15];
};

struct CSPHCarSuspensionControlSAEvent {
    CSPHCarSuspensionControlSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void put(const CharismaCapabilities &value) __asm__("FUN_090bb144");
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void put(const AirSuspensionCapabilities &value) __asm__("FUN_090bb24c");
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHCarSuspensionControlSAAttributes {
    char m_0[100];
    CharismaCapabilities m_charismaCapabilities;
    int m_charismaDriveConcept;
    int m_charismaSteering;
    int m_charismaSuspensionControl;
    int m_charismaQuattroSport;
    int m_charismaActiveProfile;
    int m_charismaAmbienceLight;
    int m_charismaActiveSeat;
    int m_charismaSteeringLight;
    int m_charismaSound;
    int m_charismaBeltPretensioner;
    int m_charismaACC;
    AirSuspensionCapabilities m_airSuspensionCapabilities;
    int m_airSuspensionActiveProfile;
    int m_airSuspensionActualNiveau;
    int m_airSuspensionTargetNiveau;
    int m_airSuspensionLiftVehicle;
    int m_airSuspensionSinkVehicle;
    int m_airSuspensionLoadingMode;
    int m_airSuspensionTrailerMode;
    int m_airSuspensionCarJackMode;
    int m_charismaCapabilitiesValid;
    int m_charismaDriveConceptValid;
    int m_charismaSteeringValid;
    int m_charismaSuspensionControlValid;
    int m_charismaQuattroSportValid;
    int m_charismaActiveProfileValid;
    int m_airSuspensionCapabilitiesValid;
    int m_airSuspensionActiveProfileValid;
    int m_airSuspensionActualNiveauValid;
    int m_airSuspensionTargetNiveauValid;
    int m_airSuspensionLiftVehicleValid;
    int m_airSuspensionSinkVehicleValid;
    int m_airSuspensionLoadingModeValid;
    int m_airSuspensionTrailerModeValid;
    int m_airSuspensionCarJackModeValid;
    int m_charismaAmbienceLightValid;
    int m_charismaActiveSeatValid;
    int m_charismaSteeringLightValid;
    int m_charismaSoundValid;
    int m_charismaBeltPretensionerValid;
    int m_charismaACCValid;
};

class CSPHCarSuspensionControlSA {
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
    virtual int session(unsigned id);
    void onEvent(unsigned id) __asm__("FUN_090bbbcc");

private:
    const CSPHCarSuspensionControlSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHCarSuspensionControlSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHCarSuspensionControlSAAttributes *m_attributes;
};

static inline CSPHCarSuspensionControlSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHCarSuspensionControlSAEvent *event = new CSPHCarSuspensionControlSAEvent(33, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(1239, sourceFile);
    return event;
}

void CSPHCarSuspensionControlSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(1230, sourceFile);
    CSPHCarSuspensionControlSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_charismaCapabilitiesValid;
        event->put(attributes()->m_charismaCapabilities);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaCapabilitiesUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_charismaDriveConceptValid;
        event->writeInt32(attributes()->m_charismaDriveConcept);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaDriveConceptUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 3);
        int valid = attributes()->m_charismaSteeringValid;
        event->writeInt32(attributes()->m_charismaSteering);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaSteeringUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 4);
        int valid = attributes()->m_charismaSuspensionControlValid;
        event->writeInt32(attributes()->m_charismaSuspensionControl);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaSuspensionControlUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 5);
        int valid = attributes()->m_charismaQuattroSportValid;
        event->writeInt32(attributes()->m_charismaQuattroSport);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaQuattroSportUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 6);
        int valid = attributes()->m_charismaActiveProfileValid;
        event->writeInt32(attributes()->m_charismaActiveProfile);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaActiveProfileUpdate, name(), 6, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 7);
        int valid = attributes()->m_charismaAmbienceLightValid;
        event->writeInt32(attributes()->m_charismaAmbienceLight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaAmbienceLightUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000010) {
        event->setType(2, 8);
        int valid = attributes()->m_charismaActiveSeatValid;
        event->writeInt32(attributes()->m_charismaActiveSeat);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaActiveSeatUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000011) {
        event->setType(2, 9);
        int valid = attributes()->m_charismaSteeringLightValid;
        event->writeInt32(attributes()->m_charismaSteeringLight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaSteeringLightUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000012) {
        event->setType(2, 10);
        int valid = attributes()->m_charismaSoundValid;
        event->writeInt32(attributes()->m_charismaSound);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaSoundUpdate, name(), 10, flag(valid));
    } else if (id == 0xc0000013) {
        event->setType(2, 11);
        int valid = attributes()->m_charismaBeltPretensionerValid;
        event->writeInt32(attributes()->m_charismaBeltPretensioner);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaBeltPretensionerUpdate, name(), 11, flag(valid));
    } else if (id == 0xc0000014) {
        event->setType(2, 12);
        int valid = attributes()->m_charismaACCValid;
        event->writeInt32(attributes()->m_charismaACC);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(charismaACCUpdate, name(), 12, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 13);
        int valid = attributes()->m_airSuspensionCapabilitiesValid;
        event->put(attributes()->m_airSuspensionCapabilities);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(airSuspensionCapabilitiesUpdate, name(), 13, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 14);
        int valid = attributes()->m_airSuspensionActiveProfileValid;
        event->writeInt32(attributes()->m_airSuspensionActiveProfile);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(airSuspensionActiveProfileUpdate, name(), 14, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 15);
        int valid = attributes()->m_airSuspensionActualNiveauValid;
        event->writeInt32(attributes()->m_airSuspensionActualNiveau);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(airSuspensionActualNiveauUpdate, name(), 15, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 16);
        int valid = attributes()->m_airSuspensionTargetNiveauValid;
        event->writeInt32(attributes()->m_airSuspensionTargetNiveau);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(airSuspensionTargetNiveauUpdate, name(), 16, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 17);
        int valid = attributes()->m_airSuspensionLiftVehicleValid;
        event->writeBool(attributes()->m_airSuspensionLiftVehicle);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(airSuspensionLiftVehicleUpdate, name(), 17, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 18);
        int valid = attributes()->m_airSuspensionSinkVehicleValid;
        event->writeBool(attributes()->m_airSuspensionSinkVehicle);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(airSuspensionSinkVehicleUpdate, name(), 18, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 19);
        int valid = attributes()->m_airSuspensionLoadingModeValid;
        event->writeBool(attributes()->m_airSuspensionLoadingMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(airSuspensionLoadingModeUpdate, name(), 19, flag(valid));
    } else if (id == 0xc000000d) {
        event->setType(2, 20);
        int valid = attributes()->m_airSuspensionTrailerModeValid;
        event->writeBool(attributes()->m_airSuspensionTrailerMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(airSuspensionTrailerModeUpdate, name(), 20, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 21);
        int valid = attributes()->m_airSuspensionCarJackModeValid;
        event->writeBool(attributes()->m_airSuspensionCarJackMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(airSuspensionCarJackModeUpdate, name(), 21, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(1592, sourceFile);
    if (!send(event))
        hbAssertFailed(1594, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(1601, sourceFile);
done:
    if (event)
        event->destroy();
}
