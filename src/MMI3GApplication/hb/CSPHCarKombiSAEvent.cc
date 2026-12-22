/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSPHCarKombiSAEventnwEj=0x0807e738 _ZN19CSPHCarKombiSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7eb80");
extern const char sourceFile[] __asm__("s_0999f574");
extern const char sIAServiceDataUpdate[] __asm__("s_099a05f8");
extern const char sIAOilInspectionUpdate[] __asm__("s_099a0630");
extern const char clockDateUpdate[] __asm__("s_099a066c");
extern const char clockTimeUpdate[] __asm__("s_099a06a0");
extern const char clockSourceUpdate[] __asm__("s_099a06d4");
extern const char bCDisplayUpdate[] __asm__("s_099a070c");
extern const char bCWarningVelocityUpdate[] __asm__("s_099a0740");
extern const char shiftUpIndicationStatusUpdate[] __asm__("s_099a077c");
extern const char languageUpdate[] __asm__("s_099a07c0");
extern const char temperatureUnitUpdate[] __asm__("s_099a07f4");
extern const char distanceUnitUpdate[] __asm__("s_099a0830");
extern const char distanceSpeedUnitUpdate[] __asm__("s_099a0868");
extern const char pressureUnitUpdate[] __asm__("s_099a08a4");
extern const char volumeUnitUpdate[] __asm__("s_099a08dc");
extern const char consumptionUnitUpdate[] __asm__("s_099a0910");
extern const char clockFormatUpdate[] __asm__("s_099a094c");
extern const char dateFormatUpdate[] __asm__("s_099a0984");
extern const char bCCapabilitiesUpdate[] __asm__("s_099a09b8");
extern const char sIACapabilitiesUpdate[] __asm__("s_099a09f0");
extern const char settingsCapabilitesUpdate[] __asm__("s_099a0a2c");
extern const char bCDisplayMenueCapabilitiesUpdate[] __asm__("s_099a0a6c");
extern const char bCLangaugeUpdate[] __asm__("s_099a0ab0");
extern const char clockDateByUserIsChangedUpdate[] __asm__("s_099a0ae4");
extern const char unknownEvent[] __asm__("s_099a0b28");

struct SIAServiceData {
    int m_0[5];
};

struct SIAOilInspection {
    int m_0[5];
};

struct ClockDate {
    int m_0[1];
};

struct ClockTime {
    int m_0[2];
};

struct ClockSource {
    int m_0[7];
};

struct BCDisplay {
    int m_0[16];
};

struct BCWarningVelocity {
    int m_0[3];
};

struct BCCapabilities {
    int m_0[4];
};

struct SIACapabilities {
    int m_0[6];
};

struct SettingsCapabilites {
    int m_0[12];
};

struct BCDisplayMenueCapabilities {
    int m_0[16];
};

struct CSPHCarKombiSAEvent {
    CSPHCarKombiSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void put(const SIAServiceData &value) __asm__("FUN_090ae52c");
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void put(const SIAOilInspection &value) __asm__("FUN_090ae5d0");
    void put(const ClockDate &value) __asm__("FUN_090ae78c");
    void put(const ClockTime &value) __asm__("FUN_090ae8c0");
    void put(const ClockSource &value) __asm__("FUN_090ae970");
    void put(const BCDisplay &value) __asm__("FUN_090aeb80");
    void put(const BCWarningVelocity &value) __asm__("FUN_090aee64");
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void put(const BCCapabilities &value) __asm__("FUN_090aeee8");
    void put(const SIACapabilities &value) __asm__("FUN_090aef70");
    void put(const SettingsCapabilites &value) __asm__("FUN_090af01c");
    void put(const BCDisplayMenueCapabilities &value) __asm__("FUN_090af124");
    void putString(const CHBString &value) __asm__("FUN_08700aa8");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHCarKombiSAAttributes {
    char m_0[100];
    SIAServiceData m_sIAServiceData;
    SIAOilInspection m_sIAOilInspection;
    ClockDate m_clockDate;
    ClockTime m_clockTime;
    ClockSource m_clockSource;
    BCDisplay m_bCDisplay;
    BCWarningVelocity m_bCWarningVelocity;
    int m_shiftUpIndicationStatus;
    int m_language;
    int m_temperatureUnit;
    int m_distanceUnit;
    int m_distanceSpeedUnit;
    int m_pressureUnit;
    int m_volumeUnit;
    int m_consumptionUnit;
    int m_clockFormat;
    int m_dateFormat;
    BCCapabilities m_bCCapabilities;
    SIACapabilities m_sIACapabilities;
    SettingsCapabilites m_settingsCapabilites;
    BCDisplayMenueCapabilities m_bCDisplayMenueCapabilities;
    CHBString m_bCLangauge;
    int m_clockDateByUserIsChanged;
    int m_sIAServiceDataValid;
    int m_sIAOilInspectionValid;
    int m_clockDateValid;
    int m_clockTimeValid;
    int m_clockSourceValid;
    int m_bCDisplayValid;
    int m_languageValid;
    int m_temperatureUnitValid;
    int m_bCWarningVelocityValid;
    int m_shiftUpIndicationStatusValid;
    int m_distanceUnitValid;
    int m_distanceSpeedUnitValid;
    int m_pressureUnitValid;
    int m_volumeUnitValid;
    int m_consumptionUnitValid;
    int m_clockFormatValid;
    int m_dateFormatValid;
    int m_bCCapabilitiesValid;
    int m_sIACapabilitiesValid;
    int m_settingsCapabilitesValid;
    int m_bCDisplayMenueCapabilitiesValid;
    int m_bCLangaugeValid;
    int m_clockDateByUserIsChangedValid;
};

class CSPHCarKombiSA {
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
    void onEvent(unsigned id) __asm__("FUN_090afbb0");

private:
    const CSPHCarKombiSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHCarKombiSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHCarKombiSAAttributes *m_attributes;
};

static inline CSPHCarKombiSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHCarKombiSAEvent *event = new CSPHCarKombiSAEvent(51, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(2496, sourceFile);
    return event;
}

void CSPHCarKombiSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(2487, sourceFile);
    CSPHCarKombiSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_sIAServiceDataValid;
        event->put(attributes()->m_sIAServiceData);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sIAServiceDataUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_sIAOilInspectionValid;
        event->put(attributes()->m_sIAOilInspection);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sIAOilInspectionUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 3);
        int valid = attributes()->m_clockDateValid;
        event->put(attributes()->m_clockDate);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(clockDateUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 4);
        int valid = attributes()->m_clockTimeValid;
        event->put(attributes()->m_clockTime);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(clockTimeUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 5);
        int valid = attributes()->m_clockSourceValid;
        event->put(attributes()->m_clockSource);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(clockSourceUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 6);
        int valid = attributes()->m_bCDisplayValid;
        event->put(attributes()->m_bCDisplay);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(bCDisplayUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 7);
        int valid = attributes()->m_bCWarningVelocityValid;
        event->put(attributes()->m_bCWarningVelocity);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(bCWarningVelocityUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 8);
        int valid = attributes()->m_shiftUpIndicationStatusValid;
        event->writeBool(attributes()->m_shiftUpIndicationStatus);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(shiftUpIndicationStatusUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 9);
        int valid = attributes()->m_languageValid;
        event->writeInt32(attributes()->m_language);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(languageUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 10);
        int valid = attributes()->m_temperatureUnitValid;
        event->writeInt32(attributes()->m_temperatureUnit);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(temperatureUnitUpdate, name(), 10, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 11);
        int valid = attributes()->m_distanceUnitValid;
        event->writeInt32(attributes()->m_distanceUnit);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(distanceUnitUpdate, name(), 11, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 12);
        int valid = attributes()->m_distanceSpeedUnitValid;
        event->writeInt32(attributes()->m_distanceSpeedUnit);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(distanceSpeedUnitUpdate, name(), 12, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 13);
        int valid = attributes()->m_pressureUnitValid;
        event->writeInt32(attributes()->m_pressureUnit);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(pressureUnitUpdate, name(), 13, flag(valid));
    } else if (id == 0xc000000d) {
        event->setType(2, 14);
        int valid = attributes()->m_volumeUnitValid;
        event->writeInt32(attributes()->m_volumeUnit);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(volumeUnitUpdate, name(), 14, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 15);
        int valid = attributes()->m_consumptionUnitValid;
        event->writeInt32(attributes()->m_consumptionUnit);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(consumptionUnitUpdate, name(), 15, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 16);
        int valid = attributes()->m_clockFormatValid;
        event->writeInt32(attributes()->m_clockFormat);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(clockFormatUpdate, name(), 16, flag(valid));
    } else if (id == 0xc0000010) {
        event->setType(2, 17);
        int valid = attributes()->m_dateFormatValid;
        event->writeInt32(attributes()->m_dateFormat);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(dateFormatUpdate, name(), 17, flag(valid));
    } else if (id == 0xc0000011) {
        event->setType(2, 18);
        int valid = attributes()->m_bCCapabilitiesValid;
        event->put(attributes()->m_bCCapabilities);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(bCCapabilitiesUpdate, name(), 18, flag(valid));
    } else if (id == 0xc0000012) {
        event->setType(2, 19);
        int valid = attributes()->m_sIACapabilitiesValid;
        event->put(attributes()->m_sIACapabilities);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sIACapabilitiesUpdate, name(), 19, flag(valid));
    } else if (id == 0xc0000013) {
        event->setType(2, 20);
        int valid = attributes()->m_settingsCapabilitesValid;
        event->put(attributes()->m_settingsCapabilites);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(settingsCapabilitesUpdate, name(), 20, flag(valid));
    } else if (id == 0xc0000014) {
        event->setType(2, 21);
        int valid = attributes()->m_bCDisplayMenueCapabilitiesValid;
        event->put(attributes()->m_bCDisplayMenueCapabilities);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(bCDisplayMenueCapabilitiesUpdate, name(), 21, flag(valid));
    } else if (id == 0xc0000015) {
        event->setType(2, 22);
        int valid = attributes()->m_bCLangaugeValid;
        event->putString(attributes()->m_bCLangauge);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(bCLangaugeUpdate, name(), 22, flag(valid));
    } else if (id == 0xc0000016) {
        event->setType(2, 23);
        int valid = attributes()->m_clockDateByUserIsChangedValid;
        event->writeBool(attributes()->m_clockDateByUserIsChanged);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(clockDateByUserIsChangedUpdate, name(), 23, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(2881, sourceFile);
    if (!send(event))
        hbAssertFailed(2883, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(2890, sourceFile);
done:
    if (event)
        event->destroy();
}
