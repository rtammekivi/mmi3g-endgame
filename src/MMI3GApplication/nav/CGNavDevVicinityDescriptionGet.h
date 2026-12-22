#ifndef CGNAVDEVVICINITYDESCRIPTIONGET_H
#define CGNAVDEVVICINITYDESCRIPTIONGET_H

#pragma interface

#include "CGNavDevCommand.h"

struct CGNavDevVicinityDescription {
    CNavLocation m_current;
    CNavLocation m_previous;
    CNavLocation m_next;
    CGNavDevSignpost m_currentSignpost;
    CGNavDevSignpost m_previousSignpost;
    CGNavDevSignpost m_nextSignpost;
};

class CGNavDevVicinityDescriptionGet;

class CGNavDevVicinityListener {
public:
    virtual void onVicinityDescription(CGNavDevVicinityDescriptionGet *command) = 0;
    virtual void onVicinityDescriptionError(CGNavDevVicinityDescriptionGet *command) = 0;
    virtual void onVicinityDescriptionRelease() = 0;
};

class CGNavDevVicinityDescriptionGet : public CGNavDevCommand {
public:
    CGNavDevVicinityDescriptionGet();
    explicit CGNavDevVicinityDescriptionGet(CGNavDevVicinityListener *listener);
    CGNavDevVicinityDescriptionGet &operator=(const CGNavDevVicinityDescriptionGet &other) __asm__("FUN_08d91ba4");
    virtual void execute(CGNavDevMachine *machine);
    virtual int processMessage(const CGNavDevMessage &message);
    virtual int processError(const CGNavDevMessage &message);
    virtual int requestHandle() const;
    virtual void setRequestHandle(int requestHandle) __asm__("FUN_08da250c");
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08d91b08");
    virtual ~CGNavDevVicinityDescriptionGet();
    virtual void setLocation(const CNavLocation &location) __asm__("FUN_08da24a0");
    virtual void setOptions(const unsigned short &options) __asm__("FUN_08da24c8");
    virtual CGNavDevVicinityDescription *result();

private:
    CGNavDevMachine *m_machine;
    CGNavDevVicinityListener *m_listener;
    CNavLocation m_location;
    unsigned short m_options;
    CGNavDevVicinityDescription m_result;
    int m_requestHandle;

public:
    int m_isActive;
};

#endif
