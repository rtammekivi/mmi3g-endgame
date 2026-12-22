#ifndef CGNAVDEVTRANSFORMGET_H
#define CGNAVDEVTRANSFORMGET_H

#pragma interface

#include "CGNavDevCommand.h"

class CGNavDevTransformGet;

class CGNavDevTransformListener {
public:
    virtual void onTransform(CGNavDevTransformGet *command) = 0;
    virtual void onTransformError(CGNavDevTransformGet *command) = 0;
    virtual void onTransformRelease() = 0;
};

class CGNavDevTransformGet : public CGNavDevCommand {
public:
    CGNavDevTransformGet();
    explicit CGNavDevTransformGet(CGNavDevTransformListener *listener);
    CGNavDevTransformGet &operator=(const CGNavDevTransformGet &other) __asm__("FUN_08d982d4");
    virtual void execute(CGNavDevMachine *machine);
    virtual int processMessage(const CGNavDevMessage &message);
    virtual int processError(const CGNavDevMessage &message);
    virtual int requestHandle() const;
    virtual void setRequestHandle(int requestHandle) __asm__("FUN_08da4392");
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08da46d8");
    virtual ~CGNavDevTransformGet();
    virtual void setLocation(const CNavLocation &location) __asm__("FUN_08da435c");
    virtual CNavLocation result() const;

private:
    CGNavDevMachine *m_machine;
    CGNavDevTransformListener *m_listener;
    CNavLocation m_location;
    CNavLocation m_result;
    int m_requestHandle;

public:
    int m_isActive;
};

#endif
