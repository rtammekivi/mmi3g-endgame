#ifndef CGMMEDBIMPL_H
#define CGMMEDBIMPL_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

class CGMmeDBImpl;
class CHBDmsAdministrationProxy;

struct CDmsAdministrationMessage {
    char m_0[24];
    int m_kind;
    unsigned m_id;
};

struct CDBJobEvent {
    int m_type;
    int m_session;
    int m_result;
};

struct CDBJobMessage {
    char m_0[20];
    CDBJobEvent m_event;
};

struct CDBVersionMessage {
    char m_0[24];
    int m_session;
    CHBString m_version;
};

struct CDBReindexMessage;

class CDBBackupObserver {
public:
    CDBBackupObserver();
    virtual ~CDBBackupObserver();
    virtual void onBackupFinished(const CDBJobMessage &message) = 0;
    void subscribe() __asm__("FUN_083d5f7c");
    void unsubscribe() __asm__("FUN_083d5fd0");

private:
    int m_4[3];
};

class CDBReindexObserver {
public:
    CDBReindexObserver();
    virtual ~CDBReindexObserver();
    virtual void onReindexFinished(const CDBReindexMessage &message) = 0;
    void subscribe() __asm__("FUN_083d5f98");
    void unsubscribe() __asm__("FUN_083d5fec");

private:
    int m_4[3];
};

class CDBVersionObserver {
public:
    CDBVersionObserver();
    virtual ~CDBVersionObserver();
    virtual void onVersionRead(const CDBVersionMessage &message) = 0;
    void subscribe() __asm__("FUN_083d5fb4");
    void unsubscribe() __asm__("FUN_083d6008");

private:
    int m_4[3];
};

class CHBDmsAdministrationClient {
public:
    CHBDmsAdministrationClient();
    virtual ~CHBDmsAdministrationClient();
    virtual void onDmsAdministrationEvent(const CDmsAdministrationMessage &message) = 0;

private:
    int m_4[3];
};

class CHBDmsAdministrationProxy {
public:
    void release() __asm__("FUN_08f5a334");
    int setCollationKeyLevel(CHBDmsAdministrationClient *client, int level) __asm__("FUN_08f5a544");

    char m_0[124];
    int m_responseState;
    char m_128[12];
    int m_error;
};

CHBDmsAdministrationProxy *lookupDmsAdministration(const char *name) __asm__("FUN_08f5a2d8");

class CMmeConfig {
public:
    const CHBString &qdbSection(int index) __asm__("FUN_083e7648");

    char m_0[32];
    CHBString m_deviceName;
    char m_36[8];
    CHBString m_qdbConfigFile;
};

struct CJobId {
    CJobId() {}
    CJobId(const CJobId &other) : m_index(other.m_index), m_serial(other.m_serial) {}
    ~CJobId() {}
    CJobId &operator=(const CJobId &other)
    {
        m_index = other.m_index;
        m_serial = other.m_serial;
        return *this;
    }
    int operator==(const CJobId &other) const { return m_index == other.m_index && m_serial == other.m_serial; }
    bool isSame(const CJobId &other) const { return m_index == other.m_index && m_serial == other.m_serial; }

    int m_index;
    int m_serial;
};

extern const CJobId invalidJobId __asm__("d_09d0ad54");

class CGMmeJob {
public:
    CGMmeJob(CMmeConfig *config, int session) __asm__("FUN_083eb0dc");
    virtual ~CGMmeJob();
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

private:
    char m_4[60];
};

class CGMmeDBJobReindex : public CGMmeJob {
public:
    CGMmeDBJobReindex(CMmeConfig *config, int session, const CHBString &locale, const CHBString &charset,
                      int collationLevel, int useICU);
    CGMmeDBJobReindex(CMmeConfig *config, int session, int abort);

private:
    int m_instance;
    int m_abort;
    int m_result;
    CHBString m_locale;
    CHBString m_charset;
    int m_collationLevel;
    int m_useICU;
};

class CGMmeDBJobBackup : public CGMmeJob {
public:
    CGMmeDBJobBackup(CMmeConfig *config, int session, int database);
    CGMmeDBJobBackup(CMmeConfig *config, int session, bool abort);

private:
    int m_instance;
    int m_abort;
    int m_database;
    int m_result;
};

class CGMmeDBJobGetVersion : public CGMmeJob {
public:
    CGMmeDBJobGetVersion(CMmeConfig *config, int session, int database);

private:
    int m_database;
    CHBString m_version;
};

class CHBJobQueue {
public:
    CJobId add(CGMmeJob *job) __asm__("FUN_08305dac");
    int isFinished(const CJobId &id) __asm__("FUN_08c77a40");
    int cancel(const CJobId &id) __asm__("FUN_08c77aac");

private:
    char m_0[40];
};

class CGMmeDevCtrl {
public:
    CMmeConfig *config() const { return m_config; }
    CHBJobQueue &jobs() { return m_jobs; }
    CHBJobQueue &abortJobs() { return m_abortJobs; }

private:
    char m_0[76];
    CMmeConfig *m_config;
    char m_80[0x584 - 80];
    CHBJobQueue m_jobs;
    CHBJobQueue m_abortJobs;
};

class CGMmeDBStub {
public:
    int deferRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
};

class CGMmeDBIf {
public:
    CGMmeDBIf(CGMmeDBImpl *impl);
    virtual ~CGMmeDBIf();
    void setLocale(const CHBString &locale, const CHBString &charset, const int &collationLevel, const int &useICU)
        __asm__("FUN_083d75b4");
    void responseSetLocale(const int &result) __asm__("FUN_083d764c");
    void responseBackup(const int &result) __asm__("FUN_083d7760");
    void responseVersion(const CHBString &version) __asm__("FUN_083d7924");
    void setDatabaseState(const int &state) __asm__("FUN_083d797c");
    CGMmeDBStub &stub() { return *(CGMmeDBStub *)this; }

private:
    char m_4[112];
    CGMmeDBImpl *m_impl;
};

class CGMmeDBImpl : public CDBBackupObserver,
                    public CDBReindexObserver,
                    public CDBVersionObserver,
                    public CHBDmsAdministrationClient {
public:
    CGMmeDBImpl(CGMmeDevCtrl *devCtrl);
    virtual ~CGMmeDBImpl();
    virtual void onBackupFinished(const CDBJobMessage &message) __asm__("FUN_083d6414");
    virtual void onReindexFinished(const CDBReindexMessage &message) __asm__("FUN_083d6464");
    virtual void onVersionRead(const CDBVersionMessage &message) __asm__("FUN_083d6494");
    virtual void onDmsAdministrationEvent(const CDmsAdministrationMessage &message) __asm__("FUN_083d6528");

    void setLocale(const CHBString &locale, const CHBString &charset, const int &collationLevel, const int &useICU)
        __asm__("FUN_083d603c");
    void abortReindex() __asm__("FUN_083d60f4");
    void backup(const int &database) __asm__("FUN_083d6194");
    void abortBackup() __asm__("FUN_083d6274");
    void getVersion(const int &database) __asm__("FUN_083d634c");
    void checkDatabase() __asm__("FUN_083d7098");
    void setReady(int ready) __asm__("FUN_083d73ac");

private:
    CGMmeDBIf m_if;
    CGMmeDevCtrl *m_devCtrl;
    CHBDmsAdministrationProxy *m_proxy;
    int m_checked;
    int m_localePending;
    CHBString m_locale;
    CHBString m_charset;
    int m_collationLevel;
    int m_useICU;
    CJobId m_job;
};

const char *databaseName(int database) __asm__("FUN_08f74ca4");

#endif
