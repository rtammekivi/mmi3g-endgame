#ifndef CGFILERESOURCETASK_H
#define CGFILERESOURCETASK_H

#pragma interface

#include "CGTask.h"

class CGFileResource;

struct CGFileResourceAction {
    enum { Open = 1, Check = 2, Close = 3 };
};

class CGFileResourceTask : public CGTask {
public:
    CGFileResourceTask(CGFileResource *resource, int action);
    virtual ~CGFileResourceTask();
    virtual bool execute() __asm__("FUN_080b529c");
    virtual void complete() __asm__("FUN_080b5358");

    static bool create(CGFileResource *resource, int action, CGFileResourceTask *&task) __asm__("FUN_080b51f8");

    CGFileResource *m_resource;
    int m_action;
};

#endif
