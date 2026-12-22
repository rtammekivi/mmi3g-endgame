#ifndef CSNCNAVSTATUSCONTROLDATA_H
#define CSNCNAVSTATUSCONTROLDATA_H

#include "CHBString.h"

#pragma interface

class CHBInputStream;
class CHBOutputStream;

class CNavValue81cbdac {
public:
    CNavValue81cbdac();
    CNavValue81cbdac &operator=(const CNavValue81cbdac &other) __asm__("FUN_081cbe30");

private:
    int m_0[7];
};

class CNavValue8e3b8ac {
public:
    CNavValue8e3b8ac(int size = 16);
    CNavValue8e3b8ac &operator=(const CNavValue8e3b8ac &other) __asm__("FUN_081ccc2c");

private:
    int m_0[12];
};

class CNavValue8e3f498 {
public:
    CNavValue8e3f498();
    CNavValue8e3f498 &operator=(const CNavValue8e3f498 &other) __asm__("FUN_081ccc64");

private:
    int m_0[6];
};

class CNavValue8e38b28 {
public:
    CNavValue8e38b28();
    CNavValue8e38b28 &operator=(const CNavValue8e38b28 &other) __asm__("FUN_081ccc8c");

private:
    int m_0[6];
};

class CNavValue81cbe84 {
public:
    CNavValue81cbe84();
    CNavValue81cbe84 &operator=(const CNavValue81cbe84 &other) __asm__("FUN_081cbea4");

private:
    int m_0;
};

class CNavValue8e3e8a4 {
public:
    CNavValue8e3e8a4();
    CNavValue8e3e8a4 &operator=(const CNavValue8e3e8a4 &other) __asm__("FUN_081cc100");

private:
    int m_0[5];
};

class CNavValue81cbefe {
public:
    CNavValue81cbefe();
    CNavValue81cbefe &operator=(const CNavValue81cbefe &other) __asm__("FUN_081cbf18");

private:
    int m_0[3];
};

struct CProxyHandle {
    CProxyHandle();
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

class CNavValue8defe44 {
public:
    CNavValue8defe44(int size = 256);
    CNavValue8defe44 &operator=(const CNavValue8defe44 &other) __asm__("FUN_08df096c");

private:
    int m_0[9];
};

class CSNCNavStatusControlData {
public:
    CSNCNavStatusControlData(const CSNCNavStatusControlData &other);

    unsigned char m_0;
    char m_pad1[3];
    CNavValue81cbdac m_4;
    CNavValue8e3b8ac m_32;
    CNavValue8e3b8ac m_80;
    CNavValue8e3f498 m_128;
    CNavValue8e38b28 m_152;
    CNavValue81cbe84 m_176;
    unsigned char m_180;
    unsigned char m_181;
    char m_pad182[2];
    CNavValue8e3e8a4 m_184;
    CNavValue81cbefe m_204;
    CProxyHandle m_216;
    unsigned char m_228;
    CNavFunctionState m_232;
    unsigned char m_240;
    unsigned char m_241;
    unsigned char m_242;
    unsigned char m_243;
    CNavValue8defe44 m_244;
    CHBString m_280;
    int m_284;
    int m_288;
    int m_292;
    CNavValue8defe44 m_296;
    unsigned short m_332;
};

#endif
