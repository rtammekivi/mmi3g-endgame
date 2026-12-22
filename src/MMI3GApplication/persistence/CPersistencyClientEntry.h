#ifndef CPERSISTENCYCLIENTENTRY_H
#define CPERSISTENCYCLIENTENTRY_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

class CHBStream {
public:
    virtual ~CHBStream();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const unsigned char *data, unsigned size);
};

class CHBInputStream {
public:
    virtual ~CHBInputStream();
};

class CHBByteStream : public CHBInputStream, public CHBStream {
public:
    CHBByteStream();
    ~CHBByteStream();
    CHBByteStream &operator>>(CHBByteStream &part) __asm__("FUN_0807daf4");
    void clear() __asm__("FUN_0807a1cc");
    void append(const CHBByteStream &stream, unsigned size) __asm__("FUN_0807db64");
    bool operator==(const CHBByteStream &stream) const __asm__("FUN_0807d8e4");
    const unsigned char *data() const __asm__("FUN_0807d964");
    void rewind() { m_position = 0; }
    unsigned size() const { return m_size; }
    unsigned available() const { return m_size > m_position ? m_size - m_position : 0; }

private:
    int m_8[2];
    unsigned m_size;
    unsigned m_position;
};

class CPersistencyVersion {
public:
    CPersistencyVersion(int majorVersion, int minorVersion);
    ~CPersistencyVersion();
    int majorVersion() const { return m_major; }
    int minorVersion() const { return m_minor; }

private:
    unsigned short m_major;
    unsigned short m_minor;
    int m_4;
};

template <class T>
class CHBList {
public:
    CHBList();
    ~CHBList();
    T &operator[](int index);
    const T &operator[](int index) const;
    void append(const T &value);
    void remove(const T &value);
    void insert(int index, int count, const T &value);
    void resize(int count, const T &fill = 0);
    void erase(T value) { remove(value); }
    void prepend(T value) { insert(0, 1, value); }
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CPersistencyDataSet;

CHBStream &operator<<(CHBStream &stream, const CPersistencyDataSet &dataSet) __asm__("FUN_0852359c");

class CPersistencyDataSet {
public:
    CPersistencyDataSet(CHBByteStream &stream);
    CPersistencyDataSet(const unsigned char &setId, const unsigned short &majorVersion,
                        const unsigned short &minorVersion, const CHBByteStream &data, const int &storage,
                        const int &mode);
    virtual ~CPersistencyDataSet();
    int setId() const __asm__("FUN_0851fc68");
    int majorVersion() const __asm__("FUN_0851fc7c");
    int minorVersion() const __asm__("FUN_0851fc90");
    const CHBByteStream &data() const __asm__("FUN_0851fca4");
    int isModified() const __asm__("FUN_0851fcb6");
    int storage() const __asm__("FUN_0851fcd8");
    int storeMode() const __asm__("FUN_0851fce8");
    void clearModified() __asm__("FUN_0851fcc6");
    void setData(const unsigned short &majorVersion, const unsigned short &minorVersion,
                 const CHBByteStream &data, const int &storage, const int &mode) __asm__("FUN_0852347c");

private:
    friend CHBStream &operator<<(CHBStream &stream, const CPersistencyDataSet &dataSet);

    unsigned char m_setId;
    unsigned short m_majorVersion;
    unsigned short m_minorVersion;
    CHBByteStream m_data;
    int m_modified;
    int m_storeMode;
    int m_storage;
};

typedef CHBList<CPersistencyDataSet *> CPersistencyDataSetList;

class CPersistencyResponse {
public:
    CPersistencyResponse() __asm__("FUN_0851fcf8");

    int m_sessionId;
    unsigned m_responseId;
    CHBString m_roleName;
    unsigned char m_profile;
    unsigned char m_setId;
    signed char m_deletedFiles;
    int m_requestType;
};

class CPersistencyEventConsumer {
public:
    virtual ~CPersistencyEventConsumer();
    virtual void onEvent();
    virtual void post();
};

class CPersistencyTransactionEvent {
public:
    CPersistencyTransactionEvent(int type, const CPersistencyResponse &response) __asm__("FUN_085164c8");
    ~CPersistencyTransactionEvent();
    CPersistencyEventConsumer *consumer() __asm__("FUN_085179c8");
    CPersistencyResponse response() const __asm__("FUN_08513e34");
    int type() const { return m_type; }

private:
    int m_type;
    CPersistencyResponse m_response;
};

class CPersistencyClientProxy {
public:
    static CPersistencyClientProxy *getProxy(const char *roleName) __asm__("FUN_085277f4");
    void sendProfileData(int setId, const CPersistencyVersion &version, const CHBByteStream &data)
        __asm__("FUN_085278b8");
    void sendGeneralData(int setId, const CPersistencyVersion &version, const CHBByteStream &data)
        __asm__("FUN_08527920");
};

class CPersistencyInterfaceId;
class CPersistencyClientConsumer;

class CPersistencyFileHeader {
public:
    CPersistencyFileHeader();
    ~CPersistencyFileHeader();
    void setProfile(unsigned char profile) __asm__("FUN_0851fc3c");
    void setRoleName(const CHBString &roleName) { m_roleName = roleName; }

private:
    int m_version[2];
    CHBString m_roleName;
    int m_hasProfile;
    unsigned char m_profile;
};

class CPersistencyDataSetStreams {
public:
    CPersistencyDataSetStreams(const CPersistencyInterfaceId &interfaceId);
    ~CPersistencyDataSetStreams();
    void add(unsigned short setId, const CHBByteStream &stream) __asm__("FUN_0851b774");
    int count() const __asm__("FUN_0851ae9c");

private:
    int m_0[50];
};

class CPersistencyFile {
public:
    CPersistencyFile();
    ~CPersistencyFile();
    void setHeader(const CPersistencyFileHeader &header) __asm__("FUN_0851fc54");
    void setNormalData(const CPersistencyDataSetStreams &streams) __asm__("FUN_0851ff00");
    void setEarlyData(const CPersistencyDataSetStreams &streams) __asm__("FUN_0851ff18");

private:
    CPersistencyFileHeader m_header;
    CPersistencyDataSetStreams m_normalData;
    CPersistencyDataSetStreams m_earlyData;
};

class CPersistencyFileIOObserver {
public:
    CPersistencyFileIOObserver();
    virtual ~CPersistencyFileIOObserver();
};

class CPersistencyFileIO {
public:
    virtual ~CPersistencyFileIO();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void setThreadId(unsigned short *threadId);
    virtual void setObserver(CPersistencyFileIOObserver *observer);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int storeGeneralData(const CPersistencyResponse &response, const CPersistencyFile &file);
    virtual int readGeneralData(CHBByteStream &normal, CHBByteStream &early, const CHBString &roleName);
    virtual void v16();
    virtual int storeProfileData(const CPersistencyResponse &response, const CPersistencyFile &file);
    virtual int readProfileData(CHBByteStream &normal, CHBByteStream &early, const CHBString &roleName,
                                const unsigned char &profile);
    virtual void v19();
    virtual int pendingJobs();
    virtual int isFullyOperable();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void deleteFiles(int files, signed char profile);
    virtual void stop();
};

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
