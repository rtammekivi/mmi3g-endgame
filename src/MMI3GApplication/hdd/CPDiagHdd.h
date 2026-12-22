#ifndef CPDIAGHDD_H
#define CPDIAGHDD_H

#pragma interface
#include "CHBTrace.h"

class CErrorEnvironment {
public:
    CErrorEnvironment();
    ~CErrorEnvironment();

private:
    void *m_data;
};

class CErrorCodeList {
public:
    int count() const { return m_count; }
    const int &operator[](int index) const __asm__("FUN_080d3950");

private:
    int m_count;
    int m_data[2];
};

class CDiagHddTimer {
public:
    void stop() __asm__("FUN_08094a38");
};

class CDiagHddErrorMemory {
public:
    void setStatus(int code, const int &status, const CErrorEnvironment &environment) __asm__("FUN_08589080");

private:
    int m_data[7];
};

class CDiagHddConsumer {
private:
    int m_data[4];
};

class CSmartTest {
public:
    int getStatus() const __asm__("FUN_085e4b14");
    void readDrive() __asm__("FUN_085e4b24");
    void checkDrive() __asm__("FUN_085e4c68");

private:
    int m_data[5];
};

class CHddManagerProxy {
public:
    void subscribe(unsigned event, CDiagHddConsumer *consumer) __asm__("FUN_0852bd30");
    int requestDriveState(CDiagHddConsumer *consumer, const int &drive) __asm__("FUN_0852be6c");
};

class CDiagPersistenceProxy {
public:
    int getState() const { return m_state; }
    const int &getError() const { return m_error; }
    const int &getKey() const { return m_key; }
    const int &getWriteError() const { return m_writeError; }

private:
    int m_data[32];
    int m_state;
    int m_132[4];
    int m_error;
    int m_key;
    int m_156;
    int m_writeError;
};

struct CPersistenceEvent {
    int m_data[6];
    int m_result;
    unsigned m_updateID;
};

class CPDiagHdd {
public:
    void reportStatus() __asm__("FUN_085e3698");
    void processTimerEvent() __asm__("FUN_085e3790");
    void handlePersistenceDone(int count) __asm__("FUN_085e38b4");
    void handlePersistenceWritten(unsigned updateID, int key) __asm__("FUN_085e3968");
    void processPersistenceEvent(const CPersistenceEvent &event) __asm__("FUN_085e3a74");
    void onErrorMemoryStatus(const CErrorCodeList &codes, const int &status) __asm__("FUN_085e41e4");

private:
    int m_data[36];
    CDiagHddErrorMemory m_errorMemory;
    int m_172[27];
    CDiagHddConsumer m_hddConsumer;
    int m_296[31];
    CDiagHddTimer *m_timer;
    CSmartTest m_smartTest;
    int m_444;
    unsigned short m_tick;
    unsigned short m_cycles;
    int m_lastStatus;
    int m_statusRequested;
    unsigned short m_driveStateRequested;
    CHddManagerProxy *m_hddManager;
    int m_468;
    CDiagPersistenceProxy *m_persistence;
};

#endif
