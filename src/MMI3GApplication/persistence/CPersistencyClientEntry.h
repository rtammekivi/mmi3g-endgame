#ifndef CPERSISTENCYCLIENTENTRY_H
#define CPERSISTENCYCLIENTENTRY_H

#pragma interface

#include "CPersistencyFileIO.h"

class CPersistencyClientProxy {
public:
    static CPersistencyClientProxy *getProxy(const char *roleName) __asm__("FUN_085277f4");
    void sendProfileData(int setId, const CPersistencyVersion &version, const CHBByteStream &data)
        __asm__("FUN_085278b8");
    void sendGeneralData(int setId, const CPersistencyVersion &version, const CHBByteStream &data)
        __asm__("FUN_08527920");
};

class CPersistencyClientConsumer;

class CPersistencyClientEntry {
public:
    CPersistencyClientEntry(const CHBString &roleName, CPersistencyFileIO *fileIO, unsigned char profile,
                            CPersistencyClientConsumer *consumer, int createProxy);
    virtual ~CPersistencyClientEntry();

    CHBString roleName() const __asm__("FUN_08516648");
    int isStorePending() const __asm__("FUN_08516628");
    void printEntry(int index) __asm__("FUN_0851ff34");
    CPersistencyDataSet *findDataSet(CPersistencyDataSetList &list, const unsigned char &setId)
        __asm__("FUN_0851ffbc");
    void requestStoreGeneralPersistency(CPersistencyClientConsumer *consumer, const CPersistencyResponse &response) __asm__("FUN_0851fd64");
    void requestStoreProfilePersistency(CPersistencyClientConsumer *consumer, const CPersistencyResponse &response) __asm__("FUN_0851fdd8");
    void readProfileData(unsigned short &majorVersion, unsigned short &minorVersion,
                         const unsigned char &setId, CHBByteStream &data) __asm__("FUN_08520340");
    void readGeneralData(unsigned short &majorVersion, unsigned short &minorVersion,
                         const unsigned char &setId, CHBByteStream &data) __asm__("FUN_085203a4");
    void sendProfileData(const unsigned char &setId) __asm__("FUN_08520078");
    void sendGeneralData(const unsigned char &setId) __asm__("FUN_085201dc");
    void sendAllProfileData() __asm__("FUN_08520408");
    void sendAllGeneralData() __asm__("FUN_08520580");
    CPersistencyDataSet *addProfileDataSet(CPersistencyDataSet *dataSet) __asm__("FUN_085206ec");
    CPersistencyDataSet *addGeneralDataSet(CPersistencyDataSet *dataSet) __asm__("FUN_08520750");
    void clearProfileData() __asm__("FUN_085207b4");
    bool readProfileDataFromFile(const unsigned char &profile) __asm__("FUN_0852084c");
    void clearGeneralData() __asm__("FUN_085209e4");
    bool readGeneralDataFromFile() __asm__("FUN_08520a7c");
    void storeProfileDataToFile(const CPersistencyResponse &response) __asm__("FUN_08520e64");
    void gotResponseStoreProfilePersistency() __asm__("FUN_085211c8");
    void storeGeneralDataToFile(const CPersistencyResponse &response) __asm__("FUN_08521264");
    void gotResponseStoreGeneralPersistency() __asm__("FUN_085215a0");
    int changeProfile(int profile) __asm__("FUN_08521638");
    void storeProfileData(const CPersistencyResponse &response, const unsigned short &majorVersion,
                          const unsigned short &minorVersion, const CHBByteStream &data, const int &storage,
                          const int &mode, const int notify) __asm__("FUN_08521760");
    void storeGeneralData(const CPersistencyResponse &response, const unsigned short &majorVersion,
                          const unsigned short &minorVersion, const CHBByteStream &data, const int &storage,
                          const int &mode, const int notify) __asm__("FUN_085219b0");

private:
    CHBString m_roleName;
    CPersistencyClientProxy *m_proxy;
    CPersistencyClientConsumer *m_consumer;
    CPersistencyFileIO *m_fileIO;
    unsigned char m_profile;
    CPersistencyDataSetList m_generalDataSets;
    CPersistencyDataSetList m_profileDataSets;
    int m_generalStorePending;
    int m_profileStorePending;
    CPersistencyResponse m_response;
    int m_generalDataModified;
    int m_profileDataModified;
    unsigned long long m_lastStore __attribute__((aligned(4)));
};

#endif
