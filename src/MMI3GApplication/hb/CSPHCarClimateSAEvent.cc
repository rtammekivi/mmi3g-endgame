/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CSPHCarClimateSAEventnwEj=0x0807e738 _ZN21CSPHCarClimateSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7e9a0");
extern const char sourceFile[] __asm__("s_09997aa4");
extern const char responseAUXTimerResponse[] __asm__("s_09999f24");
extern const char requestPopupResponse[] __asm__("s_09999f60");
extern const char cancelPopupResponse[] __asm__("s_09999f98");
extern const char aCConfigurationUpdate[] __asm__("s_09999fd0");
extern const char aCCapabilitiesUpdate[] __asm__("s_0999a00c");
extern const char aCTempFrontLeftUpdate[] __asm__("s_0999a044");
extern const char aCTempFrontRightUpdate[] __asm__("s_0999a080");
extern const char aCTempRearLeftUpdate[] __asm__("s_0999a0bc");
extern const char aCTempRearRightUpdate[] __asm__("s_0999a0f4");
extern const char aCTempMetricsUpdate[] __asm__("s_0999a130");
extern const char aCAirDistributionFrontLeftUpdate[] __asm__("s_0999a168");
extern const char aCAirDistributionFrontRightUpdate[] __asm__("s_0999a1ac");
extern const char aCAirDistributionRearLeftUpdate[] __asm__("s_0999a1f4");
extern const char aCAirDistributionRearRightUpdate[] __asm__("s_0999a238");
extern const char aCAirVolumeFrontLeftUpdate[] __asm__("s_0999a27c");
extern const char aCAirVolumeFrontRightUpdate[] __asm__("s_0999a2bc");
extern const char aCAirVolumeRearLeftUpdate[] __asm__("s_0999a2fc");
extern const char aCAirVolumeRearRightUpdate[] __asm__("s_0999a33c");
extern const char aCEconUpdate[] __asm__("s_0999a37c");
extern const char aCAircirculationUpdate[] __asm__("s_0999a3ac");
extern const char aCMiddleExhaustionUpdate[] __asm__("s_0999a3e8");
extern const char aCIndirectAirVentilationUpdate[] __asm__("s_0999a424");
extern const char aCSolarUpdate[] __asm__("s_0999a468");
extern const char aCSyncModeUpdate[] __asm__("s_0999a49c");
extern const char aCSetupInfoUpdate[] __asm__("s_0999a4d0");
extern const char aUXHeaterCapabilitiesUpdate[] __asm__("s_0999a508");
extern const char aUXAuxHeaterUpdate[] __asm__("s_0999a548");
extern const char aUXVentilationUpdate[] __asm__("s_0999a580");
extern const char aUXEnginePreHeaterUpdate[] __asm__("s_0999a5b8");
extern const char aUXHeaterUpdate[] __asm__("s_0999a5f4");
extern const char aUXQuickheaterUpdate[] __asm__("s_0999a628");
extern const char aUXOperationTimeUpdate[] __asm__("s_0999a660");
extern const char aUXTimerStatusUpdate[] __asm__("s_0999a69c");
extern const char sEATCapabilitiesUpdate[] __asm__("s_0999a6d4");
extern const char sEATHeaterFrontLeftUpdate[] __asm__("s_0999a710");
extern const char sEATHeaterFrontRightUpdate[] __asm__("s_0999a750");
extern const char sEATHeaterRearLeftUpdate[] __asm__("s_0999a790");
extern const char sEATHeaterRearRightUpdate[] __asm__("s_0999a7cc");
extern const char sEATVentilationFrontLeftUpdate[] __asm__("s_0999a80c");
extern const char sEATVentilationFrontRightUpdate[] __asm__("s_0999a850");
extern const char sEATVentilationRearLeftUpdate[] __asm__("s_0999a894");
extern const char sEATVentilationRearRightUpdate[] __asm__("s_0999a8d8");
extern const char aUXTimer1Update[] __asm__("s_0999a91c");
extern const char aUXTimer2Update[] __asm__("s_0999a950");
extern const char aUXTimer3Update[] __asm__("s_0999a984");
extern const char aCRequestPopupModeUpdate[] __asm__("s_0999a9b8");
extern const char aCStgONOffStateUpdate[] __asm__("s_0999a9f4");
extern const char aCTempMetricsRearUpdate[] __asm__("s_0999aa30");
extern const char unknownEvent[] __asm__("s_0999aa6c");

struct ACConfiguration {
    int m_0[3];
};

struct ACCapabilities {
    int m_0[26];
};

struct ACTempMetrics {
    int m_0[4];
};

struct ACAirVolumeFrontLeft {
    int m_0[3];
};

struct ACSetupInfo {
    int m_0[4];
};

struct AUXHeaterCapabilities {
    int m_0[7];
};

struct SEATCapabilities {
    int m_0[4];
};

struct AUXTimer1 {
    int m_0[5];
};

struct ACRequestPopupMode {
    int m_0[4];
};

struct CSPHCarClimateSAEvent {
    CSPHCarClimateSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void put(const AUXTimer1 &value) __asm__("FUN_090a07a0");
    void put(const ACConfiguration &value) __asm__("FUN_090a04b8");
    void put(const ACCapabilities &value) __asm__("FUN_090a03a4");
    void put(const ACTempMetrics &value) __asm__("FUN_090a0534");
    void put(const ACAirVolumeFrontLeft &value) __asm__("FUN_090a05cc");
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void put(const ACSetupInfo &value) __asm__("FUN_090a08c0");
    void put(const AUXHeaterCapabilities &value) __asm__("FUN_090a0648");
    void put(const SEATCapabilities &value) __asm__("FUN_090a0838");
    void put(const ACRequestPopupMode &value) __asm__("FUN_090a094c");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHCarClimateSAAttributes {
    char m_0[100];
    ACConfiguration m_aCConfiguration;
    ACCapabilities m_aCCapabilities;
    int m_aCTempFrontLeft;
    int m_aCTempFrontRight;
    int m_aCTempRearLeft;
    int m_aCTempRearRight;
    ACTempMetrics m_aCTempMetrics;
    int m_aCAirDistributionFrontLeft;
    int m_aCAirDistributionFrontRight;
    int m_aCAirDistributionRearLeft;
    int m_aCAirDistributionRearRight;
    ACAirVolumeFrontLeft m_aCAirVolumeFrontLeft;
    ACAirVolumeFrontLeft m_aCAirVolumeFrontRight;
    ACAirVolumeFrontLeft m_aCAirVolumeRearLeft;
    ACAirVolumeFrontLeft m_aCAirVolumeRearRight;
    int m_aCEcon;
    int m_aCAircirculation;
    int m_aCMiddleExhaustion;
    int m_aCIndirectAirVentilation;
    int m_aCSolar;
    int m_aCSyncMode;
    ACSetupInfo m_aCSetupInfo;
    AUXHeaterCapabilities m_aUXHeaterCapabilities;
    int m_aUXAuxHeater;
    int m_aUXVentilation;
    int m_aUXEnginePreHeater;
    int m_aUXHeater;
    int m_aUXQuickheater;
    int m_aUXOperationTime;
    int m_aUXTimerStatus;
    SEATCapabilities m_sEATCapabilities;
    int m_sEATHeaterFrontLeft;
    int m_sEATHeaterFrontRight;
    int m_sEATHeaterRearLeft;
    int m_sEATHeaterRearRight;
    int m_sEATVentilationFrontLeft;
    int m_sEATVentilationFrontRight;
    int m_sEATVentilationRearLeft;
    int m_sEATVentilationRearRight;
    AUXTimer1 m_aUXTimer1;
    AUXTimer1 m_aUXTimer2;
    AUXTimer1 m_aUXTimer3;
    ACRequestPopupMode m_aCRequestPopupMode;
    int m_aCStgONOffState;
    ACTempMetrics m_aCTempMetricsRear;
    int m_aCTempFrontLeftValid;
    int m_aCTempMetricsValid;
    int m_aCAirDistributionFrontLeftValid;
    int m_aCAirVolumeFrontLeftValid;
    int m_aCCapabilitiesValid;
    int m_aCTempFrontRightValid;
    int m_aCTempRearLeftValid;
    int m_aCTempRearRightValid;
    int m_aCAirDistributionFrontRightValid;
    int m_aCAirDistributionRearLeftValid;
    int m_aCAirDistributionRearRightValid;
    int m_aCAirVolumeFrontRightValid;
    int m_aCAirVolumeRearLeftValid;
    int m_aCAirVolumeRearRightValid;
    int m_sEATCapabilitiesValid;
    int m_aCEconValid;
    int m_aCAircirculationValid;
    int m_aCMiddleExhaustionValid;
    int m_aCIndirectAirVentilationValid;
    int m_aCSolarValid;
    int m_aUXHeaterValid;
    int m_aUXQuickheaterValid;
    int m_aUXHeaterCapabilitiesValid;
    int m_aUXOperationTimeValid;
    int m_aUXTimerStatusValid;
    int m_sEATHeaterFrontLeftValid;
    int m_sEATHeaterFrontRightValid;
    int m_sEATHeaterRearLeftValid;
    int m_sEATHeaterRearRightValid;
    int m_sEATVentilationFrontLeftValid;
    int m_sEATVentilationFrontRightValid;
    int m_sEATVentilationRearLeftValid;
    int m_sEATVentilationRearRightValid;
    int m_aCConfigurationValid;
    int m_aCSetupInfoValid;
    int m_aCSyncModeValid;
    int m_aUXAuxHeaterValid;
    int m_aUXVentilationValid;
    int m_aUXEnginePreHeaterValid;
    int m_aUXTimer1Valid;
    int m_aUXTimer2Valid;
    int m_aUXTimer3Valid;
    int m_aCRequestPopupModeValid;
    int m_aCStgONOffStateValid;
    int m_aCTempMetricsRearValid;
    char m_732[24];
    int m_responseAUXTimerResult;
    AUXTimer1 m_responseAUXTimerValue2;
    int m_requestPopupResult;
    int m_requestPopupValue2;
    int m_requestPopupValue3;
    int m_requestPopupValue4;
};

class CSPHCarClimateSA {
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
    void onEvent(unsigned id) __asm__("FUN_090a19e0");

private:
    const CSPHCarClimateSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHCarClimateSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHCarClimateSAAttributes *m_attributes;
};

static inline CSPHCarClimateSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHCarClimateSAEvent *event = new CSPHCarClimateSAEvent(30, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(2785, sourceFile);
    return event;
}

void CSPHCarClimateSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(2776, sourceFile);
    CSPHCarClimateSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(responseAUXTimerResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_responseAUXTimerResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->put(attributes()->m_responseAUXTimerValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000001) {
        trace.info(requestPopupResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_requestPopupResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_requestPopupValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_requestPopupValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_requestPopupValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(cancelPopupResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeInt32(attributes()->m_requestPopupResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_requestPopupValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_requestPopupValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_requestPopupValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000021) {
        event->setType(2, 1);
        int valid = attributes()->m_aCConfigurationValid;
        event->put(attributes()->m_aCConfiguration);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCConfigurationUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 2);
        int valid = attributes()->m_aCCapabilitiesValid;
        event->put(attributes()->m_aCCapabilities);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCCapabilitiesUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000000) {
        event->setType(2, 3);
        int valid = attributes()->m_aCTempFrontLeftValid;
        event->writeInt32(attributes()->m_aCTempFrontLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCTempFrontLeftUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 4);
        int valid = attributes()->m_aCTempFrontRightValid;
        event->writeInt32(attributes()->m_aCTempFrontRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCTempFrontRightUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 5);
        int valid = attributes()->m_aCTempRearLeftValid;
        event->writeInt32(attributes()->m_aCTempRearLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCTempRearLeftUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 6);
        int valid = attributes()->m_aCTempRearRightValid;
        event->writeInt32(attributes()->m_aCTempRearRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCTempRearRightUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 7);
        int valid = attributes()->m_aCTempMetricsValid;
        event->put(attributes()->m_aCTempMetrics);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCTempMetricsUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 8);
        int valid = attributes()->m_aCAirDistributionFrontLeftValid;
        event->writeInt32(attributes()->m_aCAirDistributionFrontLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCAirDistributionFrontLeftUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 9);
        int valid = attributes()->m_aCAirDistributionFrontRightValid;
        event->writeInt32(attributes()->m_aCAirDistributionFrontRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCAirDistributionFrontRightUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 10);
        int valid = attributes()->m_aCAirDistributionRearLeftValid;
        event->writeInt32(attributes()->m_aCAirDistributionRearLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCAirDistributionRearLeftUpdate, name(), 10, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 11);
        int valid = attributes()->m_aCAirDistributionRearRightValid;
        event->writeInt32(attributes()->m_aCAirDistributionRearRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCAirDistributionRearRightUpdate, name(), 11, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 12);
        int valid = attributes()->m_aCAirVolumeFrontLeftValid;
        event->put(attributes()->m_aCAirVolumeFrontLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCAirVolumeFrontLeftUpdate, name(), 12, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 13);
        int valid = attributes()->m_aCAirVolumeFrontRightValid;
        event->put(attributes()->m_aCAirVolumeFrontRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCAirVolumeFrontRightUpdate, name(), 13, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 14);
        int valid = attributes()->m_aCAirVolumeRearLeftValid;
        event->put(attributes()->m_aCAirVolumeRearLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCAirVolumeRearLeftUpdate, name(), 14, flag(valid));
    } else if (id == 0xc000000d) {
        event->setType(2, 15);
        int valid = attributes()->m_aCAirVolumeRearRightValid;
        event->put(attributes()->m_aCAirVolumeRearRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCAirVolumeRearRightUpdate, name(), 15, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 16);
        int valid = attributes()->m_aCEconValid;
        event->writeBool(attributes()->m_aCEcon);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCEconUpdate, name(), 16, flag(valid));
    } else if (id == 0xc0000010) {
        event->setType(2, 17);
        int valid = attributes()->m_aCAircirculationValid;
        event->writeBool(attributes()->m_aCAircirculation);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCAircirculationUpdate, name(), 17, flag(valid));
    } else if (id == 0xc0000011) {
        event->setType(2, 18);
        int valid = attributes()->m_aCMiddleExhaustionValid;
        event->writeInt32(attributes()->m_aCMiddleExhaustion);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCMiddleExhaustionUpdate, name(), 18, flag(valid));
    } else if (id == 0xc0000012) {
        event->setType(2, 19);
        int valid = attributes()->m_aCIndirectAirVentilationValid;
        event->writeBool(attributes()->m_aCIndirectAirVentilation);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCIndirectAirVentilationUpdate, name(), 19, flag(valid));
    } else if (id == 0xc0000013) {
        event->setType(2, 20);
        int valid = attributes()->m_aCSolarValid;
        event->writeBool(attributes()->m_aCSolar);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCSolarUpdate, name(), 20, flag(valid));
    } else if (id == 0xc0000023) {
        event->setType(2, 21);
        int valid = attributes()->m_aCSyncModeValid;
        event->writeInt32(attributes()->m_aCSyncMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCSyncModeUpdate, name(), 21, flag(valid));
    } else if (id == 0xc0000022) {
        event->setType(2, 22);
        int valid = attributes()->m_aCSetupInfoValid;
        event->put(attributes()->m_aCSetupInfo);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCSetupInfoUpdate, name(), 22, flag(valid));
    } else if (id == 0xc0000016) {
        event->setType(2, 23);
        int valid = attributes()->m_aUXHeaterCapabilitiesValid;
        event->put(attributes()->m_aUXHeaterCapabilities);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXHeaterCapabilitiesUpdate, name(), 23, flag(valid));
    } else if (id == 0xc0000024) {
        event->setType(2, 24);
        int valid = attributes()->m_aUXAuxHeaterValid;
        event->writeBool(attributes()->m_aUXAuxHeater);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXAuxHeaterUpdate, name(), 24, flag(valid));
    } else if (id == 0xc0000025) {
        event->setType(2, 25);
        int valid = attributes()->m_aUXVentilationValid;
        event->writeBool(attributes()->m_aUXVentilation);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXVentilationUpdate, name(), 25, flag(valid));
    } else if (id == 0xc0000026) {
        event->setType(2, 26);
        int valid = attributes()->m_aUXEnginePreHeaterValid;
        event->writeBool(attributes()->m_aUXEnginePreHeater);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXEnginePreHeaterUpdate, name(), 26, flag(valid));
    } else if (id == 0xc0000014) {
        event->setType(2, 27);
        int valid = attributes()->m_aUXHeaterValid;
        event->writeInt32(attributes()->m_aUXHeater);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXHeaterUpdate, name(), 27, flag(valid));
    } else if (id == 0xc0000015) {
        event->setType(2, 28);
        int valid = attributes()->m_aUXQuickheaterValid;
        event->writeInt32(attributes()->m_aUXQuickheater);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXQuickheaterUpdate, name(), 28, flag(valid));
    } else if (id == 0xc0000017) {
        event->setType(2, 29);
        int valid = attributes()->m_aUXOperationTimeValid;
        event->writeInt32(attributes()->m_aUXOperationTime);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXOperationTimeUpdate, name(), 29, flag(valid));
    } else if (id == 0xc0000018) {
        event->setType(2, 30);
        int valid = attributes()->m_aUXTimerStatusValid;
        event->writeInt32(attributes()->m_aUXTimerStatus);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXTimerStatusUpdate, name(), 30, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 31);
        int valid = attributes()->m_sEATCapabilitiesValid;
        event->put(attributes()->m_sEATCapabilities);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sEATCapabilitiesUpdate, name(), 31, flag(valid));
    } else if (id == 0xc0000019) {
        event->setType(2, 32);
        int valid = attributes()->m_sEATHeaterFrontLeftValid;
        event->writeInt32(attributes()->m_sEATHeaterFrontLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sEATHeaterFrontLeftUpdate, name(), 32, flag(valid));
    } else if (id == 0xc000001a) {
        event->setType(2, 33);
        int valid = attributes()->m_sEATHeaterFrontRightValid;
        event->writeInt32(attributes()->m_sEATHeaterFrontRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sEATHeaterFrontRightUpdate, name(), 33, flag(valid));
    } else if (id == 0xc000001b) {
        event->setType(2, 34);
        int valid = attributes()->m_sEATHeaterRearLeftValid;
        event->writeInt32(attributes()->m_sEATHeaterRearLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sEATHeaterRearLeftUpdate, name(), 34, flag(valid));
    } else if (id == 0xc000001c) {
        event->setType(2, 35);
        int valid = attributes()->m_sEATHeaterRearRightValid;
        event->writeInt32(attributes()->m_sEATHeaterRearRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sEATHeaterRearRightUpdate, name(), 35, flag(valid));
    } else if (id == 0xc000001d) {
        event->setType(2, 36);
        int valid = attributes()->m_sEATVentilationFrontLeftValid;
        event->writeInt32(attributes()->m_sEATVentilationFrontLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sEATVentilationFrontLeftUpdate, name(), 36, flag(valid));
    } else if (id == 0xc000001e) {
        event->setType(2, 37);
        int valid = attributes()->m_sEATVentilationFrontRightValid;
        event->writeInt32(attributes()->m_sEATVentilationFrontRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sEATVentilationFrontRightUpdate, name(), 37, flag(valid));
    } else if (id == 0xc000001f) {
        event->setType(2, 38);
        int valid = attributes()->m_sEATVentilationRearLeftValid;
        event->writeInt32(attributes()->m_sEATVentilationRearLeft);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sEATVentilationRearLeftUpdate, name(), 38, flag(valid));
    } else if (id == 0xc0000020) {
        event->setType(2, 39);
        int valid = attributes()->m_sEATVentilationRearRightValid;
        event->writeInt32(attributes()->m_sEATVentilationRearRight);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sEATVentilationRearRightUpdate, name(), 39, flag(valid));
    } else if (id == 0xc0000027) {
        event->setType(2, 40);
        int valid = attributes()->m_aUXTimer1Valid;
        event->put(attributes()->m_aUXTimer1);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXTimer1Update, name(), 40, flag(valid));
    } else if (id == 0xc0000028) {
        event->setType(2, 41);
        int valid = attributes()->m_aUXTimer2Valid;
        event->put(attributes()->m_aUXTimer2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXTimer2Update, name(), 41, flag(valid));
    } else if (id == 0xc0000029) {
        event->setType(2, 42);
        int valid = attributes()->m_aUXTimer3Valid;
        event->put(attributes()->m_aUXTimer3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aUXTimer3Update, name(), 42, flag(valid));
    } else if (id == 0xc000002a) {
        event->setType(2, 43);
        int valid = attributes()->m_aCRequestPopupModeValid;
        event->put(attributes()->m_aCRequestPopupMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCRequestPopupModeUpdate, name(), 43, flag(valid));
    } else if (id == 0xc000002b) {
        event->setType(2, 44);
        int valid = attributes()->m_aCStgONOffStateValid;
        event->writeBool(attributes()->m_aCStgONOffState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCStgONOffStateUpdate, name(), 44, flag(valid));
    } else if (id == 0xc000002c) {
        event->setType(2, 45);
        int valid = attributes()->m_aCTempMetricsRearValid;
        event->put(attributes()->m_aCTempMetricsRear);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aCTempMetricsRearUpdate, name(), 45, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(3595, sourceFile);
    if (!send(event))
        hbAssertFailed(3597, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(3604, sourceFile);
done:
    if (event)
        event->destroy();
}
