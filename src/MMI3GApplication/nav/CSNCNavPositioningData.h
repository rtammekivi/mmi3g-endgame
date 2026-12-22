#ifndef CSNCNAVPOSITIONINGDATA_H
#define CSNCNAVPOSITIONINGDATA_H

#include "CHBString.h"

#pragma interface

class CHBInputStream;
class CHBOutputStream;

class CNavValue8e3ca5c {
public:
    CNavValue8e3ca5c();
    CNavValue8e3ca5c &operator=(const CNavValue8e3ca5c &other) __asm__("FUN_081d6264");

private:
    int m_0[12];
};

class CNavValue8defe44 {
public:
    CNavValue8defe44(int size = 256);
    CNavValue8defe44 &operator=(const CNavValue8defe44 &other) __asm__("FUN_08df096c");

private:
    int m_0[9];
};

class CNavValue81d59d4 {
public:
    CNavValue81d59d4();
    CNavValue81d59d4 &operator=(const CNavValue81d59d4 &other) __asm__("FUN_081d59f6");

private:
    char m_0[6];
};

class CNavValue81d5a9c {
public:
    CNavValue81d5a9c();
    CNavValue81d5a9c &operator=(const CNavValue81d5a9c &other) __asm__("FUN_081d5acc");

private:
    int m_0[10];
};

class CNavValue81d5c34 {
public:
    CNavValue81d5c34();
    CNavValue81d5c34 &operator=(const CNavValue81d5c34 &other) __asm__("FUN_081d5c80");

private:
    int m_0[11];
};

class CNavValue81d5cdc {
public:
    CNavValue81d5cdc();
    CNavValue81d5cdc &operator=(const CNavValue81d5cdc &other) __asm__("FUN_081d5d24");

private:
    int m_0[14];
};

class CNavValue81d5bcc {
public:
    CNavValue81d5bcc();
    CNavValue81d5bcc &operator=(const CNavValue81d5bcc &other) __asm__("FUN_081d5bee");

private:
    int m_0[4];
};

struct CProxyHandle {
    CProxyHandle();
    int m_0[3];
};

class CNavSelectionCriteria {
public:
    CNavSelectionCriteria();
    CNavSelectionCriteria &operator=(const CNavSelectionCriteria &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

class CHBByteBuffer {
public:
    CHBByteBuffer();
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CSNCNavPositioningData {
public:
    CSNCNavPositioningData(const CSNCNavPositioningData &other);

    CNavValue8e3ca5c m_0;
    CNavValue8defe44 m_48;
    CNavValue81d59d4 m_84;
    unsigned char m_90;
    char m_pad91[1];
    CNavValue81d5a9c m_92;
    int m_132;
    CNavValue81d5c34 m_136;
    int m_180;
    CNavValue81d5cdc m_184;
    CNavValue81d5bcc m_240;
    CProxyHandle m_256;
    CNavSelectionCriteria m_268;
    int m_324;
    int m_328;
    int m_332;
    CHBByteBuffer m_336;
};

#endif
