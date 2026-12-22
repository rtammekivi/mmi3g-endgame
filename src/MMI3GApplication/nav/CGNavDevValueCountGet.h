#ifndef CGNAVDEVVALUECOUNTGET_H
#define CGNAVDEVVALUECOUNTGET_H

#pragma interface

#include "CGNavDevCommand.h"

struct CGNavDevValueCount {
    int m_count;
    int m_hasMoreValues;
};

class CGNavDevValueCountGet;

class CGNavDevValueCountListener {
public:
    virtual void onValueCount(CGNavDevValueCountGet *command) = 0;
    virtual void onValueCountError(CGNavDevValueCountGet *command) = 0;
    virtual void onValueCountRelease() = 0;
};

class CGNavDevValueCountGet : public CGNavDevCommand {
public:
    CGNavDevValueCountGet();
    explicit CGNavDevValueCountGet(CGNavDevValueCountListener *listener);
    CGNavDevValueCountGet &operator=(const CGNavDevValueCountGet &other) __asm__("FUN_08d98320");
    virtual void execute(CGNavDevMachine *machine);
    virtual int processMessage(const CGNavDevMessage &message);
    virtual int processError(const CGNavDevMessage &message);
    virtual int requestHandle() const;
    virtual void setRequestHandle(int requestHandle) __asm__("FUN_08da32b8");
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08da35e4");
    virtual ~CGNavDevValueCountGet();
    virtual void setLocation(const CNavLocation &location) __asm__("FUN_08da3284");
    virtual CGNavDevValueCount *result();

private:
    CGNavDevMachine *m_machine;
    CGNavDevValueCountListener *m_listener;
    CNavLocation m_location;
    int m_44;
    CGNavDevValueCount m_result;
    int m_requestHandle;

public:
    int m_isActive;
};

#endif
