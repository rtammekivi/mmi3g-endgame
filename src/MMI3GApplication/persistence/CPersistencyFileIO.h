#ifndef CPERSISTENCYFILEIO_H
#define CPERSISTENCYFILEIO_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "CPersistencyFileCache.h"
#include "CPersistencyTimer.h"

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
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int read(unsigned char *data, unsigned size);
};

class CHBByteStream : public CHBInputStream, public CHBStream {
public:
    CHBByteStream();
    CHBByteStream(int capacity);
    ~CHBByteStream();
    CHBByteStream &operator>>(CHBByteStream &part) __asm__("FUN_0807daf4");
    CHBByteStream &operator=(const CHBByteStream &stream) __asm__("FUN_0807d6b4");
    void clear() __asm__("FUN_0807a1cc");
    void append(const CHBByteStream &stream, unsigned size) __asm__("FUN_0807db64");
    bool operator==(const CHBByteStream &stream) const __asm__("FUN_0807d8e4");
    const unsigned char *data() const __asm__("FUN_0807d964");
    void rewind() { m_position = 0; }
    unsigned size() const { return m_size; }
    unsigned capacity() const { return m_capacity; }
    unsigned available() const { return m_size > m_position ? m_size - m_position : 0; }

private:
    int m_8;
    unsigned m_capacity;
    unsigned m_size;
    unsigned m_position;
};

inline int writeText(CHBStream &stream, const char *text, unsigned size)
{
    return stream.write((const unsigned char *)text, size);
}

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
    T &first();
    void removeFirst();
    void remove(int first, int last);
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    T *m_items;
    T m_default;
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
    CPersistencyInterfaceId(int majorVersion, int minorVersion);
    CPersistencyInterfaceId(const CPersistencyInterfaceId &id);
    ~CPersistencyInterfaceId();
    CPersistencyInterfaceId &operator=(const CPersistencyInterfaceId &id) __asm__("FUN_0806d09c");
    int operator==(const CPersistencyInterfaceId &id) const __asm__("FUN_0836a704");
    int isCompatible(const CPersistencyInterfaceId &id) const __asm__("FUN_0807a182");

private:
    unsigned short m_0[3];
};

class CPersistencyFileHeader;

CHBInputStream &operator>>(CHBInputStream &stream, CPersistencyFileHeader &header) __asm__("FUN_085220b0");

class CPersistencyFileHeader {
public:
    friend CHBInputStream &operator>>(CHBInputStream &stream, CPersistencyFileHeader &header);

    CPersistencyFileHeader &operator=(const CPersistencyFileHeader &header) __asm__("FUN_08518df0");
    void setInterfaceId(const CPersistencyInterfaceId &interfaceId) { m_interfaceId = interfaceId; }
    CPersistencyFileHeader();
    ~CPersistencyFileHeader();
    void setProfile(unsigned char profile) __asm__("FUN_0851fc3c");
    void setRoleName(const CHBString &roleName) { m_roleName = roleName; }
    int read(const char *data, unsigned size) __asm__("FUN_085221ec");
    const CHBString &roleName() const { return m_roleName; }
    unsigned char profile() const { return m_profile; }
    int size() const __asm__("FUN_08522024");
    const CPersistencyInterfaceId &interfaceId() const { return m_interfaceId; }

private:
    CPersistencyInterfaceId m_interfaceId;
    CHBString m_roleName;
    int m_hasProfile;
    unsigned char m_profile;
};

struct CPersistencyDataSetPosition {
    CPersistencyDataSetPosition(unsigned offset, unsigned size);
    CPersistencyDataSetPosition &operator=(const CPersistencyDataSetPosition &position) __asm__("FUN_08521fbe");

    unsigned m_offset;
    unsigned m_size;
};

class CPersistencyDataSetIndex {
public:
    CPersistencyDataSetIndex(const CPersistencyInterfaceId &interfaceId);
    ~CPersistencyDataSetIndex();
    CPersistencyDataSetIndex &operator=(const CPersistencyDataSetIndex &index) __asm__("FUN_0851ab7c");
    CPersistencyDataSetIndex &assignPositions(const CPersistencyDataSetIndex &index) __asm__("FUN_0851ab40");
    void setOffset(unsigned offset) __asm__("FUN_08518db4");
    unsigned offset() const __asm__("FUN_08521f2c");
    int read(const char *data, unsigned size) __asm__("FUN_08522c44");
    int readUnchecked(const char *data, unsigned size) __asm__("FUN_08522a60");
    int readChecked(const char *data, unsigned size) __asm__("FUN_08522808");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_08522780");
    CHBStream &write(CHBStream &stream) const __asm__("FUN_08522528");
    int set(const unsigned short &setId, const CPersistencyDataSetPosition &position) __asm__("FUN_085222b8");
    int count() const __asm__("FUN_08c7bdf6");
    void clear() __asm__("FUN_08c7bd04");
    void *first() const __asm__("FUN_08c7bdbc");
    void *next(void *entry) const __asm__("FUN_08c7bd84");
    unsigned short setId(void *entry) const __asm__("FUN_0852230c");
    CPersistencyDataSetPosition &position(void *entry) const __asm__("FUN_08522328");
    int size() const __asm__("FUN_08522340");
    void *find(unsigned short setId) const __asm__("FUN_08c7bd40");
    int contains(unsigned short setId) const { return find(setId) != 0; }
    CPersistencyDataSetPosition &operator[](const unsigned short &setId) __asm__("FUN_0851ae80");

private:
    int m_0[18];
    CPersistencyDataSetPosition m_default;
    unsigned m_offset;
    int m_dataSize;
    CPersistencyInterfaceId m_interfaceId;
};

class CPersistencyStreamMap {
public:
    CPersistencyStreamMap(const CHBByteStream &fallback);
    ~CPersistencyStreamMap();

private:
    int m_0[24];
};

class CPersistencyDataSetStreams;

CHBStream &operator<<(CHBStream &stream, const CPersistencyDataSetStreams &streams) __asm__("FUN_085225c0");

class CPersistencyDataSetStreams {
public:
    friend CHBStream &operator<<(CHBStream &stream, const CPersistencyDataSetStreams &streams);

    CPersistencyDataSetStreams(const CPersistencyInterfaceId &interfaceId);
    ~CPersistencyDataSetStreams();
    CPersistencyDataSetStreams &operator=(const CPersistencyDataSetStreams &streams) __asm__("FUN_0851abd8");
    int add(unsigned short setId, const CHBByteStream &stream) __asm__("FUN_0851b774");
    int replace(const unsigned short &setId, const CHBByteStream &stream) __asm__("FUN_0851b720");
    int count() const __asm__("FUN_0851ae9c");
    int size() const __asm__("FUN_08522404");
    CPersistencyDataSetIndex index() const __asm__("FUN_0851ace4");
    int read(const char *data, unsigned size) __asm__("FUN_08522d24");
    void write(CHBByteStream &stream) const __asm__("FUN_085224ac");
    void clear() __asm__("FUN_08c7bd04");
    void setIndex(const CPersistencyDataSetIndex &index) __asm__("FUN_0851abc0");
    void setInterfaceId(const CPersistencyInterfaceId &interfaceId) { m_interfaceId = interfaceId; }
    void *first() const __asm__("FUN_08c7bdbc");
    void *next(void *entry) const __asm__("FUN_08c7bd84");
    unsigned short setId(void *entry) const __asm__("FUN_0851b6d0");
    const CHBByteStream &stream(void *entry) const __asm__("FUN_0851b6ec");

private:
    CPersistencyStreamMap m_streams;
    CPersistencyDataSetIndex m_index;
    CPersistencyInterfaceId m_interfaceId;
};

class CPersistencyFile {
public:
    CPersistencyFile();
    CPersistencyFile(const CPersistencyFile &file);
    CPersistencyFile &operator=(const CPersistencyFile &file) __asm__("FUN_0851ac20");
    ~CPersistencyFile();
    const CPersistencyFileHeader &header() const __asm__("FUN_08518e34");
    const CPersistencyDataSetStreams &normalData() const __asm__("FUN_08518e44");
    const CPersistencyDataSetStreams &earlyData() const __asm__("FUN_08518e56");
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
    char *m_data;
    int m_size;
    unsigned short m_journalId;
    CHBString *m_fileName;
    int m_isEarly;
    CPersistencyFile m_file;
    int m_468;
    signed char m_files;
    signed char m_profile;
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

class CPersistencyExportHandler {
public:
    unsigned maximumSize() __asm__("FUN_08518b44");
    int convert(const CHBByteStream &data, CHBByteStream &output) __asm__("FUN_08518b84");
};

class CPersistencyMutex {
public:
    CPersistencyMutex(int count, int shared);
    ~CPersistencyMutex();
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0[2];
};

class CPersistencyState {
public:
    enum { NOT_AVAILABLE = 0, READ_ONLY = 1, FULLY_OPERABLE = 2, SHUTDOWN = 3 };

    static CPersistencyState *instance() __asm__("FUN_085165c8");
    void setState(int state) __asm__("FUN_08516608");
    int state() const __asm__("FUN_08516618");
};

class CPersistencyFileIOObserver {
public:
    CPersistencyFileIOObserver();
    virtual ~CPersistencyFileIOObserver();
};

class CPersistencyThread {
public:
    CPersistencyThread();
    virtual ~CPersistencyThread();

private:
    int m_4[10];
};

class CPersistencySysCtrlConfig;

class CPersistencyFileIOBase : public CPersistencyThread {
public:
    CPersistencyFileIOBase(CPersistencySysCtrlConfig &config);
    virtual ~CPersistencyFileIOBase();

protected:
    CHBString m_dataPath;
    CHBString m_earlyPath;
    CHBString m_normalPath;
    CPersistencyFileIOObserver *m_observer;
    unsigned char m_numberOfProfiles;
    int m_normalLimit;
    int m_earlyLimit;
    int m_newFileLimit;
    unsigned char m_fillPercentage;
    unsigned short m_maxJobs;
    CHBString m_journalPath;
};

class CPersistencyFileIO : public CPersistencyFileIOBase, public CHBTimerListener {
public:
    CPersistencyFileIO(CPersistencyFileIO **instance, CPersistencySysCtrlConfig &config);
    virtual ~CPersistencyFileIO();
    virtual void v2() __asm__("FUN_08c7839c");
    virtual void v3() __asm__("FUN_08c78408");
    virtual void v4() __asm__("FUN_08c783ec");
    virtual int run() __asm__("FUN_0851f734");
    virtual void setThreadId(unsigned short *threadId) __asm__("FUN_08518eb0");
    virtual void setObserver(CPersistencyFileIOObserver *observer) __asm__("FUN_0851956c");
    virtual int changePath(const CHBString &path) __asm__("FUN_08519580");
    virtual void v9() __asm__("FUN_08523160");
    virtual void v10() __asm__("FUN_08523170");
    virtual int writeData(int fd, int size, const unsigned char *data) __asm__("FUN_08519730");
    virtual void v12() __asm__("FUN_085196f0");
    virtual int storeGeneralData(const CPersistencyResponse &response, const CHBByteStream &data, int early) __asm__("FUN_0851f420");
    virtual int storeGeneralData(const CPersistencyResponse &response, const CPersistencyFile &file) __asm__("FUN_0851f50c");
    virtual int readGeneralData(CHBByteStream &normal, CHBByteStream &early, const CHBString &roleName) __asm__("FUN_0851c16c");
    virtual int storeProfileData(const CPersistencyResponse &response, const CHBByteStream &data, int early) __asm__("FUN_0851f1bc");
    virtual int storeProfileData(const CPersistencyResponse &response, const CPersistencyFile &file) __asm__("FUN_0851f2f0");
    virtual int readProfileData(CHBByteStream &normal, CHBByteStream &early, const CHBString &roleName,
                                const unsigned char &profile) __asm__("FUN_0851c028");
    virtual int exportFiles(const CHBString &path) __asm__("FUN_0851a83c");
    virtual int pendingJobs() __asm__("FUN_08519be0");
    virtual int isFullyOperable() __asm__("FUN_08519b58");
    virtual int testMountPoint(const char *path, int mode) __asm__("FUN_08519ad4");
    virtual void v23() __asm__("FUN_08519b80");
    virtual void v24() __asm__("FUN_08519bb0");
    virtual int setFullyOperable(const int &operable) __asm__("FUN_0851dedc");
    virtual void deleteFiles(int files, signed char profile) __asm__("FUN_0851a6ec");
    virtual void stop() __asm__("FUN_08519a1c");
    virtual void queueTransactionResponse(const CPersistencyResponse &response) __asm__("FUN_0851a7a8");
    virtual int queueJob(const CPersistencyFileIOJob &job) __asm__("FUN_0851f5f4");
    virtual int processTransactionStoreData(const CPersistencyFileIOJob &job) __asm__("FUN_0851ea18");
    virtual int readFile(CHBByteStream &data, const CHBString &roleName, const CHBString &fileName, int early)
        __asm__("FUN_0851c91c");
    virtual int processTransactionExport(const CPersistencyFileIOJob &job) __asm__("FUN_0851b1a8");
    virtual int openForWriting(const CHBString &path, const CHBString &name, int thread, int skipSmall) __asm__("FUN_0851cfbc");
    virtual int openForReading(const CHBString &path, const CHBString &name, int thread, int skipSmall) __asm__("FUN_0851cd68");
    virtual void processEvent(const CHBTimerEvent *event) __asm__("FUN_0851a91c");

    CHBByteStream getStreamFromFile(const CPersistencyDataSetStreams *changes) __asm__("FUN_0851b7d8");
    int storeData(const CHBString &path, const CPersistencyFileIOJob &job, int early) __asm__("FUN_0851e4a4");
    int cleanUp(const CPersistencyFileIOJob &job) __asm__("FUN_0851ecf0");
    void addTestMountPointTransaction() __asm__("FUN_0851f0e8");
    int processTransactionResponse(const CPersistencyFileIOJob &job) __asm__("FUN_0851f6b0");
    void removeTemporaryFiles() __asm__("FUN_0851a404");
    char *copyStream(const CHBByteStream &data) __asm__("FUN_08518e6c");
    int makeRoom(const CHBString &path, int early) __asm__("FUN_0851beec");
    int rewriteFile(const CHBString &path, const CHBString &name, int early,
                    const CPersistencyDataSetStreams *changes) __asm__("FUN_0851bb7c");
    void scanDirectory(CPersistencyFileCache &files, int early) __asm__("FUN_0851da98");
    void processDeleteFiles(CPersistencyFileIOJob &job) __asm__("FUN_0851dcd0");
    int waitForPath(const char *path, int mode) __asm__("FUN_08519284");
    int waitForMedium(const CPersistencyFileIOJob &job) __asm__("FUN_085193a4");
    int writeJournal(const CPersistencyFileIOJob &job) __asm__("FUN_08519488");
    int getFreeStorage(int early, int &free) __asm__("FUN_08519a54");
    int writeToOpenFile(int fd, const char *path, CHBByteStream &data) __asm__("FUN_08519d14");
    int removeFile(const CHBString &path, const CHBString &name) __asm__("FUN_08519f44");
    void closeAndRemove(int fd, const CHBString &path, const CHBString &name) __asm__("FUN_0851c7f4");
    int isNewFileRequired(const CHBString &name, int size, int early) __asm__("FUN_0851c314");
    int isKnownFile(const CHBString &roleName, unsigned profile) const __asm__("FUN_0851a0ac");
    int isFileOfProfile(unsigned profile, int files, const CHBString &name) __asm__("FUN_0851a14c");
    int checkHeader(const CPersistencyFileBuffer &buffer, const CHBString &fileName) __asm__("FUN_0851a42c");

private:
    void startCleanupTimer();

    CHBList<CPersistencyFileIOJob> m_jobs;
    CHBList<CPersistencyFileIOJob> m_finishedJobs;
    CPersistencyFileBuffer m_buffer;
    CPersistencyFileBuffer m_readBuffer;
    CPersistencyExportHandler *m_exportHandler;
    CPersistencyMutex m_mutex;
    unsigned short m_threadId;
    int m_retryDelay;
    CHBTimer *m_cleanupTimer;
    CHBString m_journalName;
    CPersistencyFileCache m_earlyFiles;
    CPersistencyFileCache m_normalFiles;
    const CPersistencyKnownFiles *m_knownFiles;
    int m_reservedSize;
    CPersistencyInterfaceId m_interfaceId;
};

#endif
