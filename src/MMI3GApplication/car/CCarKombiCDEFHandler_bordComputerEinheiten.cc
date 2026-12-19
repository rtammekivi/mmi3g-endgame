/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceBordComputerEinheiten __asm__("d_09cfe488");
extern const char s_09672cd8[];
extern const char s_09672ce8[];
extern const char s_09672cfc[];
extern const char s_09672d10[];
extern const char s_09672d20[];
extern const char s_09672d34[];
extern const char s_09672d44[];
extern const char s_09672d58[];
extern const char s_09672d68[];

struct SLanguageEntry {
    int name;
    int code;
    int id;
    int value;
};

extern const unsigned char languageCount __asm__("d_09674970");
extern SLanguageEntry languageTable[] __asm__("d_09cfe6e8");

extern unsigned int kombiFlags __asm__("d_09a3bb30");

int propByte(const void *element) __asm__("FUN_0809d03c");
int distanceName(int unit) __asm__("FUN_08864f5c");
int speedName(int unit) __asm__("FUN_0886503c");
int temperatureName(int unit) __asm__("FUN_08865068");
int volumeName(int unit) __asm__("FUN_08864ee0");
int consumptionName(int unit) __asm__("FUN_08865094");
int pressureName(int unit) __asm__("FUN_088650d8");
int languageName(int unit) __asm__("FUN_0886518c");
int clockFormatName(int unit) __asm__("FUN_08865160");
int dateFormatName(int unit) __asm__("FUN_0886511c");

struct SSettingsCapabilities {
    int date;
    int dateFormat;
    int clock;
    int clockFormat;
    int clockSource;
    int language;
    int temperatureUnit;
    int distanceUnit;
    int distanceSpeedUnit;
    int pressureUnit;
    int volumeUnit;
    int consumptionUnit;
};

class CCarKombiModel {
public:
    char *bordComputerEinheiten() __asm__("FUN_091f393a");
};

class CCarKombiService {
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
    virtual void updateDistanceUnit(const int &unit);
    virtual void updateSpeedUnit(const int &unit);
    virtual void updateTemperatureUnit(const int &unit);
    virtual void updateVolumeUnit(const int &unit);
    virtual void v17();
    virtual void v18();
    virtual void updateConsumptionUnit(const int &unit);
    virtual void updatePressureUnit(const int &unit);
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void updateLanguage(const SLanguageEntry &language);
    void setAttributeValid(int attribute) __asm__("FUN_0915625c");
    const int &distanceUnit() const { return m_distanceUnit; }
    const int &speedUnit() const { return m_speedUnit; }
    const int &volumeUnit() const { return m_volumeUnit; }
    const int &temperatureUnit() const { return m_temperatureUnit; }
    const int &consumptionUnit() const { return m_consumptionUnit; }
    const int &pressureUnit() const { return m_pressureUnit; }
    const int &language() const { return m_language; }
    const int &clockFormat() const { return m_clockFormat; }
    const int &dateFormat() const { return m_dateFormat; }

    char m_pad4[264];
    int m_distanceUnit;
    int m_speedUnit;
    int m_volumeUnit;
    int m_temperatureUnit;
    int m_consumptionUnit;
    int m_pressureUnit;
    int m_language;
    int m_clockFormat;
    int m_dateFormat;
    char m_pad130[40];
    SSettingsCapabilities m_settingsCapabilities;
};

class CCarKombiCDEFHandler {
public:
    void processStatusBordComputerEinheiten(int error) __asm__("FUN_0885f330");

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[8];
    int m_bordComputerEinheitenReceived;
};

void CCarKombiCDEFHandler::processStatusBordComputerEinheiten(int error)
{
    CHBTrace trace(&traceBordComputerEinheiten);
    if (error == 0) {
        m_bordComputerEinheitenReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->bordComputerEinheiten();
            for (unsigned char i = 0; i < languageCount; i++) {
                if (propByte(rec + 0x238) == languageTable[i].value) {
                    m_service->updateLanguage(languageTable[i]);
                    break;
                }
            }
            if (propByte(rec + 0x1a8) == 1)
                m_service->updateDistanceUnit(1);
            else
                m_service->updateDistanceUnit(0);
            if (propByte(rec + 0x1c0) == 1)
                m_service->updateSpeedUnit(1);
            else
                m_service->updateSpeedUnit(0);
            if (propByte(rec + 0x220) == 1)
                m_service->updateTemperatureUnit(1);
            else
                m_service->updateTemperatureUnit(0);
            if (propByte(rec + 0x1d8) == 1)
                m_service->updateVolumeUnit(1);
            else
                m_service->updateVolumeUnit(0);
            if (propByte(rec + 0x1f0) == 1)
                m_service->updateConsumptionUnit(1);
            else
                m_service->updateConsumptionUnit(0);
            if (propByte(rec + 0x208) == 1)
                m_service->updatePressureUnit(1);
            else
                m_service->updatePressureUnit(0);
            SSettingsCapabilities *caps = &m_service->m_settingsCapabilities;
            caps->dateFormat = 2;
            caps->clockFormat = 2;
            caps->language = 2;
            caps->temperatureUnit = 2;
            caps->distanceUnit = 2;
            caps->distanceSpeedUnit = 2;
            if ((kombiFlags >> 1) & 1)
                caps->pressureUnit = 0;
            else
                caps->pressureUnit = 2;
            caps->volumeUnit = 0;
            caps->consumptionUnit = 0;
            m_service->setAttributeValid(0xc0000013);
            trace.info(s_09672cd8, distanceName(m_service->distanceUnit()));
            trace.info(s_09672ce8, speedName(m_service->speedUnit()));
            trace.info(s_09672cfc, temperatureName(m_service->temperatureUnit()));
            trace.info(s_09672d10, volumeName(m_service->volumeUnit()));
            trace.info(s_09672d20, consumptionName(m_service->consumptionUnit()));
            trace.info(s_09672d34, pressureName(m_service->pressureUnit()));
            trace.info(s_09672d44, languageName(m_service->language()));
            trace.info(s_09672d58, clockFormatName(m_service->clockFormat()));
            trace.info(s_09672d68, dateFormatName(m_service->dateFormat()));
        }
    }
}
