#ifndef CHBISTREAMMOSTREAD_H
#define CHBISTREAMMOSTREAD_H

#pragma interface

#include "CHBLogdevStream.h"

class CHBIStreamMOSTRead {
public:
    void readVal(unsigned char &val) __asm__("FUN_08df0d28");
    void readVal(signed char &val) __asm__("FUN_08df0da4");
    void readVal(unsigned short &val) __asm__("FUN_08df0dec");
    void readVal(short &val) __asm__("FUN_08df0e78");
    void readVal(int &val) __asm__("FUN_08df0f34");
    int atEnd() const __asm__("FUN_08df0f48");
    void readStream(CHBLogdevStream &val, int toEnd) __asm__("FUN_08df0f64");
    void readBytes(int size, CHBLogdevStream &val) __asm__("FUN_08df1094");
    void readUnicode(int maxLength, CHBString &val, int options) __asm__("FUN_08df112c");
    void readText(int encoding, int maxLength, CHBString &val, int options) __asm__("FUN_08df127c");
    void readVal(int maxLength, CHBString &val, int options) __asm__("FUN_08df1404");

private:
    int m_0;
    CHBStream *m_stream;
    int m_failed;
};

#endif
