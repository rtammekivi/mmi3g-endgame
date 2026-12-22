#ifndef CHBROOTSERVICESTUB_H
#define CHBROOTSERVICESTUB_H

#pragma interface

enum {
    THREAD_TERMINATED = 0,
    COMPONENT_LOADED = 1,
    WATCHDOG_WARNING = 2
};

struct CHBRootServiceEvent {
    unsigned short component() const { return id; }

    int m_0[6];
    int type;
    union {
        int thread;
        unsigned short id;
    };
};

class CHBRootService {
public:
    virtual ~CHBRootService();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void handleThread(int thread);
    virtual void handleComponent(unsigned short id);
    virtual void handleWatchdog(unsigned short id);
    void dispatch(const CHBRootServiceEvent &event) __asm__("FUN_08c73f96");
};

#endif
