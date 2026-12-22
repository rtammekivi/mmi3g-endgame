#ifndef CNAVDEVICESTATUSCONTROLCTRL_H
#define CNAVDEVICESTATUSCONTROLCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"
#include "CNavSpeechTypes.h"

struct CNavBuildInfo {
    int m_0;
    int m_build;
    int m_buildDate;
    int m_databaseDate;
    int m_database;

    CNavBuildInfo &operator=(const CNavBuildInfo &other) __asm__("FUN_081cbdf0");
};

struct CNavDatabaseFlags {
    CNavDatabaseFlags();

    unsigned char m_available;
    unsigned char m_activated;
    unsigned char m_updating;
    unsigned char m_error;
};

struct CNavDatabaseVersion {
    CNavDatabaseVersion &operator=(const CNavDatabaseVersion &other) __asm__("FUN_081cbf18");

    unsigned short m_region;
    int m_version;
    unsigned char m_state;
};

class CNavLanguageName {
public:
    CNavLanguageName(const CNavLanguageName &other);
    virtual ~CNavLanguageName();

private:
    CNavSpeechLanguage m_language;
    CHBString m_name;
};

class CNavVersionInfo {
public:
    CNavVersionInfo();
    ~CNavVersionInfo();
    CNavVersionInfo &operator=(const CNavVersionInfo &other) __asm__("FUN_081cbe30");

    unsigned char m_0;
    unsigned char m_major;
    unsigned char m_minor;
    unsigned char m_revision;
    unsigned char m_hardware;
    CNavBuildInfo m_build;
};

class CNavCharacterSets {
public:
    CNavCharacterSets();
    virtual ~CNavCharacterSets();

private:
    int m_4[3];
};

class CNavMetricSystems {
public:
    CNavMetricSystems();
    virtual ~CNavMetricSystems();

private:
    int m_4[3];
};

class CNavDateTime {
public:
    CNavDateTime();
    virtual ~CNavDateTime();

private:
    int m_4[3];
};

class CSNCNavStatusControlClient {
public:
    CSNCNavStatusControlClient();
    virtual ~CSNCNavStatusControlClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

struct CSNCNavStatusControlMessage;

class CSNCNavStatusControlProxy : public CHBRequestProxy {
public:
    CSNCNavStatusControlMessage *createMessage(int id) __asm__("FUN_081cc294");
    void registerUpdate(unsigned id, CSNCNavStatusControlClient *client) __asm__("FUN_081cc254");
    void unregister(CSNCNavStatusControlClient *client) __asm__("FUN_081cc27c");
    void unregisterUpdate(unsigned id, CSNCNavStatusControlClient *client) __asm__("FUN_081cc268");
    void release() __asm__("FUN_081cc20c");
    void activateDatabase(const CMostHandle &handle, unsigned short region, unsigned short version, const CHBString &code) __asm__("FUN_081cc568");
    void startDiagnosis(const CMostHandle &handle, int request) __asm__("FUN_081cc47c");
    const unsigned &errorId() const { return m_errorId; }
    const int &errorCode() const { return m_errorCode; }
    const int &errorInfo() const { return m_errorInfo; }

    char m_20[80];
    unsigned char m_selfTestResult;
    CNavVersionInfo m_version;
    char m_132[148];
    unsigned char m_diskStatus;
    unsigned char m_diskInsertStatus;
    char m_282[134];
    CMostHandle m_handle;
    int m_428;
    CNavSpeechLanguage m_language;
    unsigned char m_languageMode;
    char m_441[2];
    unsigned char m_databaseInfoState;
    CMostPayload m_databaseInfo;
    char m_468[12];
    CHBString m_diagnosisResult;
    unsigned m_errorId;
    int m_errorCode;
    int m_errorInfo;
    int m_updateProgress[9];
    unsigned short m_activationState;
};

CSNCNavStatusControlProxy *getCSNCNavStatusControlProxy(const char *name) __asm__("FUN_081cc1e0");

class CNavExDeviceStatusControl {
public:
    CNavExDeviceStatusControl(int instance);
    ~CNavExDeviceStatusControl();
    void responseNav_UserInterfaceAvailableLanguages(const CNavSpeechLanguages &languages) __asm__("FUN_08e21704");
    void responseNav_UserInterfaceLanguage(const CNavSpeechLanguage &language, int mode) __asm__("FUN_08e21798");
    void responseNav_DatabaseAvailableLanguages(const CNavSpeechLanguages &languages) __asm__("FUN_08e2186c");
    void responseNav_DatabaseLanguage(const CNavSpeechLanguage &language, int mode) __asm__("FUN_08e21900");
    void responseNav_AvailableCharacterSets(const CNavCharacterSets &sets) __asm__("FUN_08e219d4");
    void responseNav_AvailableMetricSystems(const CNavMetricSystems &systems) __asm__("FUN_08e21a68");
    void responseNav_DateTime(const CNavDateTime &dateTime) __asm__("FUN_08e21cb4");

private:
    int m_0;
};

class CNavDeviceStatusControlCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavStatusControlClient {
public:
    CNavDeviceStatusControlCtrl(int instance);
    virtual ~CNavDeviceStatusControlCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);
    void onCommand(const CMostEvent &event) __asm__("FUN_081bac50");
    void onConnected() __asm__("FUN_081ba970");
    void onDisconnected() __asm__("FUN_081ba898");
    void registerProperties() __asm__("FUN_081ba8c4");
    void startDiagnosis(const CMostHandle &handle) __asm__("FUN_081ba994");
    void setUserInterfaceLanguage(const CMostHandle &handle) __asm__("FUN_081ba9e0");
    void setDatabaseLanguage(const CMostHandle &handle) __asm__("FUN_081baa34");
    void setCharacterSet(const CMostHandle &handle) __asm__("FUN_081baa88");
    void setMetricSystem(const CMostHandle &handle) __asm__("FUN_081baab8");
    void setDateTime() __asm__("FUN_081baae8");
    void getDatabaseInfo(const CMostHandle &handle) __asm__("FUN_081bab3c");
    void startSelfTest(const CMostHandle &handle) __asm__("FUN_081bab74");
    void startDatabaseUpdate(const CMostHandle &handle) __asm__("FUN_081babac");
    void activateDatabase(const CMostHandle &handle) __asm__("FUN_081babe8");
    void updateSystemState(const SNCUpdate &update) __asm__("FUN_081ba5b4");
    void updateVersion(const SNCUpdate &update) __asm__("FUN_081ba5f0");
    void updateDatabaseAvailableLanguages(const SNCUpdate &update) __asm__("FUN_081ba6cc");
    void updateAvailableLanguages(const SNCUpdate &update) __asm__("FUN_081ba6f4");
    void updateCharacterSets(const SNCUpdate &update) __asm__("FUN_081ba71c");
    void updateMetricSystems(const SNCUpdate &update) __asm__("FUN_081ba744");
    void updateDateTime(const SNCUpdate &update) __asm__("FUN_081ba76c");
    void handleUserInterfaceLanguage(const SNCUpdate &update) __asm__("FUN_081ba794");
    void handleDatabaseLanguage(const SNCUpdate &update) __asm__("FUN_081ba7c4");
    void handleMetricSystem(const SNCUpdate &update) __asm__("FUN_081ba7f4");
    void handleCharacterSet(const SNCUpdate &update) __asm__("FUN_081ba834");
    void updateDaylightSaving(const SNCUpdate &update) __asm__("FUN_081baed0");
    void updateTimeZone(const SNCUpdate &update) __asm__("FUN_081baf60");
    void updateDatabaseState(const SNCUpdate &update) __asm__("FUN_081bafa0");
    void updateDatabaseMedium(const SNCUpdate &update) __asm__("FUN_081bafe0");
    void handleDatabaseInfo(const SNCUpdate &update) __asm__("FUN_081bb04c");
    void handleSelfTest(const SNCUpdate &update) __asm__("FUN_081bb104");
    void handleDiagnosis(const SNCUpdate &update) __asm__("FUN_081bb174");
    void handleDatabaseUpdate(const SNCUpdate &update) __asm__("FUN_081bb214");
    void handleDatabaseActivation(const SNCUpdate &update) __asm__("FUN_081bb290");
    void handleSendMOSTError(const SNCUpdate &update) __asm__("FUN_081bb30c");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavStatusControlProxy *m_proxy;
    CNavExDeviceStatusControl m_device;
};

#endif
