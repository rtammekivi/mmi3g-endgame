#ifndef CHBJOB_H
#define CHBJOB_H

#pragma interface

#include "CHBString.h"

struct CMmeDevice {
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    int m_source;
    unsigned char m_sourceId;
};

class CMmeDeviceList {
public:
    CMmeDeviceList();
    int count() const { return m_count; }
    const CMmeDevice &operator[](int index) const __asm__("FUN_083e78e4");

private:
    int m_count;
    int m_capacity;
    CMmeDevice *m_data;
    CMmeDevice m_default;
};

class CMmeConfig {
public:
    CMmeConfig();
    virtual ~CMmeConfig();

    void setQdbSection(int index, const char *name) __asm__("FUN_083e7530");
    const CHBString &qdbSection(int index) __asm__("FUN_083e7648");
    const CMmeDevice &device(int index) const __asm__("FUN_083e791c");

    int alwaysUseIcu() const
    {
        if (m_alwaysUseIcu)
            return 1;
        return 0;
    }
    int mmePriority() const { return m_mmePriority; }

    CMmeDeviceList m_devices;
    CHBString m_mmeDevice;
    CHBString m_deviceName;
    CHBString m_36;
    CHBString m_40;
    CHBString m_qdbConfigFile;
    CHBString m_librarySection;
    CHBString m_mmeSection;
    CHBString m_temporarySection;
    CHBString m_customSection;
    CHBString m_icuDataFile;
    int m_alwaysUseIcu;
    int m_ripQueueSize;
    int m_useAudioManagement;
    CHBString m_implementationName;
    unsigned char m_logDevType;
    unsigned char m_logDevInstance;
    int m_mmePriority;
    int m_reportDeletedFiles;
    int m_cleanupCopyQueue;
};

struct CHBJobId {
    CHBJobId() {}
    CHBJobId(const CHBJobId &id) : m_queue(id.m_queue), m_job(id.m_job) {}
    ~CHBJobId() {}
    CHBJobId &operator=(const CHBJobId &id)
    {
        m_queue = id.m_queue;
        m_job = id.m_job;
        return *this;
    }
    int operator==(const CHBJobId &id) const { return m_queue == id.m_queue && m_job == id.m_job; }
    bool isSame(const CHBJobId &id) const { return m_queue == id.m_queue && m_job == id.m_job; }

    int m_queue;
    int m_job;
};

class CHBJob {
public:
    CHBJob();
    virtual ~CHBJob();
    virtual void onCancel() __asm__("FUN_08c780e2");
    virtual int execute() = 0;
    virtual void vf4();
    int isCancelled() const { return m_cancelled != 0; }
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

protected:
    CHBJobId m_id;
    int m_12;
    int m_16;
    volatile int m_cancelled;
    volatile int m_stoppable;
    int m_28;
    int m_32;
};

#endif
