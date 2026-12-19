/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceUnitMaster __asm__("d_09cfe5ac");
extern const char sUnitMasterRecord[] __asm__("s_09673e34");
extern const char sUnitMaster[] __asm__("s_09673e68");
extern const char sUnitMasterLanguage[] __asm__("s_09673e80");
extern const char sUnitMasterTemperatureUnit[] __asm__("s_09673e90");
extern const char sUnitMasterDistanceUnit[] __asm__("s_09673ea4");
extern const char sUnitMasterSpeedUnit[] __asm__("s_09673eb8");
extern const char sUnitMasterPressureUnit[] __asm__("s_09673ec8");
extern const char sUnitMasterVolumeUnit[] __asm__("s_09673edc");
extern const char sUnitMasterConsumptionUnit[] __asm__("s_09673eec");
extern const char sUnitMasterClockFormat[] __asm__("s_09673f00");
extern const char sUnitMasterDateFormat[] __asm__("s_09673f10");

struct SLanguageEntry {
    int name;
    int code;
    int id;
    int value;
};

extern const unsigned char languageCount __asm__("d_09674970");
extern SLanguageEntry languageTable[] __asm__("d_09cfe6e8");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *unitBits(const void *element) __asm__("FUN_0809baa4");
const char *speedName(int unit) __asm__("FUN_0886503c");
const char *temperatureName(int unit) __asm__("FUN_08865068");
const char *volumeName(int unit) __asm__("FUN_08864ee0");
const char *consumptionName(int unit) __asm__("FUN_08865094");
const char *pressureName(int unit) __asm__("FUN_088650d8");
const char *languageName(int unit) __asm__("FUN_0886518c");
const char *clockFormatName(int unit) __asm__("FUN_08865160");
const char *dateFormatName(int unit) __asm__("FUN_0886511c");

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

void dumpSettingsCapabilities(const char *where, const SSettingsCapabilities &caps) __asm__("FUN_08865a24");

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
    virtual void v17(const int &unit);
    virtual void v18(const int &unit);
    virtual void updateConsumptionUnit(const int &unit);
    virtual void updatePressureUnit(const int &unit);
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void updateLanguage(const SLanguageEntry &language);
    void setAttributeValid(int attribute) __asm__("FUN_0915625c");
    const int &speedUnit() const { return m_speedUnit; }
    const int &volumeUnit() const { return m_volumeUnit; }
    const int &temperatureUnit() const { return m_temperatureUnit; }
    const int &clockFormat() const { return m_clockFormat; }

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

class CCarKombiModel;

char *unitMasterRecord(CCarKombiModel *model) __asm__("FUN_091e4646");

class CCarKombiBAPHandler {
public:
    void processStatusUnitMaster(int pos, int error) __asm__("FUN_08863358");
    int handleBit(unsigned char *which, unsigned char e) __asm__("FUN_08862f6c");
    int dispatchBit(unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088632e8");
    int dispatchUnit(char *rec, unsigned int idx);

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[12];
    int m_unitMasterReceived;
    char m_pad44[44];
    unsigned char m_unitMaster;
};

inline int CCarKombiBAPHandler::dispatchUnit(char *rec, unsigned int idx)
{
    const SBits *bits = unitBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchBit(&m_unitMaster, idx, bits, e);
}

static inline int isUnitPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

void CCarKombiBAPHandler::processStatusUnitMaster(int pos, int error)
{
    CHBTrace trace(&traceUnitMaster);
    if (error == 0) {
        char *rec = unitMasterRecord(m_model);
        trace.info(sUnitMasterRecord, pos);
        m_unitMasterReceived = 1;
        if (m_service) {
            if ((unsigned int)(pos + 1) <= 2) {
                SSettingsCapabilities *caps = &m_service->m_settingsCapabilities;
                unsigned char e = propByte(rec + 0x1f0);
                handleBit(&m_unitMaster, e);
                caps->dateFormat = dispatchUnit(rec, 29);
                caps->clockFormat = dispatchUnit(rec, 29);
                caps->language = dispatchUnit(rec, 24);
                caps->temperatureUnit = dispatchUnit(rec, 25);
                caps->distanceUnit = dispatchUnit(rec, 26);
                caps->distanceSpeedUnit = dispatchUnit(rec, 26);
                caps->pressureUnit = dispatchUnit(rec, 27);
                caps->volumeUnit = dispatchUnit(rec, 28);
                caps->consumptionUnit = dispatchUnit(rec, 30);
                m_service->setAttributeValid(0xc0000013);
                dumpSettingsCapabilities(sUnitMaster, *caps);
            }
            if (isUnitPos(pos, 4)) {
                trace.info(sUnitMasterLanguage, propByte(rec + 0x238));
                for (unsigned char i = 0; i < languageCount; i++) {
                    if (propByte(rec + 0x238) == languageTable[i].id) {
                        m_service->updateLanguage(languageTable[i]);
                        break;
                    }
                }
            }
            if (isUnitPos(pos, 5)) {
                if (propByte(rec + 0x250) == 1)
                    m_service->updateDistanceUnit(1);
                else
                    m_service->updateDistanceUnit(0);
                trace.info(sUnitMasterTemperatureUnit, speedName(m_service->speedUnit()));
            }
            if (isUnitPos(pos, 6)) {
                if (propByte(rec + 0x268) == 1)
                    m_service->updateSpeedUnit(1);
                else
                    m_service->updateSpeedUnit(0);
                trace.info(sUnitMasterDistanceUnit, temperatureName(m_service->temperatureUnit()));
            }
            if (isUnitPos(pos, 7)) {
                if (propByte(rec + 0x280) == 1)
                    m_service->updateTemperatureUnit(1);
                else
                    m_service->updateTemperatureUnit(0);
                trace.info(sUnitMasterSpeedUnit, volumeName(m_service->volumeUnit()));
            }
            if (isUnitPos(pos, 8)) {
                int unit = 0;
                switch (propByte(rec + 0x298)) {
                case 1:
                    unit = 1;
                    break;
                case 2:
                    unit = 2;
                    break;
                }
                m_service->updateVolumeUnit(unit);
                trace.info(sUnitMasterPressureUnit, consumptionName(unit));
            }
            if (isUnitPos(pos, 9)) {
                int unit = 0;
                switch (propByte(rec + 0x2b0)) {
                case 1:
                    unit = 1;
                    break;
                case 2:
                    unit = 2;
                    break;
                }
                m_service->v17(unit);
                trace.info(sUnitMasterVolumeUnit, pressureName(unit));
            }
            if (isUnitPos(pos, 12)) {
                int unit = 2;
                switch (propByte(rec + 0x2f8)) {
                case 0:
                    unit = 0;
                    break;
                case 1:
                    unit = 1;
                    break;
                case 3:
                    unit = 3;
                    break;
                }
                m_service->v18(unit);
                trace.info(sUnitMasterConsumptionUnit, languageName(unit));
            }
            if (isUnitPos(pos, 11)) {
                if (propByte(rec + 0x2e0) == 1)
                    m_service->updateConsumptionUnit(1);
                else
                    m_service->updateConsumptionUnit(0);
                trace.info(sUnitMasterClockFormat, clockFormatName(m_service->clockFormat()));
            }
            if (isUnitPos(pos, 10)) {
                int unit = 0;
                switch (propByte(rec + 0x2c8)) {
                case 0:
                    unit = 0;
                    break;
                case 1:
                    unit = 1;
                    break;
                case 2:
                    unit = 2;
                    break;
                }
                m_service->updatePressureUnit(unit);
                trace.info(sUnitMasterDateFormat, dateFormatName(unit));
            }
        }
    }
}
