#ifndef CASWDLSVMDTCINFO_H
#define CASWDLSVMDTCINFO_H

#pragma interface

#include "CSWString.h"

class CASWDLSvmDtcInfo {
public:
    CASWDLSvmDtcInfo();
    virtual ~CASWDLSvmDtcInfo();
    bool isValid() const __asm__("FUN_086c73a0");
    unsigned char kind() const __asm__("FUN_086c73b0");
    CSWString separator() const __asm__("FUN_086c73e0");
    CSWString text() const __asm__("FUN_086c7408");

private:
    CSWString m_name;
    CSWString m_version;
    int m_isFirst;
    unsigned m_expected;
    unsigned m_found;
    int m_isHardware;
    int m_isSoftware;
    int m_48;
    int m_isVersion;
};

#endif
