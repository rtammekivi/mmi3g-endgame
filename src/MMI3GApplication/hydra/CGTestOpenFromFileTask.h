#ifndef CGTESTOPENFROMFILETASK_H
#define CGTESTOPENFROMFILETASK_H

#pragma interface

#include "CGTask.h"
#include "CHBString.h"

class CGHydraServer;

class CGTestOpenFromFileTask : public CGTask {
public:
    CGTestOpenFromFileTask(CGHydraServer *server);
    virtual ~CGTestOpenFromFileTask();
    virtual bool execute() __asm__("FUN_080b34ac");
    virtual void complete() __asm__("FUN_080b34c4");

    static bool create(CGHydraServer *server, int context, const CHBString &fileName, CGTestOpenFromFileTask *&task)
        __asm__("FUN_080b33d4");

    CGHydraServer *m_server;
    int m_context;
    CHBString m_fileName;
    int m_result;
};

#endif
