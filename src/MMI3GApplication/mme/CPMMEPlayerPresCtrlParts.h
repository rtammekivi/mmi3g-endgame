#ifndef CPMMEPLAYERPRESCTRLPARTS_H
#define CPMMEPLAYERPRESCTRLPARTS_H

#pragma interface

#include "CPMMEPresCtrlParts.h"

class CHBTimer;

struct STimerEvent {
    int m_0[5];
    CHBTimer *timer;
};

class COnOffProxy {
public:
    void release() __asm__("FUN_0876b6c8");
};

struct SMmeNotification {
    const unsigned &data() const { return id; }

    int m_0[7];
    unsigned id;
};

class CMmeRipProxy {
public:
    const int &eventState() const { return m_224; }
    const int &event() const { return m_248; }

private:
    char m_0[224];
    int m_224;
    char m_228[248 - 228];
    int m_248;
};

class CSwdlProxy {
public:
    void release() __asm__("FUN_08768860");
};

class CMmeDvdZone {
public:
    void release() __asm__("FUN_08458f08");
};

class CMmeZone {
public:
    void release() __asm__("FUN_08461f9c");
};

struct SMediaPosition {
    unsigned long long deviceID;
    unsigned mediumID;
    CPlaylistEntryList folderPath;
};

struct SPlayedEntry {
    unsigned long long entryID;
    int time;
};

class CPMediaPlayerModelBase {
public:
    virtual ~CPMediaPlayerModelBase();
    virtual void modelSlot0();
    virtual void modelSlot1();
    virtual void modelSlot2();
    virtual void modelSlot3();
    virtual void modelSlot4();
    virtual void updatePlaybackState(const int &state);
    virtual void modelSlot6();
    virtual void modelSlot7();
    virtual void modelSlot8();
    virtual void modelSlot9();
    virtual void modelSlot10();
    virtual void modelSlot11();
    virtual void modelSlot12();
    virtual void modelSlot13();
    virtual void modelSlot14();
    virtual void modelSlot15();
    virtual void modelSlot16();
    virtual void modelSlot17();
    virtual void modelSlot18();
    virtual void modelSlot19();
    virtual void modelSlot20();
    virtual void modelSlot21();
    virtual void modelSlot22();
    virtual void modelSlot23();
    virtual void modelSlot24();
    virtual void modelSlot25();
    virtual void modelSlot26();
    virtual void modelSlot27();
    virtual void modelSlot28();
    virtual void modelSlot29();
    virtual void modelSlot30();
    virtual void modelSlot31();
    virtual void modelSlot32();
    virtual void modelSlot33();
    virtual void modelSlot34();
    virtual void modelSlot35();
    virtual void modelSlot36();
    virtual void requestChangeActiveMedia(const unsigned long long &deviceID, const unsigned &mediumID);
    virtual void modelSlot38();
    virtual void modelSlot39();
    virtual void modelSlot40();
    virtual void modelSlot41();
    virtual void modelSlot42();
    virtual void modelSlot43();
    virtual void modelSlot44();
    virtual void modelSlot45();
    virtual void modelSlot46();
    virtual void modelSlot47();
    virtual void modelSlot48();
    virtual void modelSlot49();
    virtual void modelSlot50();
    virtual void modelSlot51();
    virtual void modelSlot52();
    virtual void modelSlot53();
    virtual void modelSlot54();
    virtual void modelSlot55();
    virtual void modelSlot56();
    virtual void modelSlot57();
    virtual void modelSlot58();
    virtual void modelSlot59();
    virtual void modelSlot60();
    virtual void modelSlot61();
    virtual void modelSlot62();
    virtual void modelSlot63();
    virtual void resetFactorySettingsDone(const int &kind, const int &result);
    virtual void modelSlot65();
    virtual void modelSlot66();
    virtual void modelSlot67();
    virtual void modelSlot68();
    virtual void modelSlot69();
    virtual void modelSlot70();
    virtual void modelSlot71();
    virtual void modelSlot72();
    virtual void modelSlot73();
    virtual void modelSlot74();
    virtual void modelSlot75();
    virtual void modelSlot76();
    virtual void modelSlot77();
    virtual void modelSlot78();
    virtual void modelSlot79();
    virtual void modelSlot80();
    virtual void modelSlot81();
    virtual void modelSlot82();
    virtual void modelSlot83();
    virtual void modelSlot84();
    virtual void modelSlot85();
    virtual void modelSlot86();
    virtual void modelSlot87();
    virtual void modelSlot88();
    virtual void modelSlot89();
    virtual void modelSlot90();
    virtual void modelSlot91();
    virtual void modelSlot92();
    virtual void modelSlot93();
    virtual void modelSlot94();
    virtual void modelSlot95();
    virtual void modelSlot96();
    virtual void modelSlot97();
    virtual void modelSlot98();
    virtual void modelSlot99();
    virtual void modelSlot100();
    virtual void modelSlot101();
    virtual void modelSlot102();
    virtual void modelSlot103();
    virtual void modelSlot104();
    virtual void modelSlot105();
    virtual void modelSlot106();
    virtual void modelSlot107();
    virtual void modelSlot108();
    virtual void modelSlot109();
    virtual void modelSlot110();
    virtual void modelSlot111();
    virtual void modelSlot112();
    virtual void modelSlot113();
    virtual void modelSlot114();
    virtual void modelSlot115();
    virtual void modelSlot116();
    virtual void modelSlot117();
    virtual void modelSlot118();
    virtual int setMediaChangeAllowed(int allowed);
    virtual void modelSlot120();
    virtual void modelSlot121();
    void notify(unsigned id) __asm__("FUN_091832a8");
    const int &browseMode() const { return m_modelBrowseMode; }
    const int &contentFilter() const { return m_modelContentFilter; }
    const SMediaPosition &position() const { return m_position; }
    const SPlayedEntry &playedEntry() const { return m_playedEntry; }

protected:
    char m_4[0x6c - 4];
    int m_modelBrowseMode;
    int m_modelContentFilter;
    char m_116[0x7c - 0x74];
    SMediaPosition m_position;
    char m_176[0xd8 - 0xb0];
    CMediaEntryList m_media;
    char m_260[0x170 - 0x104];
    SPlayedEntry m_playedEntry;
    char m_380[0x1f8 - 0x17c];
    int m_browseModeState;
    int m_contentFilterState;
    char m_512[0x208 - 0x200];
    int m_mediumState;
    int m_folderPathState;
    char m_528[0x220 - 0x210];
    int m_playedEntryState;
    char m_548[608 - 0x224];
};

class CHBComponentBase {
public:
    virtual ~CHBComponentBase();

private:
    char m_4[16];
};

class CAudioManagementListener {
public:
    virtual ~CAudioManagementListener();
    virtual void audioSlot0();

private:
    char m_4[12];
};

class CTIMDeviceListener {
public:
    virtual ~CTIMDeviceListener();
    virtual void timSlot0();

private:
    char m_4[12];
};

class CTemperatureListener {
public:
    virtual ~CTemperatureListener();
    virtual void temperatureSlot0();
    virtual void temperatureSlot1();
    virtual void temperatureSlot2();
    virtual void temperatureSlot3();
    virtual void temperatureSlot4();
    virtual void temperatureSlot5();
    virtual void temperatureSlot6();
    virtual void temperatureSlot7();
};

class CPMMEVideoListener {
public:
    virtual ~CPMMEVideoListener();
    virtual void videoSlot0();
    virtual void videoSlot1();
    virtual void videoSlot2();
    virtual void videoSlot3();
    virtual void videoSlot4();
    virtual void videoSlot5();
    virtual void videoSlot6();
    virtual void videoSlot7();
    virtual void videoSlot8();
    virtual void videoSlot9();

private:
    char m_4[128];
};

class CSGOnOffListener {
public:
    virtual ~CSGOnOffListener();
    virtual void onOffSlot0();

private:
    char m_4[12];
};

class CDisplayListener {
public:
    virtual ~CDisplayListener();
    virtual void displaySlot0();
};

class CTimerListener {
public:
    virtual void timerSlot0();
};

class CMmePlaybackListener {
public:
    virtual ~CMmePlaybackListener();
    virtual void playbackSlot0();

private:
    char m_4[12];
};

class CMmeDvdListener {
public:
    virtual ~CMmeDvdListener();
    virtual void dvdSlot0();

private:
    char m_4[12];
};

class CPlayerErrorObserver {
public:
    virtual ~CPlayerErrorObserver();
    virtual void errorSlot0();
    virtual void errorSlot1();
    virtual void errorSlot2();
    virtual void errorSlot3();
    virtual void setLauncherReady(const int &ready);
    virtual void errorSlot5();
    virtual void errorSlot6();
    virtual void errorSlot7();

private:
    char m_4[104];
};

class CSwdlClientBase {
public:
    virtual ~CSwdlClientBase();
    virtual void swdlSlot0();

private:
    char m_4[20];
};

class CPMMETemperature {
public:
    ~CPMMETemperature();

private:
    char m_0[196];
};

class CDisplayable {
public:
    ~CDisplayable();

private:
    char m_0[124];
};

struct SLastMode {
    SLastMode() {}
    ~SLastMode();

    unsigned long long deviceID;
    unsigned long long mediumID;
    long long time;
    unsigned long long entryID;
    long long tracksessionID;
    int browseMode;
    int entryCount;
    int contentFilter;
    int startup;
    CHBString fileName;
    CHBString serialNumber;
    CPlaylistEntryList folderPath;
};

class CPMMEPlayerLastModesManager {
public:
    ~CPMMEPlayerLastModesManager();
    void dump() const __asm__("FUN_087b2e2c");
    void clear() __asm__("FUN_087b48a8");
    void remove(const unsigned long long &deviceID, const unsigned long long &mediumID, const CHBString &serialNumber,
                int slotType) __asm__("FUN_087b3478");
    void store(const SLastMode &lastMode) __asm__("FUN_087b399c");
    void save() __asm__("FUN_087b338c");
    SLastMode getLastMode(const unsigned long long &deviceID, const unsigned long long &mediumID,
                          const CHBString &serialNumber, const int &disabled) __asm__("FUN_087b3bbc");

private:
    char m_0[256];
};

class CPMMEEjectHandler {
public:
    ~CPMMEEjectHandler();

private:
    char m_0[220];
};

class CPMMEMediaModel {
public:
    ~CPMMEMediaModel();

private:
    char m_0[28];
};

class CPMMEPauseState {
public:
    ~CPMMEPauseState();
    void set(int value) __asm__("FUN_087ae884");
    void reset() __asm__("FUN_087b086c");
    int isEstablished(const unsigned &mediumID) __asm__("FUN_087ae740");
    void pause() __asm__("FUN_087ae6d4");
    long long tracksessionID() __asm__("FUN_087ae6ac");

private:
    char m_0[252];
};

class CPMMERetryState {
public:
    ~CPMMERetryState();

private:
    char m_0[20];
};

class CPlayerSubCtrl {
public:
    virtual ~CPlayerSubCtrl();
    virtual void subCtrlSlot2();
    virtual void setActive(int active);
    virtual int isActive();
    virtual void activate();
    virtual void deactivate();
    virtual void initialize();
    virtual void subCtrlSlot8();
    virtual void requestSetBrowseMode(const int &mode);
    virtual void requestEnableContentFilter(const int &enable);
    virtual void requestSetEntry(const unsigned long long &entryID, const int &timePos);
    virtual void requestSkip(const int &mode);
    virtual void requestSetActiveMedia(const SMediaEntry &medium, const SLastMode &lastMode, int autoPlay);
    virtual void subCtrlSlot14();
    virtual void subCtrlSlot15();
    virtual void subCtrlSlot16();
    virtual void subCtrlSlot17();
    virtual void subCtrlSlot18();
    virtual void subCtrlSlot19();
    virtual void subCtrlSlot20();
    virtual void subCtrlSlot21();
    virtual void subCtrlSlot22();
    virtual void subCtrlSlot23();
    virtual void subCtrlSlot24();
    virtual void subCtrlSlot25();
    virtual void subCtrlSlot26();
    virtual void subCtrlSlot27();
    virtual void subCtrlSlot28();
    virtual void subCtrlSlot29();
    virtual void subCtrlSlot30();
    virtual void requestSetMenuLanguage(const CHBString &language);
    virtual void subCtrlSlot32();
    virtual void subCtrlSlot33();
    virtual void requestSetLanguage(const int &kind);
    virtual void subCtrlSlot35();
    virtual void subCtrlSlot36();
    virtual void subCtrlSlot37();
    virtual void subCtrlSlot38();
    virtual void subCtrlSlot39();
    virtual void subCtrlSlot40();
    virtual void resetPlaybackMode(const int &controller);
    virtual void fillLastMode(SLastMode &lastMode);
};

class CCDCPlayerPresCtrl {
public:
    ~CCDCPlayerPresCtrl();

private:
    char m_0[4324];
};

class CPIPodCtrl {
public:
    ~CPIPodCtrl();

private:
    char m_0[1556];
};

class CPMMEPlayerDBLCtrl {
public:
    ~CPMMEPlayerDBLCtrl();

private:
    char m_0[1548];
};

class CPDVDPlayerPresCtrl {
public:
    ~CPDVDPlayerPresCtrl();

private:
    char m_0[2064];
};

class CIODevice {
public:
    ~CIODevice();
    int isOpen() __asm__("FUN_08082e38");
    int open(const char *name, int flags) __asm__("FUN_0807ff70");
    int control(unsigned command, void *data, int size, int a, int b) __asm__("FUN_0808028c");
    int close() __asm__("FUN_0808001c");
    int error() __asm__("FUN_08082e10");

private:
    char m_0[12];
};

class CHBTimer {
public:
    ~CHBTimer();
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    char m_0[16];
};

class CPMMEPlayerPresCtrl : public CPMediaPlayerModelBase,
                            public CPMMEMediaBase,
                            public CHBComponentBase,
                            public CAudioManagementListener,
                            public CTIMDeviceListener,
                            public CSPHPersistenceClientBase,
                            public CTemperatureListener,
                            public CPMMEVideoListener,
                            public CSGOnOffListener,
                            public CDisplayListener,
                            public CDriveControlListener,
                            public CTimerListener,
                            public CMmePlaybackListener,
                            public CMmeDvdListener,
                            public CPlayerErrorObserver,
                            public CSwdlClientBase {
public:
    CPMMEPlayerPresCtrl();
    virtual ~CPMMEPlayerPresCtrl();
    void onTimer(const STimerEvent &event) __asm__("FUN_0877cb70");
    void requestSetActiveMedia(const unsigned long long &deviceID, const unsigned &mediaID) __asm__("FUN_08780fd8");

private:
    CPlayerSubCtrl &active() __asm__("FUN_0877c728");
    int isStandby(int state) __asm__("FUN_0877dfd0");
    int resetFactorySettings() __asm__("FUN_0877e6a4");
    void setLocale(const CHBString &locale) __asm__("FUN_0877d42c");
    void restartMme() __asm__("FUN_0877e50c");
    void onRipNotification(const SMmeNotification &event) __asm__("FUN_0877ce94");
    void onMmeNotification(const SMmeNotification &event) __asm__("FUN_0877e800");
    void onFileNotFound(const unsigned long long &mediumID, int changeMedia) __asm__("FUN_0878097c");
    void selectLocale(const CHBString &locale) __asm__("FUN_08781cb8");
    void dumpMedia() __asm__("FUN_087806a8");
    void savePauseState() __asm__("FUN_08780c74");
    const char *errorText(short error) __asm__("FUN_0877ca90");

    CHBString m_name;
    CPMMETemperature m_temperature;
    CDisplayable m_displayable;
    CPMMEPlayerLastModesManager m_lastModes;
    CPMMEEjectHandler m_ejectHandler;
    CPMMEMediaModel m_internalMedia;
    CPMMEMediaModel m_externalMedia;
    COnOffProxy *m_onOff;
    CSwdlProxy *m_swdl;
    CMmeRipProxy *m_rip;
    CPMMEPauseState m_pauseState;
    int m_deviceKind;
    int m_2272;
    int m_autoPlay;
    CMmeDvdZone *m_dvdZone;
    CMmeZone *m_zone;
    int m_2288;
    int m_isMediaSet;
    int m_controller;
    CPMMERetryState m_retry;
    int m_seeking;
    CCDCPlayerPresCtrl m_cdc;
    CPIPodCtrl m_iPod;
    CPMMEPlayerDBLCtrl m_database;
    CPDVDPlayerPresCtrl m_dvd;
    int m_11816;
    int m_browseMode;
    int m_contentFilter;
    int m_language;
    int m_hasLastMode;
    int m_isLocalePending;
    CHBString m_pendingLocale;
    CHBString m_locale;
    CIODevice m_launcher;
    CHBTimer m_busyTimer;
    CHBTimer m_launcherTimer;
    unsigned short m_launcherRetries;
    int m_11896[2];
    int m_standbyState;
};

#endif
