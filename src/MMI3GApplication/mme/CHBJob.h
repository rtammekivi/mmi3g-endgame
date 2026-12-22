#ifndef CHBJOB_H
#define CHBJOB_H

#pragma interface

#include "CHBString.h"

class CMmeConfig {
public:
    const CHBString &qdbSection(int index) __asm__("FUN_083e7648");

    int mmePriority() const { return m_mmePriority; }

    char m_0[28];
    CHBString m_mmeDevice;
    CHBString m_deviceName;
    char m_36[8];
    CHBString m_qdbConfigFile;
    char m_48[16];
    CHBString m_icuDataFile;
    char m_68[20];
    int m_mmePriority;
    int m_reportDeletedFiles;
};

struct CHBJobId {
    CHBJobId() {}
    CHBJobId(const CHBJobId &id) : m_queue(id.m_queue), m_job(id.m_job) {}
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
    char m_12[8];
    volatile int m_cancelled;
    char m_24[12];
};

#endif
