#ifndef CMOSTSUBSYSTEM_H
#define CMOSTSUBSYSTEM_H

#pragma interface

#include "CMostProperty.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

class CMostControlObserver {
public:
    virtual ~CMostControlObserver();

private:
    char m_4[12];
};

class CMostThreadClient {
public:
    virtual ~CMostThreadClient();
    virtual void onDisconnected();

private:
    char m_4[12];
};

class CMostSubSystem : public CMostControlObserver, public CMostThreadClient {
public:
    CMostSubSystem(const char *name);
    virtual ~CMostSubSystem();
    virtual void o2();
    virtual int onCommand(void *api, const CMostMessage &msg);
    virtual void o4();
    virtual int onActivate();
    virtual void o6();
    virtual void o7();
};

void *subSystemApi(CMostSubSystem *subSystem) __asm__("FUN_089ed8d0");

#endif
