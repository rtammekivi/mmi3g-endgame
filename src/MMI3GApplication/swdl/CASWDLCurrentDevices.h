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

class CSwdlCurrentDeviceMap {
public:
    CSwdlCurrentDeviceMap();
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

class CSwdlIntMap {
public:
    CSwdlIntMap();
    int count() const { return m_count; }
    const CSwdlIntMapEntry &at(int i) const __asm__("FUN_0865c730");
    const int &valueAt(int i) const __asm__("FUN_0865c7c8");
    int find(const unsigned &id) const __asm__("FUN_0865f2b8");

private:
    int m_count;
    int m_data[6];
};

class CSwdlFlagMap {
public:
    CSwdlFlagMap();
    int count() const { return m_count; }
    const CSwdlFlagMapEntry &at(int i) const __asm__("FUN_08114250");
    const int &valueAt(int i) const __asm__("FUN_0865d038");
    int find(const unsigned &id) const __asm__("FUN_0865ff88");

private:
    int m_count;
    int m_data[6];
};

class CSwdlStateMap {
public:
    CSwdlStateMap();
    int count() const { return m_count; }
    const int &valueAt(int i) const __asm__("FUN_0865d70c");
    int find(const unsigned &id) const __asm__("FUN_08661ab8");

private:
    int m_count;
    int m_data[6];
};

class CSwdlStringMap {
public:
    CSwdlStringMap();
    int count() const { return m_count; }
    const CSwdlString &valueAt(int i) const __asm__("FUN_0865c818");
    int find(const unsigned &id) const __asm__("FUN_0865f88c");

private:
    int m_count;
    int m_data[8];
};

class CSwdlOpenRequestMap {
public:
    CSwdlOpenRequestMap();
    int count() const { return m_count; }
    CSwdlOpenRequest *const &valueAt(int i) const __asm__("FUN_0865cf10");
    int find(const unsigned &id) const __asm__("FUN_08660aa8");
    void remove(int i) __asm__("FUN_08662780");

private:
    int m_count;
    int m_data[6];
};

class CASWDLCurrentDevices {
public:
    virtual ~CASWDLCurrentDevices();
    unsigned idOfInstance(int instance) const __asm__("FUN_0865c744");
    CSwdlString dumpUniqueNames() const __asm__("FUN_0865c880");
    CSwdlString dumpHwInstances() const __asm__("FUN_0865c978");
    CSwdlString dumpNames() const __asm__("FUN_0865ca48");
    CSwdlString dumpIds() const __asm__("FUN_0865cd40");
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
    unsigned idAt(int i) const __asm__("FUN_0865ce18");
    CSwdlString variantOf(unsigned id) const __asm__("FUN_0865fc6c");
    CSwdlString versionOf(unsigned id) const __asm__("FUN_0865fbe4");

private:
    CSwdlCurrentDeviceMap m_devices;
    int m_30[18];
    CSwdlStateMap m_userInfoStates;
    CSwdlStringMap m_userInfoTexts;
    int m_b8[72];
    CSwdlIntMap m_instances;
    int m_1f4[7];
    CSwdlIntMap m_current;
    CSwdlIntMap m_total;
    int m_248[16];
    CSwdlStringMap m_fileNames;
    CSwdlStringMap m_filePaths;
    CSwdlIntMap m_fileTypes;
    int m_2ec[22];
    CSwdlOpenRequestMap m_openRequests;
    int m_360[73];
    CSwdlIntMap m_openFlags;
    int m_4a0[80];
    CSwdlFlagMap m_rebooting;
    CSwdlFlagMap m_criticalUnlocks;
    CSwdlFlagMap m_unexpectedUnlocks;
    int m_634[7];
    CSwdlMutex *m_mutex;
};

#endif
