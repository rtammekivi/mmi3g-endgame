#ifndef CGHYDRASERVER_H
#define CGHYDRASERVER_H

#pragma interface

class CGFileResource;

class CGJobAdministrator {
public:
    void complete(int jobIdentifier, int error) __asm__("FUN_080b8454");
};

class CGHydraServer {
public:
    bool open(CGFileResource *resource) __asm__("FUN_080b10a4");
    void close(CGFileResource *resource) __asm__("FUN_080b1018");

    char m_pad0[660];
    CGJobAdministrator *m_jobAdministrator;
};

#endif
