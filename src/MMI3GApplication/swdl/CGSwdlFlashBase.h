#ifndef CGSWDLFLASHBASE_H
#define CGSWDLFLASHBASE_H

#pragma interface

#include "CHBString.h"

class CGSwdlFlashBase {
public:
    enum { Read = 10, Write = 12 };

    CGSwdlFlashBase();
    ~CGSwdlFlashBase();
    unsigned flashSize() __asm__("FUN_086de1a4");
    unsigned sectorSize() __asm__("FUN_086de1e4");
    int rawIo(int operation, unsigned address, int size, void *buffer) __asm__("FUN_086ded08");

private:
    CHBString m_device;
    CHBString m_blockFile;
};

#endif
