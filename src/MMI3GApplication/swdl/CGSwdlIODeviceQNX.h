#ifndef CGSWDLIODEVICEQNX_H
#define CGSWDLIODEVICEQNX_H

#include "CHBString.h"

#pragma interface

class CHBIODevice {
public:
    int open(const char *path, int mode) __asm__("FUN_0807ff70");

private:
    int m_0[3];
};

class CGSwdlIODeviceQNX {
public:
    enum { NoAccess, Read, Write, ReadWrite };
    enum { ControlFinish, ControlStart, ControlVersions };

    CGSwdlIODeviceQNX(const CHBString &name);
    ~CGSwdlIODeviceQNX();
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    int open(int mode) __asm__("FUN_08fa0ff8");
    int close() __asm__("FUN_08fa126c");
    int read(void *buffer, int size, int timeout) __asm__("FUN_08fa1284");
    int write(const void *buffer, int size, int timeout) __asm__("FUN_08fa129c");
    int devctl(int command, void *buffer, int size, int *info, int timeout) __asm__("FUN_08fa12b4");
    int lastError() __asm__("FUN_08fa12cc");
    int isOpen() __asm__("FUN_08fa12e4");
    int controlCode(int control) __asm__("FUN_08fa12fc");

private:
    int m_0;
    CHBIODevice m_device;
    CHBString m_name;
};

#endif
