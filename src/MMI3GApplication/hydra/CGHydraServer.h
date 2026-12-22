#ifndef CGHYDRASERVER_H
#define CGHYDRASERVER_H

#pragma interface

class CGFileResource;

class CGHydraServer {
public:
    bool open(CGFileResource *resource) __asm__("FUN_080b10a4");
    void close(CGFileResource *resource) __asm__("FUN_080b1018");
};

#endif
