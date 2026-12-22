#ifndef CSNCNAVROUTEGUIDANCEDATA_H
#define CSNCNAVROUTEGUIDANCEDATA_H

#include "CHBString.h"

#pragma interface

class CHBInputStream;
class CHBOutputStream;

class CNavValue81cfb9c {
public:
    CNavValue81cfb9c();
    CNavValue81cfb9c &operator=(const CNavValue81cfb9c &other) __asm__("FUN_081cfbb4");

private:
    int m_0[3];
};

class CHBByteBuffer {
public:
    CHBByteBuffer();
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CNavValue81cfeb8 {
public:
    CNavValue81cfeb8();
    CNavValue81cfeb8 &operator=(const CNavValue81cfeb8 &other) __asm__("FUN_081cfed4");

private:
    int m_0[7];
};

class CNavValue81cfbfe {
public:
    CNavValue81cfbfe();
    CNavValue81cfbfe &operator=(const CNavValue81cfbfe &other) __asm__("FUN_081cfc14");

private:
    int m_0;
};

class CNavValue8e33658 {
public:
    CNavValue8e33658(int size = 8);
    CNavValue8e33658 &operator=(const CNavValue8e33658 &other) __asm__("FUN_081d115c");

private:
    int m_0[22];
};

class CNavValue81cfcbc {
public:
    CNavValue81cfcbc();
    CNavValue81cfcbc &operator=(const CNavValue81cfcbc &other) __asm__("FUN_081d0774");

private:
    int m_0[13];
};

class CNavValue81cfd48 {
public:
    CNavValue81cfd48();
    CNavValue81cfd48 &operator=(const CNavValue81cfd48 &other) __asm__("FUN_081cfd64");

private:
    char m_0[6];
};

class CNavValue81cfdb2 {
public:
    CNavValue81cfdb2();
    CNavValue81cfdb2 &operator=(const CNavValue81cfdb2 &other) __asm__("FUN_081cfdd0");

private:
    int m_0[3];
};

class CNavValue81cfe28 {
public:
    CNavValue81cfe28();
    CNavValue81cfe28 &operator=(const CNavValue81cfe28 &other) __asm__("FUN_081cfe5c");

private:
    int m_0[7];
};

class CNavValue81cff18 {
public:
    CNavValue81cff18();
    CNavValue81cff18 &operator=(const CNavValue81cff18 &other) __asm__("FUN_081cff30");

private:
    int m_0[4];
};

struct CProxyHandle {
    CProxyHandle();
    int m_0[3];
};

class CNavValue81cfc56 {
public:
    CNavValue81cfc56();
    CNavValue81cfc56 &operator=(const CNavValue81cfc56 &other) __asm__("FUN_081cfc76");

private:
    char m_0[8];
};

class CNavValue81cfcf4 {
public:
    CNavValue81cfcf4();
    CNavValue81cfcf4 &operator=(const CNavValue81cfcf4 &other) __asm__("FUN_081cfd0e");

private:
    int m_0[2];
};

class CSNCNavRouteGuidanceData {
public:
    CSNCNavRouteGuidanceData(const CSNCNavRouteGuidanceData &other);

    CNavValue81cfb9c m_0;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBByteBuffer m_28;
    CHBByteBuffer m_52;
    CNavValue81cfeb8 m_76;
    CNavValue81cfbfe m_104;
    CNavValue8e33658 m_108;
    CNavValue81cfcbc m_196;
    unsigned short m_248;
    unsigned char m_250;
    int m_252;
    unsigned char m_256;
    char m_pad257[1];
    CNavValue81cfd48 m_258;
    CNavValue81cfdb2 m_264;
    CNavValue81cfe28 m_276;
    CHBString m_304;
    CNavValue81cff18 m_308;
    CHBByteBuffer m_324;
    CProxyHandle m_348;
    unsigned short m_360;
    CNavValue81cfc56 m_362;
    unsigned char m_370;
    int m_372;
    int m_376;
    int m_380;
    CNavValue81cfcf4 m_384;
};

#endif
