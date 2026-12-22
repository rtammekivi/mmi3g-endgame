#ifndef CPERSISTENCYFILEIO_H
#define CPERSISTENCYFILEIO_H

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
    CPersistencyResponse &operator=(const CPersistencyResponse &response) __asm__("FUN_085199c8");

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

class CPersistencyInterfaceId {
public:
    CPersistencyInterfaceId(const CPersistencyInterfaceId &id);
    ~CPersistencyInterfaceId();
    CPersistencyInterfaceId &operator=(const CPersistencyInterfaceId &id) __asm__("FUN_0806d09c");

private:
    unsigned short m_0[3];
};

class CPersistencyFileHeader {
public:
    CPersistencyFileHeader();
    ~CPersistencyFileHeader();
    void setProfile(unsigned char profile) __asm__("FUN_0851fc3c");
    void setRoleName(const CHBString &roleName) { m_roleName = roleName; }
    int read(const char *data, unsigned size) __asm__("FUN_085221ec");
    const CHBString &roleName() const { return m_roleName; }
    const CPersistencyInterfaceId &interfaceId() const { return m_interfaceId; }

private:
    CPersistencyInterfaceId m_interfaceId;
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
    CPersistencyFile(const CPersistencyFile &file);
    ~CPersistencyFile();
    void setHeader(const CPersistencyFileHeader &header) __asm__("FUN_0851fc54");
    void setNormalData(const CPersistencyDataSetStreams &streams) __asm__("FUN_0851ff00");
    void setEarlyData(const CPersistencyDataSetStreams &streams) __asm__("FUN_0851ff18");

private:
    CPersistencyFileHeader m_header;
    CPersistencyDataSetStreams m_normalData;
    CPersistencyDataSetStreams m_earlyData;
};

class CPersistencyFileIOJob {
public:
    CPersistencyFileIOJob();
    CPersistencyFileIOJob(const CPersistencyFileIOJob &job);
    ~CPersistencyFileIOJob();

    int m_type;
    int m_4;
    CPersistencyResponse m_response;
    int m_28;
    int m_32;
    unsigned short m_journalId;
    const CHBString *m_exportPath;
    int m_normalData;
    CPersistencyFile m_file;
    int m_468;
    signed char m_files;
    signed char m_profile;
};

class CPersistencyFileCache {
public:
    int count() const { return m_count; }
    int usedSize() const { return m_usedSize; }

private:
    unsigned m_count;
    int m_4[5];
    int m_usedSize;
    int m_28[7];
};

struct CPersistencyFileBuffer {
    char *m_data;
    int m_size;
};

struct CPersistencyKnownFile {
    unsigned char m_profile;
    const char *m_roleName;
};

class CPersistencyKnownFiles {
public:
    unsigned count() const { return m_count; }
    const CPersistencyKnownFile &operator[](unsigned index) const { return m_files[index]; }

private:
    unsigned m_count;
    const CPersistencyKnownFile *m_files;
};

class CHBTimer;
class CHBTimerEvent;

class CPersistencyFileIOObserver {
public:
    CPersistencyFileIOObserver();
    virtual ~CPersistencyFileIOObserver();
};

class CPersistencyFileIO {
public:
    CPersistencyFileIO();
    virtual ~CPersistencyFileIO();
    virtual void v2() __asm__("FUN_08c7839c");
    virtual void v3() __asm__("FUN_08c78408");
    virtual void v4() __asm__("FUN_08c783ec");
    virtual void run() __asm__("FUN_0851f734");
    virtual void setThreadId(unsigned short *threadId) __asm__("FUN_08518eb0");
    virtual void setObserver(CPersistencyFileIOObserver *observer) __asm__("FUN_0851956c");
    virtual int changePath(const CHBString &path) __asm__("FUN_08519580");
    virtual void v9() __asm__("FUN_08523160");
    virtual void v10() __asm__("FUN_08523170");
    virtual int writeData(int fd, int size, const unsigned char *data) __asm__("FUN_08519730");
    virtual void v12() __asm__("FUN_085196f0");
    virtual void v13() __asm__("FUN_0851f420");
    virtual int storeGeneralData(const CPersistencyResponse &response, const CPersistencyFile &file) __asm__("FUN_0851f50c");
    virtual int readGeneralData(CHBByteStream &normal, CHBByteStream &early, const CHBString &roleName) __asm__("FUN_0851c16c");
    virtual void v16() __asm__("FUN_0851f1bc");
    virtual int storeProfileData(const CPersistencyResponse &response, const CPersistencyFile &file) __asm__("FUN_0851f2f0");
    virtual int readProfileData(CHBByteStream &normal, CHBByteStream &early, const CHBString &roleName,
                                const unsigned char &profile) __asm__("FUN_0851c028");
    virtual int exportFiles(const CHBString &path) __asm__("FUN_0851a83c");
    virtual int pendingJobs() __asm__("FUN_08519be0");
    virtual int isFullyOperable() __asm__("FUN_08519b58");
    virtual int testMountPoint(const char *path, int mode) __asm__("FUN_08519ad4");
    virtual void v23() __asm__("FUN_08519b80");
    virtual void v24() __asm__("FUN_08519bb0");
    virtual void v25() __asm__("FUN_0851dedc");
    virtual void deleteFiles(int files, signed char profile) __asm__("FUN_0851a6ec");
    virtual void stop() __asm__("FUN_08519a1c");
    virtual void queueTransactionResponse(const CPersistencyResponse &response) __asm__("FUN_0851a7a8");
    virtual int queueJob(const CPersistencyFileIOJob &job) __asm__("FUN_0851f5f4");
    virtual void v30() __asm__("FUN_0851ea18");
    virtual int readFile(CHBByteStream &data, const CHBString &roleName, const char *path, int early) __asm__("FUN_0851c91c");
    virtual int processTransactionExport(const CPersistencyFileIOJob &job) __asm__("FUN_0851b1a8");
    virtual int openFile(const CHBString &path, const CHBString &name, int write, int create) __asm__("FUN_0851cfbc");
    virtual int storeData(const CHBString &path, const CHBString &name, CHBByteStream &data, int early) __asm__("FUN_0851cd68");
    virtual void processEvent(const CHBTimerEvent *event) __asm__("FUN_0851a91c");

    int waitForPath(const char *path, int mode) __asm__("FUN_08519284");
    int waitForMedium(const CPersistencyFileIOJob &job) __asm__("FUN_085193a4");
    int writeJournal(const CPersistencyFileIOJob &job) __asm__("FUN_08519488");
    int getFreeStorage(int early, int &free) __asm__("FUN_08519a54");
    int writeToOpenFile(int fd, const char *path, CHBByteStream &data) __asm__("FUN_08519d14");
    int removeFile(const CHBString &path, const CHBString &name) __asm__("FUN_08519f44");
    int isKnownFile(const CHBString &roleName, unsigned profile) const __asm__("FUN_0851a0ac");
    int isFileOfProfile(unsigned profile, int files, const CHBString &name) __asm__("FUN_0851a14c");
    int checkHeader(const CPersistencyFileBuffer &buffer, const CHBString &fileName) __asm__("FUN_0851a42c");

private:
    int m_4[11];
    CHBString m_normalPath;
    CHBString m_earlyPath;
    int m_56[2];
    int m_normalLimit;
    int m_earlyLimit;
    int m_72[2];
    CHBString m_journalPath;
    int m_84[248];
    CPersistencyFileBuffer m_buffer;
    int m_1084[2];
    void *m_platformExport;
    int m_1096[3];
    int m_retryDelay;
    CHBTimer *m_cleanupTimer;
    CHBString m_journalName;
    CPersistencyFileCache m_earlyFiles;
    CPersistencyFileCache m_normalFiles;
    const CPersistencyKnownFiles *m_knownFiles;
    int m_1236;
    CPersistencyInterfaceId m_interfaceId;
};

#endif
