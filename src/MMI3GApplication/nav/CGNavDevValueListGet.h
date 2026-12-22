#ifndef CGNAVDEVVALUELISTGET_H
#define CGNAVDEVVALUELISTGET_H

#pragma interface

#include "CGNavDevCommand.h"

struct CGNavDevValueList {
    unsigned char m_flags;
    int m_4;
    CGNavDevTextList m_texts;
    CGNavDevByteList m_attributes;
};

class CGNavDevValueListGet;

class CGNavDevValueListListener {
public:
    virtual void onValueList(CGNavDevValueListGet *command) = 0;
    virtual void onValueListEnd(CGNavDevValueListGet *command) = 0;
    virtual void onValueListError(CGNavDevValueListGet *command) = 0;
    virtual void onValueListRelease() = 0;
};

class CGNavDevValueListGet : public CGNavDevCommand {
public:
    explicit CGNavDevValueListGet(CGNavDevValueListListener *listener);
    virtual void execute(CGNavDevMachine *machine);
    virtual int processMessage(const CGNavDevMessage &message);
    virtual int processError(const CGNavDevMessage &message);
    virtual int requestHandle() const;
    virtual void setRequestHandle(int requestHandle);
    virtual void abort();
    virtual CHBString toString() const;
    virtual ~CGNavDevValueListGet();
    virtual void set(const CNavLocation &location, unsigned char options, int sortOrder, int maximum) __asm__("FUN_08da3d3c");
    virtual CGNavDevValueList *result();

private:
    CGNavDevMachine *m_machine;
    CGNavDevValueListListener *m_listener;
    CNavLocation m_location;
    unsigned char m_options;
    int m_sortOrder;
    int m_maximum;
    int m_56;
    int m_60[12];
};

#endif
