#ifndef CGTASK_H
#define CGTASK_H

#pragma interface

class CGTask {
public:
    CGTask();
    virtual ~CGTask();
    virtual void destroy() __asm__("FUN_080b3c9c");
    virtual bool execute() = 0;
    virtual void complete() = 0;
};

#endif
