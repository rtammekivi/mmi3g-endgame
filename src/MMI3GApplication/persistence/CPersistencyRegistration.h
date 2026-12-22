#ifndef CPERSISTENCYREGISTRATION_H
#define CPERSISTENCYREGISTRATION_H

#pragma interface

#include "CPersistencyClientEntry.h"

class CPersistencyRM {
public:
    void replyRegistration(const CHBString &roleName, int registered) __asm__("FUN_08517fd8");
};

class CPersistencyEnvironment {
public:
    virtual ~CPersistencyEnvironment();
    virtual CPersistencyRM *resourceManager();
};

class CPersistencyFileIOWorker {
public:
    CPersistencyFileIOWorker(CPersistencyFileIO **fileIO, CPersistencyEnvironment &environment);
    ~CPersistencyFileIOWorker();

private:
    int m_0[312];
};

struct CPersistencyFileIOWorkerArgs {
    CPersistencyFileIO **const &m_fileIO;
    CPersistencyEnvironment &m_environment;
};

class CHBSemaphore;

void runPersistencyFileIOWorker(const CPersistencyFileIOWorkerArgs *args, CHBSemaphore *started)
    __asm__("FUN_08516984");
unsigned short startPersistencyFileIOWorker(CPersistencyFileIO **const &fileIO, CPersistencyEnvironment &environment,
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
    CPersistencyRegistration(CPersistencyEnvironment &environment);
    virtual ~CPersistencyRegistration();

    void deleteFiles(int files, int profile) __asm__("FUN_085167a4");
    int setProfileForAllClients(int profile) __asm__("FUN_085169cc");
    CPersistencyClientEntry *findClient(const CHBString &roleName) __asm__("FUN_08516b48");
    int setProfileDataOfProfile(const CPersistencyResponse &response, const CPersistencyVersion &version,
                                const CPersistencyVersion &interfaceVersion, const CHBByteStream &data,
                                const int &storage, const int &mode) __asm__("FUN_08516d28");
    int setGeneralDataOfRole(const CPersistencyResponse &response, const CPersistencyVersion &version,
                             const CPersistencyVersion &interfaceVersion, const CHBByteStream &data,
                             const int &storage, const int &mode) __asm__("FUN_08516ed8");
    int getProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile, const unsigned char &setId,
                                const int fromClient, CPersistencyVersion &version, CPersistencyVersion &interfaceVersion,
                                CHBByteStream &data, const int request) __asm__("FUN_08517028");
    int getGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId, const int fromClient,
                             CPersistencyVersion &version, CPersistencyVersion &interfaceVersion, CHBByteStream &data,
                             const int request) __asm__("FUN_085171f4");
    void printRegistration() const __asm__("FUN_08517370");
    int gotResponseStoreProfilePersistency() const __asm__("FUN_085173e4");
    void addClient(const CHBString &roleName, unsigned char profile, void *connection) __asm__("FUN_085177b8");
    void storeProfileData(const CPersistencyResponse &response, const CPersistencyVersion &version,
                          const CPersistencyVersion &interfaceVersion, const CHBByteStream &data, const int &storage,
                          const int &mode) __asm__("FUN_08517a00");
    void storeGeneralData(const CPersistencyResponse &response, const CPersistencyVersion &version,
                          const CPersistencyVersion &interfaceVersion, const CHBByteStream &data, const int &storage,
                          const int &mode) __asm__("FUN_08517b30");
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
