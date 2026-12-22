#ifndef CPMMEPLAYERPRESCTRL_H
#define CPMMEPLAYERPRESCTRL_H

#pragma interface

#include "CPMediaPlayerPresCtrlDefaultImpl.h"

class CSPHPersistenceData;

struct CPMMEPauseState {
    int pending() __asm__("FUN_087ae70c");
    void set(int value) __asm__("FUN_087ae884");
    void stopPlayback() __asm__("FUN_087aed78");
    int mediaStoreOf(const long long &tracksession) __asm__("FUN_087afa60");
    char m_data[0x8dc - 0x7e0];
};

struct CPMMESessionStore {
    int save(const void *key, int *result) __asm__("FUN_084560d8");
    int setLocale(const void *key, const CHBString &language, const CHBString &country, const int &flags,
                  bool reindex) __asm__("FUN_08456028");
};

struct SDriveEvent {
    int m_0[7];
    unsigned id;
};

struct CPMMETimer {
    void stop() __asm__("FUN_08094a38");
    void start(int interval, int count) __asm__("FUN_08094afc");
    int m_data[4];
};

struct SDriveIdentity {
    int m_0[2];
    CHBString vendorID;
    CHBString productID;
    CHBString productVersion;
    CHBString serial;
    int m_24;
    CHBString softwareDate;
    CHBString softwareTime;
};

struct SDriveStatus {
    SDriveStatus(const SDriveStatus &status);
    ~SDriveStatus();
    int m_0;
    int m_4;
    int m_8;
};

struct SLoaderStatus {
    int m_0;
    int state;
};

struct CPMMEDevice {
    const SDriveStatus &driveStatus() const { return m_ac; }

    char m_0[0x64];
    SDriveIdentity m_identity;
    char m_88[0xac - 0x88];
    SDriveStatus m_ac;
    SLoaderStatus m_loader;
    char m_c0[0xc8 - 0xc0];
    int m_c8;
    char m_cc[0xd8 - 0xcc];
    int m_d8;
    int m_dc;
    int m_e0;
    int m_e4;
    char m_e8[0xf8 - 0xe8];
    int m_f8;
    char m_fc[0x104 - 0xfc];
    int m_104;
};

struct CPMMEDriveRegion {
    void setMask(int mask) __asm__("FUN_08465ce0");
};

struct CPMMEQueue {
    void post(int a, int b, int c, int d) __asm__("FUN_08588fe0");
    void sendEvent(int a, int b, int c) __asm__("FUN_08589018");
    void sendCommand(int a, int b, int c) __asm__("FUN_0858904c");
    void request(unsigned id, int start) __asm__("FUN_08718b30");
    char m_0[0x20];
};

struct CPMMEListener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4(int a);
    virtual void notifyTemperature(int value);
    virtual void l6();
    int m_4;
    char m_8[100];
    int m_6c;
    char m_70[8];
    int m_limitState;
    const int &limit() const { return m_6c; }
    const int &limitState() const { return m_limitState; }
};

struct CPMMETemp {
    void set(int value) __asm__("FUN_08783570");
    char m_0[24];
    int m_value;
};

struct CPMMETempHolder {
    CPMMETemp &get() __asm__("FUN_0877b92e");
    int m_0;
};

struct CPMMETempRange {
    char m_0[60];
    int m_value;
};

class CHBErrorData;

struct CPMMEErrorMemory {
    void setStatus(int code, const int &status, const CHBErrorData &data) __asm__("FUN_08589080");
    char m_0[0x20];
};

struct SDriveErrorFlag {
    int reported;
    int active;
};

struct CPMMEDriveErrorMonitor {
    void onDriveEvent(const SDriveEvent &event, const CPMMEDevice *device) __asm__("FUN_087b1d70");
    void onDriveStatus(const CPMMEDevice *device, const SDriveStatus &status) __asm__("FUN_087b1a18");
    char m_0[0x24];
    CPMMEErrorMemory m_errorMemory;
    char m_44[0xb8 - 0x44];
    SDriveErrorFlag m_overtemp;
    SDriveErrorFlag m_undertemp;
    SDriveErrorFlag m_loadEject;
    SDriveErrorFlag m_initialization;
    int m_unknownCount;
};

struct CPMMEFlags {
    char m_0[24];
    int m_18;
    char m_1c[8];
    int m_24;
};

struct CPMMEPosKey {
    int m_0;
    int m_4;
    int m_8;
};

struct CPMMEBrowseView {
    void a(int x, const int *p, const int *q, int b) __asm__("FUN_087b2ca0");
    void b() __asm__("FUN_087b4f84");
    void c() __asm__("FUN_087b30a0");
    void setMode(int mode) __asm__("FUN_087b50ec");
    int flag() { return *(int *)((char *)this + 124 + 24); }
    char m_data[0x63c - 0x5c0];
};

struct CPMMEShutdownObserver {
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3();
    virtual void o4();
    virtual void o5();
    virtual void o6();
    virtual void readyToShutdown(const int &ready);
};

class CPMMEPlayerPresCtrl {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5(int a);
    virtual void s6(const int &a);
    virtual void s7(const int &a);
    virtual void s8(const int &a);
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14(const CPlayPosition &position);
    virtual void s15(const int &a);
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void requestSetEntry(const unsigned long long &entryID, const int &timePos) __asm__("FUN_0877c770");
    virtual void requestPlay() __asm__("FUN_0877c7e0");
    virtual void requestResume() __asm__("FUN_0877c860");
    virtual void requestPause() __asm__("FUN_087813b4");
    virtual void requestStop() __asm__("FUN_0877c8e0");
    virtual void requestSeek(const int &direction, const int &rate) __asm__("FUN_0877c960");
    virtual void s38();
    virtual void s39();
    virtual void s40(const int &a);
    virtual void s41();
    virtual void requestSetAudioStream(const int &index) __asm__("FUN_0877d7ec");
    virtual void requestSetSubtitle(const int &index) __asm__("FUN_0877d89c");
    virtual void s44();
    virtual void requestChangeFolder(const void *folder) __asm__("FUN_0877d6a4");
    virtual void s46();
    virtual void s47();
    virtual void requestList(int a, int b, int c, int d) __asm__("FUN_0877d70c");
    virtual void requestExecuteMenuCmd(const int &cmd) __asm__("FUN_0877d774");
    virtual void s50();
    virtual void requestSetVideoFormat(const int &format) __asm__("FUN_0877d83c");
    virtual void s52();
    virtual void s53();
    virtual void requestDetailInfo(const long long &entryID) __asm__("FUN_0877dfec");
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void resetPlayer(const int &mode) __asm__("FUN_0877e42c");
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66(const int &a, const int &b);
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81(const int *e) __asm__("FUN_0877df54");
    virtual void s82();
    virtual void s83();
    virtual void setDeviceIsReady(const unsigned long long &entryID, const long long &folderID, int b, int c, const long long &contentType) __asm__("FUN_0877e04c");
    virtual void setFolderForPlayMode(const unsigned long long &entryID, const long long &folderID, int b, int c, const long long &contentType) __asm__("FUN_0877e080");
    virtual void setPlaybackFolderPath(CPFolderPath &path, const CHBString &name, const long long &unused, const long long &entryID, int flags) __asm__("FUN_0877e0fc");
    virtual void setDeviceIsReadyForPlayback(const unsigned long long &entryID, const long long &folderID, int b, int c, const long long &contentType) __asm__("FUN_0877e178");
    virtual void s88(const long long &position, int a);
    virtual void s89();
    virtual void s90();
    virtual void s91() __asm__("FUN_0877c110");
    virtual void s92();
    virtual void s93();
    virtual void requestSetRegionCode(const unsigned char &region, const int &permanent) __asm__("FUN_0877bd34");
    virtual void resetRegionCounter(const int &store) __asm__("FUN_0877befc");
    virtual void s96();
    virtual void s97(const int &a) __asm__("FUN_0877ec24");
    virtual void s98() __asm__("FUN_0877ec68");
    virtual void s99() __asm__("FUN_0877ec8c");
    virtual void s100(int a) __asm__("FUN_0877ecb4");
    virtual void s101(const int &a) __asm__("FUN_0877ecd8");
    virtual void s102() __asm__("FUN_0877ed2c");
    virtual void s103() __asm__("FUN_0877ed50");
    virtual void s104() __asm__("FUN_0877ed78");
    virtual void s105(const unsigned long long &a, const int &b) __asm__("FUN_0877ee64");
    virtual void s106() __asm__("FUN_0877eda0");
    virtual void s107() __asm__("FUN_0877edc8");
    virtual void s108() __asm__("FUN_0877edf0");
    virtual void s109() __asm__("FUN_0877ee3c");
    virtual void s110() __asm__("FUN_0877bb14");
    virtual void s111() __asm__("FUN_0877ee18");
    virtual void *s112() __asm__("FUN_0877ee8c");
    virtual void *s113() __asm__("FUN_0877eeb0");
    virtual void *s114() __asm__("FUN_0877eed4");
    virtual void s115();
    virtual void *s116() __asm__("FUN_0877ef1c");
    virtual void s117();
    virtual void s118();
    virtual void s119() __asm__("FUN_0877f148");
    virtual void s120(const int *a, int b) __asm__("FUN_0877e21c");
    virtual int s121(int a);
    virtual void s122();
    virtual void s123() __asm__("FUN_0877ef40");

    C_095fb50c_0 &active() __asm__("FUN_0877c728");
    void onDriveEvent(const SDriveEvent &event, const int drive) __asm__("FUN_0877da5c");
    void onPlaybackUpdate(const CMmePlaybackUpdate &update) __asm__("FUN_0877d10c");
    void applyState(int state) __asm__("FUN_0877d8ec");
    void sync() __asm__("FUN_0877de04");
    void handleEvent(const int *e) __asm__("FUN_0877de4c");
    void s121One() __asm__("FUN_0877ea5c");
    void resetMode() __asm__("FUN_0877c2e0");
    void pauseHandler() __asm__("FUN_08780c74");
    void onMaxDriveTemperatureChanged() __asm__("FUN_0877c050");
    void processEmptyGeneralData() __asm__("FUN_0877c174");
    void setMaxDriveTemperature(int a, const int *c) __asm__("FUN_0877d990");
    void setRegionCode(const unsigned char &region, const int &permanent, const int &initialize) __asm__("FUN_0877bb40");
    void responseReadInt(int nameSpace, long long key, int value, const int &error) __asm__("FUN_0877bd64");
    void responseReadBuffer(int nameSpace, long long key, const CSPHPersistenceData &data,
                            const int &error) __asm__("FUN_08780af0");
    void setLocale(const CHBString &locale) __asm__("FUN_0877d42c");
    void onUndervoltage(const SDriveEvent &event) __asm__("FUN_0877f038");
    void initSubControllers() __asm__("FUN_0877ea78");
    void resetMaxDriveTemperature() __asm__("FUN_0877bf84");
    void enableDevices() __asm__("FUN_0877c358");
    void disableDevices() __asm__("FUN_0877c4a8");
    void requestSetEnable(const int &enable) __asm__("FUN_0877c618");
    void saveTracksession() __asm__("FUN_0877c228");
    void clearBrowse() __asm__("FUN_0877e278");
    int syncMode(int mode) __asm__("FUN_0877eadc");
    int applyMode() __asm__("FUN_0877e6a4");
    C_095fb50c_0 &sub914() { return *(C_095fb50c_0 *)((char *)this + 0x914); }
    C_095fb50c_0 &sub19f8() { return *(C_095fb50c_0 *)((char *)this + 0x19f8); }
    C_095fb50c_0 &sub200c() { return *(C_095fb50c_0 *)((char *)this + 0x200c); }
    CPMMEListener *listener() { return &m_32c; }
    CPMMEShutdownObserver &shutdownObserver() { return m_shutdownObserver; }
    const int &playbackState() const { return m_playbackState; }

    char m_4[116];
    int m_playbackState;
    CPMMEPosKey m_7c;
    char m_88[0x19c - 0x88];
    int m_19c;
    char m_1a0[0x290 - 0x1a0];
    CPMMEDevice *m_290;
    CPMMEDevice *m_294;
    CPMMEDriveRegion *m_driveRegion;
    void *m_29c;
    int m_retryInterval;
    CPMMETimer m_retryTimer;
    CPMMETimer m_2b4;
    CPMMETimer m_2c4;
    char m_2d4[0x30c - 0x2d4];
    CPMMEQueue m_30c;
    CPMMEListener m_32c;
    char m_3a8[0x3f8 - 0x3a8];
    CPMMEShutdownObserver m_shutdownObserver;
    char m_3fc[0x480 - 0x3fc];
    CPMMETempHolder m_480;
    char m_484[0x57c - 0x484];
    CPMMETempRange m_57c;
    int m_5bc;
    CPMMEBrowseView m_5c0;
    CPMMEFlags m_63c;
    char m_664[0x6c0 - 0x664];
    CPMMEDriveErrorMonitor m_driveErrors;
    char m_79c[0x7d8 - 0x79c];
    CPMMEDevice *m_7d8;
    int m_7dc;
    CPMMEPauseState m_7e0;
    int m_8dc;
    int m_8e0;
    int m_8e4;
    char m_8e8[0x8ec - 0x8e8];
    CPMMEPlayer *m_player;
    CPMMESessionStore *m_store;
    int m_8f4;
    int m_mode;
    char m_8fc[0x910 - 0x8fc];
    int m_seeking;
    char m_914[0x2e28 - 0x914];
    int m_2e28;
    char m_2e2c[0x2e38 - 0x2e2c];
    int m_2e38;
    int m_2e3c;
    int m_2e40;
    CHBString m_locale;
    char m_2e48[0x2e78 - 0x2e48];
    long long m_errorFid;
    int m_mainUnitVariant;
    int m_shutdownPending;
    int m_shutdownReady;
    int m_undervoltage;
    int m_2e90;
    int m_regionCode;
};

#endif
