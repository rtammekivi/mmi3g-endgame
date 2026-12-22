#ifndef CGNAVDEVVALUESPELLGET_H
#define CGNAVDEVVALUESPELLGET_H

#pragma interface

#include "CGNavDevCommand.h"

struct CGNavDevSpellerData {
    CHBString m_uniqueCharacters;
    CHBString m_validCharacters;
    int m_isFullMatch;
};

class CGNavDevValueSpellGet;

class CGNavDevValueSpellListener {
public:
    virtual void onValueSpell(CGNavDevValueSpellGet *command) = 0;
    virtual void onValueSpellError(CGNavDevValueSpellGet *command) = 0;
    virtual void onValueSpellRelease() = 0;
};

class CGNavDevValueSpellGet : public CGNavDevCommand {
public:
    CGNavDevValueSpellGet();
    explicit CGNavDevValueSpellGet(CGNavDevValueSpellListener *listener);
    CGNavDevValueSpellGet &operator=(const CGNavDevValueSpellGet &other) __asm__("FUN_08d98234");
    virtual void execute(CGNavDevMachine *machine);
    virtual int processMessage(const CGNavDevMessage &message);
    virtual int processError(const CGNavDevMessage &message);
    virtual int requestHandle() const;
    virtual void setRequestHandle(int requestHandle) __asm__("FUN_08da3824");
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08da3b4c");
    virtual ~CGNavDevValueSpellGet();
    virtual void setLocation(const CNavLocation &location) __asm__("FUN_08da37f0");
    virtual CGNavDevSpellerData *result();

private:
    CGNavDevMachine *m_machine;
    CGNavDevValueSpellListener *m_listener;
    CNavLocation m_location;
    int m_44;
    CGNavDevSpellerData m_result;
    int m_requestHandle;

public:
    int m_isActive;
};

#endif
