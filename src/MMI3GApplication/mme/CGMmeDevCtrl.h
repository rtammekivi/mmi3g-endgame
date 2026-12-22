#ifndef CGMMEDEVCTRL_H
#define CGMMEDEVCTRL_H

#pragma interface

#include "CHBJob.h"

struct CJobId {
    CJobId() {}
    CJobId(const CJobId &other) : m_index(other.m_index), m_serial(other.m_serial) {}
    ~CJobId() {}
    CJobId &operator=(const CJobId &other)
    {
        m_index = other.m_index;
        m_serial = other.m_serial;
        return *this;
    }
    int operator==(const CJobId &other) const { return m_index == other.m_index && m_serial == other.m_serial; }
    bool isSame(const CJobId &other) const { return m_index == other.m_index && m_serial == other.m_serial; }

    int m_index;
    int m_serial;
};

extern const CJobId invalidJobId __asm__("d_09d0ad54");

class CHBJobQueue {
public:
    CJobId add(CHBJob *job) __asm__("FUN_08305dac");
    int isFinished(const CJobId &id) __asm__("FUN_08c77a40");
    int cancel(const CJobId &id) __asm__("FUN_08c77aac");

private:
    char m_0[40];
};

class CGMmeDmsNotifier {
public:
    void tableChanged(const CHBString &table) __asm__("FUN_08f95918");

private:
    char m_0[88];
};

struct CHBEventReceiver {
    char m_0[16];
};

class CGMmeDevCtrl {
public:
    CMmeConfig *config() const { return m_config; }
    int state() const { return m_state; }
    CGMmeDmsNotifier &notifier() { return m_notifier; }
    CHBEventReceiver &receiver() { return m_receiver; }
    void onDatabaseState(int isConnected, int isRestart) __asm__("FUN_083d2f10");
    void onHddState() __asm__("FUN_083d2f4c");
    void setAudioState(int state) __asm__("FUN_083d2fcc");
    void restartDeviceDetection() __asm__("FUN_083d310c");
    CHBJobQueue &jobs() { return m_jobs; }
    CHBJobQueue &abortJobs() { return m_abortJobs; }

private:
    char m_0[28];
    CHBEventReceiver m_receiver;
    char m_44[32];
    CMmeConfig *m_config;
    char m_80[0x508 - 80];
    CGMmeDmsNotifier m_notifier;
    char m_560[0x584 - 0x560];
    CHBJobQueue m_jobs;
    CHBJobQueue m_abortJobs;
    int m_state;
};

#endif
