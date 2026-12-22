#ifndef CDSISTREAMQUEUE_H
#define CDSISTREAMQUEUE_H

#include "CDSIStream.h"

#pragma interface

class CDSIStreamQueue {
public:
    CDSIStream *get() __asm__("FUN_086fcba8");
    int put(CDSIStream *stream) __asm__("FUN_086ff2f4");
    void clear() __asm__("FUN_086fcb14");
    int connections() const __asm__("FUN_086fbec8");
    class CDSISocketChannelConnection *connection(int index) const __asm__("FUN_086fbf54");
    void addConnection(CDSISocketChannelConnection *connection) __asm__("FUN_086fbd40");
    void closeConnection(CDSISocketChannelConnection *connection) __asm__("FUN_086fc1d0");
    void removeConnection(int handle) __asm__("FUN_086fbf70");
    int size() const __asm__("FUN_086fc4fc");
    const char *deviceName() const __asm__("FUN_086fc530");
    void setPulseCode(int code) __asm__("FUN_08701e20");
    void setConnection(int coid) __asm__("FUN_08701e30");
};

class CDSIThread {
public:
    CDSIThread();
    virtual ~CDSIThread();

private:
    char m_4[40];
};

#endif
