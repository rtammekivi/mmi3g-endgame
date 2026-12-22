#ifndef CSWDLFLASHINFO_H
#define CSWDLFLASHINFO_H

#include "CSwdlTypes.h"

class CSwdlFpgaInfo;

class CSwdlFlashInfo {
public:
    CSwdlFlashInfo();
    ~CSwdlFlashInfo();
    int verify(const CSwdlStringList &files) __asm__("FUN_086ac61c");
    CSwdlFpgaInfo *fpga() __asm__("FUN_086ac094");

private:
    int m_0[24];
};

#endif
