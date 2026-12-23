#ifndef CASWDLCURRENTDEVICES_H
#define CASWDLCURRENTDEVICES_H

#pragma interface

#include "CASWDownloadCtrlDataContainer.h"

class CSwdlIdVector {
public:
    CSwdlIdVector(int capacity, int increment);
    CSwdlIdVector(const CSwdlIdVector &other);
    ~CSwdlIdVector();
    void append(const unsigned &id) __asm__("FUN_08661bc0");
    int count() const __asm__("FUN_0866c948");
    const unsigned &operator[](int i) const __asm__("FUN_0866c9f0");

private:
    void *m_vtable;
    CHBList<unsigned> m_items;
};

struct CSwdlCurrentDevice {
    CSwdlCurrentDevice(const CSwdlString &name, unsigned char hwInstance, int type);

    CSwdlString m_name;
    unsigned char m_hwInstance;
    int m_type;
};

struct CSwdlCurrentDeviceMapEntry {
    unsigned m_id;
    CSwdlCurrentDevice m_device;
};

struct CSwdlIntMapEntry {
    unsigned m_id;
    int m_value;
};

struct CSwdlFlagMapEntry {
    unsigned m_id;
    int m_value;
};

struct CSwdlOpenRequest {
    int m_handle;
};

struct CSwdlStringMapEntry {
    unsigned m_id;
    CSwdlString m_value;
};

extern const unsigned checksumStart[] __asm__("d_09a5a024");

class CSwdlCrc32 {
public:
    CSwdlCrc32(int type);
    ~CSwdlCrc32();
    void add(unsigned char value) __asm__("FUN_08c7cdf4");
    unsigned checksum() const { return m_checksum; }

private:
    void *m_vtable;
    int m_type;
    unsigned m_checksum;
};

class CSwdlTransfer {
public:
    CSwdlTransfer(int type);
    virtual ~CSwdlTransfer();
    void add(unsigned char value) __asm__("FUN_08c7cdf4");
    void start() { m_checksum = checksumStart[m_type]; }
    unsigned checksum() const { return m_checksum; }

private:
    int m_type;
    unsigned m_checksum;
};

struct CSwdlInflateData {
    unsigned char *m_nextIn;
    unsigned m_availableIn;
    unsigned m_totalIn;
    unsigned char *m_nextOut;
    unsigned m_availableOut;
    unsigned m_totalOut;
    const char *m_message;
    void *m_state;
    void *m_allocate;
    void *m_free;
    void *m_opaque;
    int m_2c[3];
};

struct CSwdlInflateDataMapEntry {
    CSwdlInflateDataMapEntry(const unsigned &id, const CSwdlInflateData &value);
    ~CSwdlInflateDataMapEntry();

    unsigned m_id;
    CSwdlInflateData m_value;
};

class CSwdlCurrentDeviceMap {
public:
    CSwdlCurrentDeviceMap();
    ~CSwdlCurrentDeviceMap();
    int count() const { return m_count; }
    const CSwdlCurrentDeviceMapEntry &at(int i) const __asm__("FUN_0865c830");
    const CSwdlCurrentDevice &valueAt(int i) const __asm__("FUN_0865c868");
    int find(const unsigned &id) const __asm__("FUN_08661234");
    void insert(const unsigned &id, const CSwdlCurrentDevice &device) __asm__("FUN_08661ec8");
    void remove(int i) __asm__("FUN_08662460");

private:
    int m_count;
    int m_data[10];
};

class CSwdlEventMap {
public:
    CSwdlEventMap();
    ~CSwdlEventMap();
    int count() const { return m_count; }
    int find(const unsigned &id) const __asm__("FUN_08661954");
    void set(const unsigned &id, const int &value) __asm__("FUN_0866477c");
    void remove(int first, int last) __asm__("FUN_08662b84");

private:
    int m_count;
    int m_data[6];
};

class CSwdlStateMap {
public:
    CSwdlStateMap();
    ~CSwdlStateMap();
    int count() const { return m_count; }
    const int &valueAt(int i) const __asm__("FUN_0865d70c");
    int find(const unsigned &id) const __asm__("FUN_08661ab8");
    void set(const unsigned &id, const int &value) __asm__("FUN_086644c0");
    void remove(int first, int last) __asm__("FUN_08662bfc");

private:
    int m_count;
    int m_data[6];
};

class CSwdlStringMap {
public:
    CSwdlStringMap();
    ~CSwdlStringMap();
    int count() const { return m_count; }
    const CSwdlStringMapEntry &at(int i) const __asm__("FUN_0865c7e0");
    const CSwdlString &valueAt(int i) const __asm__("FUN_0865c818");
    int find(const unsigned &id) const __asm__("FUN_0865f88c");
    void set(const unsigned &id, const CSwdlString &value) __asm__("FUN_086637f0");
    void remove(int i) __asm__("FUN_08662300");

private:
    int m_count;
    int m_data[8];
};

class CSwdlCharMap {
public:
    CSwdlCharMap();
    ~CSwdlCharMap();
    int count() const { return m_count; }
    const char &valueAt(int i) const __asm__("FUN_0865d634");
    int find(const unsigned &id) const __asm__("FUN_086617e8");
    void set(const unsigned &id, const char &value) __asm__("FUN_08664d2c");
    void remove(int i) __asm__("FUN_08662a84");

private:
    int m_count;
    int m_data[6];
};

class CSwdlIntMap {
public:
    CSwdlIntMap();
    ~CSwdlIntMap();
    int count() const { return m_count; }
    const CSwdlIntMapEntry &at(int i) const __asm__("FUN_0865c730");
    const int &valueAt(int i) const __asm__("FUN_0865c7c8");
    int find(const unsigned &id) const __asm__("FUN_0865f2b8");
    void set(const unsigned &id, const unsigned &value) __asm__("FUN_08663be4");
    void remove(int i) __asm__("FUN_086620f0");
    void remove(int first, int last) __asm__("FUN_08662078");

private:
    int m_count;
    int m_data[6];
};

class CSwdlFlagMap {
public:
    CSwdlFlagMap();
    ~CSwdlFlagMap();
    int count() const { return m_count; }
    const CSwdlFlagMapEntry &at(int i) const __asm__("FUN_08114250");
    const int &valueAt(int i) const __asm__("FUN_0865d038");
    int find(const unsigned &id) const __asm__("FUN_0865ff88");
    void set(const unsigned &id, const int &value) __asm__("FUN_086650b4");
    void remove(int i) __asm__("FUN_08662af8");
    void clear() __asm__("FUN_086689c8");

private:
    int m_count;
    int m_data[6];
};

class CSwdlProgressMap {
public:
    CSwdlProgressMap();
    ~CSwdlProgressMap();
    int count() const { return m_count; }
    int find(const unsigned &id) const __asm__("FUN_08660f50");
    void remove(int first, int last) __asm__("FUN_08662c74");

private:
    int m_count;
    int m_data[6];
};

class CSwdlSpeedMap {
public:
    CSwdlSpeedMap();
    ~CSwdlSpeedMap();
    int count() const { return m_count; }
    int find(const unsigned &id) const __asm__("FUN_086610c8");
    void remove(int i) __asm__("FUN_08662998");

private:
    int m_count;
    int m_data[6];
};

class CSwdlModeMap {
public:
    CSwdlModeMap();
    ~CSwdlModeMap();
    int count() const { return m_count; }
    const int &valueAt(int i) const __asm__("FUN_0865d49c");
    int find(const unsigned &id) const __asm__("FUN_08660dd8");
    void remove(int i) __asm__("FUN_08662e54");

private:
    int m_count;
    int m_data[6];
};

class CSwdlFileMap {
public:
    CSwdlFileMap();
    ~CSwdlFileMap();
    int count() const { return m_count; }
    int find(const unsigned &id) const __asm__("FUN_08660c6c");
    void remove(int first, int last) __asm__("FUN_08662d64");

private:
    int m_count;
    int m_data[6];
};

class CSwdlOpenRequestMap {
public:
    CSwdlOpenRequestMap();
    ~CSwdlOpenRequestMap();
    int count() const { return m_count; }
    CSwdlOpenRequest *&valueAt(int i) const __asm__("FUN_0865cf10");
    int find(const unsigned &id) const __asm__("FUN_08660aa8");
    void set(const unsigned &id, CSwdlOpenRequest *const &value) __asm__("FUN_0866702c");
    void remove(int i) __asm__("FUN_08662780");
    void clear() __asm__("FUN_08667288");

private:
    int m_count;
    int m_data[6];
};

class CSwdlBufferMap {
public:
    CSwdlBufferMap();
    ~CSwdlBufferMap();
    int count() const { return m_count; }
    char *&valueAt(int i) const __asm__("FUN_0865cfe8");
    int find(const unsigned &id) const __asm__("FUN_0865fdb0");
    int set(const unsigned &id, char *const &value) __asm__("FUN_08666370");
    void remove(int i) __asm__("FUN_086628ac");
    void clear() __asm__("FUN_08666690");

private:
    int m_count;
    int m_data[6];
};

class CSwdlTimerMap {
public:
    CSwdlTimerMap();
    ~CSwdlTimerMap();
    int count() const { return m_count; }
    int find(const unsigned &id) const __asm__("FUN_08660738");
    void remove(int i) __asm__("FUN_08662ee4");

private:
    int m_count;
    int m_data[6];
};

class CSwdlTransferMap {
public:
    CSwdlTransferMap();
    ~CSwdlTransferMap();
    int count() const { return m_count; }
    CSwdlTransfer *&valueAt(int i) const __asm__("FUN_0865d354");
    int find(const unsigned &id) const __asm__("FUN_086609a8");
    void set(const unsigned &id, CSwdlTransfer *const &value) __asm__("FUN_0866751c");
    void remove(int first, int last) __asm__("FUN_08662cec");
    void clear() __asm__("FUN_08667784");

private:
    int m_count;
    int m_data[6];
};

class CSwdlRequestMap {
public:
    CSwdlRequestMap();
    ~CSwdlRequestMap();
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[6];
};

class CSwdlInflateDataMap {
public:
    CSwdlInflateDataMap();
    ~CSwdlInflateDataMap();
    int count() const { return m_count; }
    CSwdlInflateData &valueAt(int i) const __asm__("FUN_0865d184");
    int find(const unsigned &id) const __asm__("FUN_086604c4");
    void set(const unsigned &id, const CSwdlInflateData &value) __asm__("FUN_0866850c");
    int search(const CSwdlInflateDataMapEntry &entry) const __asm__("FUN_0866046c");

private:
    int m_count;
    int m_data[19];
};

class CSwdlResultMap {
public:
    CSwdlResultMap();
    ~CSwdlResultMap();
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[6];
};

class CASWDLCurrentDevices {
public:
    CASWDLCurrentDevices(CSwdlMutex *mutex);
    virtual ~CASWDLCurrentDevices();
    int defaultMode(unsigned id) const __asm__("FUN_08660e1c");
    void setInstance(unsigned id, unsigned instance) __asm__("FUN_08663e28");
    void clearFiles(unsigned id) __asm__("FUN_086640c0");
    void setEvent(unsigned id, int event, int isNotified) __asm__("FUN_086647e0");
    int setUserInfo(unsigned id, int state, const CSwdlString &text) __asm__("FUN_0866489c");
    void setHardware(unsigned id, char hardware, int isNotified) __asm__("FUN_08664d90");
    void setCriticalUnlockDuringFlashTimeout(const CHBList<unsigned> &ids) __asm__("FUN_08665220");
    void setRebooting(unsigned id, int isRebooting) __asm__("FUN_086652e0");
    char *uploadBuffer(unsigned id) __asm__("FUN_086663ac");
    CSwdlOpenRequest *openRequest(unsigned id) __asm__("FUN_08667090");
    CSwdlTransfer *transfer(unsigned id) __asm__("FUN_08667580");
    void clear(unsigned id) __asm__("FUN_08662efc");
    CSwdlInflateData &inflateData(unsigned id, int isRequired) __asm__("FUN_08668570");
    void checkUnexpectedUnlocks(int isRebootExpected) __asm__("FUN_08668a04");
    void setUnexpectedUnlockOccuredDuringDownload(int isExpected) __asm__("FUN_08668b0c");
    int eventOf(unsigned id) const __asm__("FUN_08661998");
    CSwdlString userInfoText(unsigned id) const __asm__("FUN_0865f8f0");
    void setProgress(unsigned id, int current, int total) __asm__("FUN_08664058");
    void clearLast(unsigned id) __asm__("FUN_08662b10");
    void removeFrom(unsigned id, CSwdlStringMap &map) __asm__("FUN_08662318");
    void removeFrom(unsigned id, CSwdlIntMap &map) __asm__("FUN_08662108");
    unsigned idOfInstance(int instance) const __asm__("FUN_0865c744");
    CSwdlString dumpUniqueNames() const __asm__("FUN_0865c880");
    CSwdlString dumpHwInstances() const __asm__("FUN_0865c978");
    CSwdlString dumpNames() const __asm__("FUN_0865ca48");
    CSwdlString dumpIds() const __asm__("FUN_0865cd40");
    int containsName(const CSwdlString &name) const __asm__("FUN_0865cc34");
    int contains(const CSwdlString &name, int hwInstance) const __asm__("FUN_0865ccac");
    int hasCriticalUnlockDuringFlashTimeout() const __asm__("FUN_0865d050");
    void getProgress(unsigned id, int &current, int &total) const __asm__("FUN_0865f658");
    void getFile(unsigned id, CSwdlString &name, CSwdlString &path, int &type) const __asm__("FUN_0865fabc");
    int getUnexpectedUnlockOccuredDuringDownload(unsigned id) const __asm__("FUN_0865ffcc");
    int getCriticalUnlockDuringFlashTimeout(unsigned id) const __asm__("FUN_08660088");
    int isRebooting(unsigned id) const __asm__("FUN_08660144");
    void continueOpenRequests() const __asm__("FUN_08660aec");
    CSwdlString getUserInfoFilePath(unsigned id) const __asm__("FUN_08661298");
    CSwdlString uniqueName(unsigned id) const __asm__("FUN_08661548");
    unsigned idOfUniqueName(const CSwdlString &name) const __asm__("FUN_086615ec");
    int getUserInfo(unsigned id, CSwdlString &text) const __asm__("FUN_08661afc");
    CSwdlIdVector idsWithCriticalUnlock() const __asm__("FUN_08661bd8");
    void add(unsigned id, const CSwdlString &name, unsigned char hwInstance, int type) __asm__("FUN_08661fa0");
    CSwdlIdVector removeObsoleteDevices() __asm__("FUN_08662478");
    void remove(unsigned id) __asm__("FUN_08662654");
    void removeOpenRequest(unsigned id) __asm__("FUN_08662798");
    void notifyChanged() __asm__("FUN_0865bb54");
    int count() const __asm__("FUN_0865c664");
    CSwdlDevice *descriptionAt(int i) const __asm__("FUN_0865cb10");
    void setBlockSize(unsigned id, int size) __asm__("FUN_08663ec8");
    int downloadError(unsigned id) const __asm__("FUN_08660620");
    int isKeepAliveRunning(unsigned id) const __asm__("FUN_086616e0");
    int isKeepAliveRequested(unsigned id) const __asm__("FUN_08661694");
    void clearKeepAlive(unsigned id) __asm__("FUN_08662600");
    int transferState(unsigned id) const __asm__("FUN_0866110c");
    void setTransferState(unsigned id, int state) __asm__("FUN_086659cc");
    int isReadRetried(unsigned id) const __asm__("FUN_0866023c");
    void setReadRetried(unsigned id, int isRetried) __asm__("FUN_086653b4");
    int openMode(unsigned id) const __asm__("FUN_08660f94");
    void setRequestedFile(unsigned id, const CSwdlString &device, const CSwdlString &file, int type) __asm__("FUN_08663fd4");
    void setFilePath(unsigned id, const CSwdlString &path) __asm__("FUN_08663944");
    void setOpenMode(unsigned id, int mode) __asm__("FUN_086656c0");
    unsigned instanceOf(unsigned id) const __asm__("FUN_0866148c");
    void setUnlocked(unsigned id, int isUnlocked) __asm__("FUN_08665118");
    unsigned hwInstanceAt(int i) const __asm__("FUN_0865cb88");
    void setCriticalUnlock(unsigned id, int isCritical) __asm__("FUN_0866519c");
    void addPrevious(unsigned id, const CSwdlString &name, unsigned instance) __asm__("FUN_08661f2c");
    int handleOf(unsigned id) const __asm__("FUN_0865f544");
    void removeInstance(unsigned instance) __asm__("FUN_0866222c");
    void removePrevious(unsigned id) __asm__("FUN_0866236c");
    void clearTransfers() __asm__("FUN_08665ba8");
    void setFlashTimeout(unsigned id, int timeout) __asm__("FUN_08663c48");
    char *cache(unsigned id) const __asm__("FUN_0865fe60");
    void setCache(unsigned id, char *cache) __asm__("FUN_086664f0");
    int clientHandle(unsigned id) const __asm__("FUN_0865f4d8");
    unsigned cachePosition(unsigned id) const __asm__("FUN_08660890");
    unsigned readPosition(unsigned id) const __asm__("FUN_086607d8");
    void setReadPosition(unsigned id, unsigned position) __asm__("FUN_08666ce4");
    int cachedSize(unsigned id) const __asm__("FUN_08660834");
    char *clientBuffer(unsigned id) const __asm__("FUN_0865fdf4");
    void setClientBuffer(unsigned id, char *buffer) __asm__("FUN_086664a0");
    int clientSize(unsigned id) const __asm__("FUN_0865f420");
    void setClientSize(unsigned id, int size) __asm__("FUN_08663d38");
    unsigned requestedSize(unsigned id) const __asm__("FUN_086603a8");
    void setRequestedSize(unsigned id, unsigned short size) __asm__("FUN_086688f0");
    void removeClientHandle(unsigned id) __asm__("FUN_086621d0");
    void clearInstance(unsigned id) __asm__("FUN_0866215c");
    void setOpenTime(unsigned id, unsigned time) __asm__("FUN_08666c94");
    void setRepositioning(unsigned id, int isRepositioning) __asm__("FUN_08665364");
    void setDownloadError(unsigned id, int error) __asm__("FUN_0866825c");
    void setMode(unsigned id, int mode) __asm__("FUN_08665ef8");
    int readSize(unsigned id) const __asm__("FUN_0865f47c");
    void setReadSize(unsigned id, int size) __asm__("FUN_08663d88");
    int checksumPosition(unsigned id) const __asm__("FUN_0865f3c4");
    void setChecksumPosition(unsigned id, int position) __asm__("FUN_08663ce8");
    void setClientHandle(unsigned id, int handle) __asm__("FUN_08663dd8");
    void setFileState(unsigned id, int state) __asm__("FUN_08666988");
    void setFileName(unsigned id, const CSwdlString &name) __asm__("FUN_086638f4");
    void setSection(unsigned id, const CSwdlString &section) __asm__("FUN_086638a4");
    void setErrorCode(unsigned id, int code) __asm__("FUN_08663c98");
    void setErrorText(unsigned id, const CSwdlString &text) __asm__("FUN_08663854");
    CSwdlString fileName(unsigned id) const __asm__("FUN_0865fa50");
    int blockIndex(unsigned id) const __asm__("FUN_0866077c");
    void resetModes() __asm__("FUN_086660d4");
    void setDefaultMode(int mode) __asm__("FUN_0865bbdc");
    int fileSize(unsigned id) const __asm__("FUN_0865f6e4");
    CSwdlString section(unsigned id) const __asm__("FUN_0865f9e4");
    int fileState(unsigned id) const __asm__("FUN_08660cb0");
    void setCachePosition(unsigned id, unsigned position) __asm__("FUN_08666d84");
    void removeCache(unsigned id) __asm__("FUN_086628c4");
    void clearKeepAlives() __asm__("FUN_08663b20");
    void clearModes() __asm__("FUN_08664ffc");
    void clearErrors() __asm__("FUN_08663544");
    void stop() __asm__("FUN_08665bec");
    void clearTransfer(unsigned id) __asm__("FUN_086629b0");
    void checkReconnected() __asm__("FUN_08668c14");
    CSwdlString nameAt(int i) const __asm__("FUN_0865cbd8");
    unsigned idOfHandle(int handle) const __asm__("FUN_0865f5a0");
    void setFileSize(unsigned id, int size) __asm__("FUN_08663f84");
    int blockSize(unsigned id) const __asm__("FUN_0865f5fc");
    int maxBlockSize() const __asm__("FUN_0865bc3c");
    CSwdlString filePath(unsigned id) const __asm__("FUN_0865fb78");
    void setHandle(int handle, unsigned id) __asm__("FUN_08663e78");
    CSwdlString name(unsigned id) const __asm__("FUN_086614e4");
    void removeAvailable(unsigned id) __asm__("FUN_08662a9c");
    void setFile(unsigned id, const CSwdlString &name, const CSwdlString &path) __asm__("FUN_086641ec");
    unsigned idAt(int i) const __asm__("FUN_0865ce18");
    CSwdlString variantOf(unsigned id) const __asm__("FUN_0865fc6c");
    CSwdlString versionOf(unsigned id) const __asm__("FUN_0865fbe4");

private:
    CSwdlCurrentDeviceMap m_devices;
    CSwdlCurrentDeviceMap m_previousDevices;
    CSwdlEventMap m_events;
    CSwdlStateMap m_userInfoStates;
    CSwdlStringMap m_userInfoTexts;
    CSwdlStringMap m_userInfos;
    CSwdlStringMap m_modules;
    CSwdlStringMap m_files;
    CSwdlCharMap m_hardware;
    CSwdlIntMap m_140;
    CSwdlIntMap m_15c;
    long long m_lastNotification;
    unsigned m_notificationInterval;
    CSwdlProgressMap m_184;
    CSwdlSpeedMap m_1a0;
    CSwdlIntMap m_1bc;
    CSwdlIntMap m_instances;
    CSwdlIntMap m_1f4;
    CSwdlIntMap m_current;
    CSwdlIntMap m_total;
    CSwdlIntMap m_248;
    CSwdlStringMap m_264;
    CSwdlStringMap m_fileNames;
    CSwdlStringMap m_filePaths;
    CSwdlIntMap m_fileTypes;
    CSwdlFlagMap m_2ec;
    CSwdlModeMap m_modes;
    int m_defaultMode;
    CSwdlFileMap m_328;
    CSwdlOpenRequestMap m_openRequests;
    CSwdlStringMap m_360;
    CSwdlBufferMap m_buffers;
    CSwdlBufferMap m_3a0;
    int m_3bc;
    CSwdlIntMap m_3c0;
    CSwdlTimerMap m_3dc;
    CSwdlTimerMap m_3f8;
    CSwdlTimerMap m_414;
    CSwdlIntMap m_430;
    CSwdlTransferMap m_transfers;
    CSwdlIntMap m_468;
    CSwdlIntMap m_openFlags;
    CSwdlTimerMap m_4a0;
    CSwdlStringMap m_4bc;
    CSwdlIntMap m_4e0;
    CSwdlRequestMap m_4fc;
    CSwdlIntMap m_518;
    CSwdlStringMap m_534;
    CSwdlFlagMap m_558;
    CSwdlInflateDataMap m_inflateData;
    CSwdlResultMap m_5c4;
    CSwdlFlagMap m_rebooting;
    CSwdlFlagMap m_criticalUnlocks;
    CSwdlFlagMap m_unexpectedUnlocks;
    CSwdlBufferMap m_uploadBuffers;
    CSwdlMutex *m_mutex;
};

#endif
