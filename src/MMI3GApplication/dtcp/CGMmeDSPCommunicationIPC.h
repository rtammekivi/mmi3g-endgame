#ifndef CGMMEDSPCOMMUNICATIONIPC_H
#define CGMMEDSPCOMMUNICATIONIPC_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

class CHBIpc {
public:
    CHBIpc();
    ~CHBIpc();
    int isOpen() __asm__("FUN_08082e38");
    int open(const char *name, int flags) __asm__("FUN_0807ff70");
    int control(unsigned command, void *data, int size, int a, int timeout) __asm__("FUN_0808028c");
    int close() __asm__("FUN_0808001c");
    int error() __asm__("FUN_08082e10");

private:
    int m_0[3];
};

class CGMmeDSPCommunicationIPC : public CHBIpc {
public:
    CGMmeDSPCommunicationIPC(const char *name, int flags);
    ~CGMmeDSPCommunicationIPC();
    int isOpen() __asm__("FUN_08fe90c8");
    int open() __asm__("FUN_08fe90dc");
    int close() __asm__("FUN_08fe9228");
    int read(void *data, unsigned maxSize, int timeout) __asm__("FUN_08fe930c");
    int write(const void *data, unsigned size) __asm__("FUN_08fe9444");
    int lastError() const { return m_error; }

private:
    CHBString m_name;
    int m_flags;
    int m_error;
};

#endif
