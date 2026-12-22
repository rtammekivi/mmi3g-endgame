#ifndef CGNAVDEVCOMMAND_H
#define CGNAVDEVCOMMAND_H

#pragma interface

#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"

class CGNavDevCommand {
public:
    virtual void execute(CGNavDevMachine *machine) = 0;
    virtual int processMessage(const CGNavDevMessage &message) = 0;
    virtual int processError(const CGNavDevMessage &message) = 0;
    virtual int requestHandle() const = 0;
    virtual void setRequestHandle(int requestHandle) = 0;
    virtual void abort() = 0;
    virtual CHBString toString() const = 0;
    virtual ~CGNavDevCommand();
};

#endif
