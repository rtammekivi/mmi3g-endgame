#ifndef CGNAVDEVSELECTIONCRITERIAGET_H
#define CGNAVDEVSELECTIONCRITERIAGET_H

#pragma interface

#include "CGNavDevCommand.h"

class CGNavDevSelectionCriteriaGet;

class CGNavDevSelectionCriteriaListener {
public:
    virtual void onSelectionCriteria(CGNavDevSelectionCriteriaGet *command) = 0;
    virtual void onSelectionCriteriaError(CGNavDevSelectionCriteriaGet *command) = 0;
    virtual void onSelectionCriteriaRelease() = 0;
};

class CGNavDevSelectionCriteriaGet : public CGNavDevCommand {
public:
    CGNavDevSelectionCriteriaGet();
    explicit CGNavDevSelectionCriteriaGet(CGNavDevSelectionCriteriaListener *listener);
    CGNavDevSelectionCriteriaGet &operator=(const CGNavDevSelectionCriteriaGet &other) __asm__("FUN_08d9a454");
    virtual void execute(CGNavDevMachine *machine);
    virtual int processMessage(const CGNavDevMessage &message);
    virtual int processError(const CGNavDevMessage &message);
    virtual int requestHandle() const;
    virtual void setRequestHandle(int requestHandle) __asm__("FUN_08da2c66");
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08da2e3c");
    virtual ~CGNavDevSelectionCriteriaGet();
    virtual void setLocation(const CNavLocation &location) __asm__("FUN_08da2c30");
    virtual CGNavDevIntList *result();

private:
    CGNavDevMachine *m_machine;
    CGNavDevSelectionCriteriaListener *m_listener;
    CNavLocation m_location;
    int m_44;
    CGNavDevIntList m_result;
    int m_requestHandle;

public:
    int m_isActive;
};

#endif
