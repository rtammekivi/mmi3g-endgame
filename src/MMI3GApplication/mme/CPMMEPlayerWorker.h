#ifndef CPMMEPLAYERWORKER_H
#define CPMMEPLAYERWORKER_H

#include "CHBTrace.h"

#define DEVCTL_MMELAUNCHER_WAIT_FOR_STATE 0x40080503

enum EMmeLauncherState {
    MMELAUNCHER_STATE_IDLE,
    MMELAUNCHER_STATE_BUSY,
    MMELAUNCHER_STATE_DONE
};

struct SMmeLauncherStatus {
    unsigned state;
    int result;
};

class CIODevice {
public:
    CIODevice();
    ~CIODevice();
    int open(const char *path, int flags) __asm__("FUN_0807ff70");
    int close() __asm__("FUN_0808001c");
    int devctl(unsigned command, void *data, int size, int *info, int timeout) __asm__("FUN_0808028c");
    int lastResult() __asm__("FUN_08082e10");

private:
    int m_0[3];
};

class CHBWorkerThread {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();

private:
    int m_4[10];
};

struct SPlayerEvent {
    SPlayerEvent(int eventId, int eventValue) : id(eventId), value(eventValue) {}
    int id;
    int value;
};

class CPMMEPlayerEvent {
public:
    static CPMMEPlayerEvent *create(const SPlayerEvent &event) __asm__("FUN_087d632c");
    virtual ~CPMMEPlayerEvent();
    virtual void eventSlot2();
    virtual void post();
};

class CPMMEPlayerWorker : public CHBWorkerThread {
public:
    CPMMEPlayerWorker();
    virtual ~CPMMEPlayerWorker();
    int execute() __asm__("FUN_087d6364");

private:
    CIODevice m_mmeLauncher;
    int m_timeout;
};

#endif
