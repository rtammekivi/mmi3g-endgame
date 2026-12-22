#ifndef CGHYDRASERVER_H
#define CGHYDRASERVER_H

#pragma interface

#include "CHBString.h"

class CGFileResource;

class CGJobAdministrator {
public:
    void complete(int jobIdentifier, int error) __asm__("FUN_080b8454");
};

class CGResourceNamePatterns {
public:
    const CHBString &operator[](int index) const __asm__("FUN_0806c590");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CGHydraServer {
public:
    bool open(CGFileResource *resource) __asm__("FUN_080b10a4");
    void close(CGFileResource *resource) __asm__("FUN_080b1018");
    void updateResources() __asm__("FUN_080af90c");
    void updateLayers() __asm__("FUN_080b16d0");

    char m_pad0[660];
    CGJobAdministrator *m_jobAdministrator;
    char m_pad664[188];
    CGResourceNamePatterns m_resourceNamePatterns;
};

#endif
