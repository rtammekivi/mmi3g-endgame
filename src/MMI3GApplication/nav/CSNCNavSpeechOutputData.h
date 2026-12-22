#ifndef CSNCNAVSPEECHOUTPUTDATA_H
#define CSNCNAVSPEECHOUTPUTDATA_H

#include "CHBString.h"

#pragma interface

class CHBInputStream;
class CHBOutputStream;

class CNavValue8e3b8ac {
public:
    CNavValue8e3b8ac(int size = 16);
    CNavValue8e3b8ac &operator=(const CNavValue8e3b8ac &other) __asm__("FUN_081ccc2c");

private:
    int m_0[12];
};

class CNavValue81da55c {
public:
    CNavValue81da55c();
    CNavValue81da55c &operator=(const CNavValue81da55c &other) __asm__("FUN_081da580");

private:
    int m_0[3];
};

class CNavFunctionState {
public:
    CNavFunctionState();
    virtual void read();

private:
    unsigned char m_4;
    unsigned char m_5;
    unsigned short m_6;
};

struct CProxyHandle {
    CProxyHandle();
    int m_0[3];
};

class CNavValue8e3274c {
public:
    CNavValue8e3274c(int size = 16);
    CNavValue8e3274c &operator=(const CNavValue8e3274c &other) __asm__("FUN_08e32958");

private:
    int m_0[16];
};

class CSNCNavSpeechOutputData {
public:
    CSNCNavSpeechOutputData(const CSNCNavSpeechOutputData &other);

    CNavValue8e3b8ac m_0;
    unsigned char m_48;
    char m_pad49[3];
    CNavValue81da55c m_52;
    CNavFunctionState m_64;
    unsigned char m_72;
    CProxyHandle m_76;
    CNavValue8e3274c m_88;
    unsigned char m_152;
    unsigned short m_154;
    int m_156;
    int m_160;
    int m_164;
};

#endif
