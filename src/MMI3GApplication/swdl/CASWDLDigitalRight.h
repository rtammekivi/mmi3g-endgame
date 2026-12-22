#ifndef CASWDLDIGITALRIGHT_H
#define CASWDLDIGITALRIGHT_H

#pragma interface

#include "CHBString.h"

class CASWDLDigitalRight {
public:
    CASWDLDigitalRight(const CHBString &path);
    virtual ~CASWDLDigitalRight();
    unsigned id() const __asm__("FUN_0869ef20");
    bool checkContent() __asm__("FUN_0869f3a4");
    bool checkSignature(int &keyMissing) __asm__("FUN_086a0288");
    void setError(const CHBString &text) __asm__("FUN_0869f0e0");
    void log(const CHBString &name, const CHBString &reason) __asm__("FUN_0869fd2c");

private:
    unsigned nameId() const __asm__("FUN_0869f2f8");
    void read() __asm__("FUN_0869f13c");

    unsigned char m_content[202];
    CHBString m_path;
    int m_valid;
};

#endif
