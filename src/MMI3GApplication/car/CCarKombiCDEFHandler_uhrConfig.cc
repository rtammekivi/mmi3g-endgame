/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceUhrConfig __asm__("d_09cfe464");
extern const char s_09672e9c[];

int propInt(const void *element) __asm__("FUN_0809e6ec");
int propByte(const void *element) __asm__("FUN_0809d03c");

struct SClockModus {
    int clockSource;
    int quarzAvailable;
    int quarzOk;
    int radioClockAvailable;
    int radioReceiveOk;
    int gpsClockAvailable;
    int gpsClockReceiveOk;
};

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

void traceClockModus(const char *where, const SClockModus &modus) __asm__("FUN_08865548");

class CCarKombiModel {
public:
    char *uhrConfig() __asm__("FUN_091f3976");
};

class CCarKombiService {
public:
    void setAttributeValid(int attribute) __asm__("FUN_0915625c");

    char m_pad0[160];
    SClockModus m_clockModus;
    char m_pad188[156];
    SSettingsCapabilities m_settingsCapabilities;
};

class CCarKombiCDEFHandler {
public:
    void processStatusUhrConfig(int error) __asm__("FUN_0885fc7c");

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[20];
    int m_uhrConfigReceived;
};

void CCarKombiCDEFHandler::processStatusUhrConfig(int error)
{
    CHBTrace trace(&traceUhrConfig);
    if (error == 0) {
        m_uhrConfigReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->uhrConfig();
            SClockModus *modus = &m_service->m_clockModus;
            switch ((unsigned int)propByte(rec + 0x1a8)) {
            case 0:
                modus->clockSource = 0;
                break;
            case 1:
                modus->clockSource = 1;
                break;
            case 2:
                modus->clockSource = 2;
                break;
            case 3:
                modus->clockSource = 3;
                break;
            }
            modus->gpsClockAvailable = propInt(rec + 0x210);
            modus->gpsClockReceiveOk = propInt(rec + 0x224);
            modus->quarzAvailable = propInt(rec + 0x1c0);
            modus->quarzOk = propInt(rec + 0x1d4);
            modus->radioClockAvailable = propInt(rec + 0x1e8);
            modus->radioReceiveOk = propInt(rec + 0x1fc);
            m_service->setAttributeValid(0xc0000004);
            traceClockModus(s_09672e9c, *modus);
            SSettingsCapabilities *caps = &m_service->m_settingsCapabilities;
            if (modus->gpsClockAvailable != 0 || modus->quarzAvailable != 0 || modus->radioClockAvailable != 0) {
                unsigned char sources = 0;
                if (modus->gpsClockAvailable)
                    sources = 1;
                if (modus->quarzAvailable)
                    sources++;
                if (modus->radioClockAvailable)
                    sources++;
                if (sources > 1)
                    caps->clockSource = 2;
                else
                    caps->clockSource = 0;
            } else {
                caps->clockSource = 0;
            }
            m_service->setAttributeValid(0xc0000013);
        }
    }
}
