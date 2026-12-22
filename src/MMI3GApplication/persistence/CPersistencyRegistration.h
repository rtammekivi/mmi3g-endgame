#ifndef CPERSISTENCYREGISTRATION_H
#define CPERSISTENCYREGISTRATION_H

#pragma interface

#include "CPersistencyClientEntry.h"
#include "CPOSIXDevice.h"

class CPersistencyRM {
public:
    void createDirectories(const CHBString &roleName) __asm__("FUN_08517e8c");
    void replyRegistration(const CHBString &roleName, int registered) __asm__("FUN_08517fd8");

private:
    int m_0[2];
    CPOSIXDevice m_device;
};

class CPersistencySysCtrlConfig {
public:
    CPersistencySysCtrlConfig();
    virtual ~CPersistencySysCtrlConfig();
    virtual CPersistencyRM *resourceManager();
    virtual const CPersistencyKnownFiles *knownFiles();
    unsigned char numberOfProfiles() const __asm__("FUN_08513dfc");
    const CHBString &fileLocation() const __asm__("FUN_08513e10");
    int profileSetByClient() const __asm__("FUN_08513e22");
    CHBString earlyFileLocation() const __asm__("FUN_08513cdc");
    CHBString normalFileLocation() const __asm__("FUN_08513c94");
    CHBString exportLocation() const __asm__("FUN_08513cb8");
    int normalLimit() const __asm__("FUN_08513c50");
    int earlyLimit() const __asm__("FUN_08513c60");
    int newFileLimit() const __asm__("FUN_08513c84");
    unsigned short maxJobs() const __asm__("FUN_08513c70");
    unsigned char fillPercentage() const { return m_priority; }

private:
    unsigned char m_numberOfProfiles;
    CHBString m_fileLocation;
    CHBString m_normalFileLocation;
    CHBString m_earlyFileLocation;
    int m_profileSetByClient;
    int m_generalStoreDelay;
    int m_profileStoreDelay;
    int m_retries;
    unsigned char m_priority;
    unsigned short m_maxJobs;
    CHBString m_exportLocation;
    int m_44;
};

class CPersistencyFileIOWorker {
public:
    CPersistencyFileIOWorker(CPersistencyFileIO **fileIO, CPersistencySysCtrlConfig &config);
    ~CPersistencyFileIOWorker();

private:
    int m_0[312];
};

struct CPersistencyFileIOWorkerArgs {
    CPersistencyFileIO **const &m_fileIO;
    CPersistencySysCtrlConfig &m_config;
};

class CHBSemaphore;

void runPersistencyFileIOWorker(const CPersistencyFileIOWorkerArgs *args, CHBSemaphore *started)
    __asm__("FUN_08516984");
unsigned short startPersistencyFileIOWorker(CPersistencyFileIO **const &fileIO, CPersistencySysCtrlConfig &config,
                                            const char *name) __asm__("FUN_08516830");
void hbRunThread(CHBSemaphore *started, CPersistencyFileIOWorker &worker) __asm__("FUN_08083618");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");
void hbSleep(int ms) __asm__("FUN_08080784");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CPersistencyClientList : public CHBList<CPersistencyClientEntry *> {
public:
    CPersistencyClientList();
};

class CPersistencyRegistration {
public:
    CPersistencyRegistration(CPersistencySysCtrlConfig &config);
    virtual ~CPersistencyRegistration();

    void deleteFiles(int files, int profile) __asm__("FUN_085167a4");
    int setProfileForAllClients(int profile) __asm__("FUN_085169cc");
    CPersistencyClientEntry *findClient(const CHBString &roleName) __asm__("FUN_08516b48");
    int setProfileDataOfProfile(const CPersistencyResponse &response, const unsigned short &majorVersion,
                                const unsigned short &minorVersion, const CHBByteStream &data,
                                const int &storage, const int &mode,
                                CPersistencyClientConsumer *consumer) __asm__("FUN_08516d28");
    int setGeneralDataOfRole(const CPersistencyResponse &response, const unsigned short &majorVersion,
                             const unsigned short &minorVersion, const CHBByteStream &data,
                             const int &storage, const int &mode,
                             CPersistencyClientConsumer *consumer) __asm__("FUN_08516ed8");
    int getProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile, const unsigned char &setId,
                                const int fromClient, unsigned short &majorVersion, unsigned short &minorVersion,
                                CHBByteStream &data, CPersistencyClientConsumer *const consumer) __asm__("FUN_08517028");
    int getGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId, const int fromClient,
                             unsigned short &majorVersion, unsigned short &minorVersion, CHBByteStream &data,
                             CPersistencyClientConsumer *const consumer) __asm__("FUN_085171f4");
    void printRegistration() const __asm__("FUN_08517370");
    int gotResponseStoreProfilePersistency() const __asm__("FUN_085173e4");
    void addClient(const CHBString &roleName, unsigned char profile, CPersistencyClientConsumer *consumer) __asm__("FUN_085177b8");
    void storeProfileData(const CPersistencyResponse &response, const unsigned short &majorVersion,
                          const unsigned short &minorVersion, const CHBByteStream &data, const int &storage,
                          const int &mode) __asm__("FUN_08517a00");
    void storeGeneralData(const CPersistencyResponse &response, const unsigned short &majorVersion,
                          const unsigned short &minorVersion, const CHBByteStream &data, const int &storage,
                          const int &mode) __asm__("FUN_08517b30");
    int setFullyOperable(const int &operable) __asm__("FUN_08516684");
    int hasPendingJobs() __asm__("FUN_08516780");
    void sendStorePersistencyRequests(CPersistencyClientConsumer *consumer, const CPersistencyResponse &response)
        __asm__("FUN_08516ac4");
    void exportFiles(const CHBString &medium) __asm__("FUN_0851671c");
    void clientDied(const CHBString &roleName) __asm__("FUN_0851789c");
    void gotResponseStoreProfile(const CHBString &roleName) __asm__("FUN_08517474");
    void gotResponseStoreGeneral(const CHBString &roleName) __asm__("FUN_085174fc");
    void sendResponse(const CPersistencyResponse &response) __asm__("FUN_085166fc");

private:
    CPersistencyClientList m_clients;
    unsigned short m_threadId;
    CPersistencyFileIOObserver m_observer;
    CPersistencyFileIO *m_fileIO;
    unsigned char m_profile;
    CPersistencyRM *m_resourceManager;
};

#endif
