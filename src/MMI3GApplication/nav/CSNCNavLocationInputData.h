#ifndef CSNCNAVLOCATIONINPUTDATA_H
#define CSNCNAVLOCATIONINPUTDATA_H

#include "CHBString.h"

#pragma interface

class CHBInputStream;
class CHBOutputStream;

class CNavValue81d7c70 {
public:
    CNavValue81d7c70();
    CNavValue81d7c70 &operator=(const CNavValue81d7c70 &other) __asm__("FUN_081d7d30");

private:
    int m_0[8];
};

struct CProxyHandle {
    CProxyHandle();
    int m_0[3];
};

class CNavValue8e3b37c {
public:
    CNavValue8e3b37c(int size = 32);
    CNavValue8e3b37c &operator=(const CNavValue8e3b37c &other) __asm__("FUN_081d8a98");

private:
    int m_0[8];
};

class CNavSelectionCriteria {
public:
    CNavSelectionCriteria();
    CNavSelectionCriteria &operator=(const CNavSelectionCriteria &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

class CHBStringList {
public:
    CHBStringList();
    CHBStringList &operator=(const CHBStringList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CHBByteList {
public:
    CHBByteList();
    CHBByteList &operator=(const CHBByteList &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CNavValue8e3a194 {
public:
    CNavValue8e3a194();
    CNavValue8e3a194 &operator=(const CNavValue8e3a194 &other) __asm__("FUN_08e3a2b0");

private:
    int m_0[26];
};

class CSNCNavLocationInputData {
public:
    CSNCNavLocationInputData(const CSNCNavLocationInputData &other);
    CSNCNavLocationInputData(CHBInputStream &stream);

    int m_0;
    CNavValue81d7c70 m_4;
    CProxyHandle m_36;
    CHBString m_48;
    CNavValue8e3b37c m_52;
    CNavSelectionCriteria m_84;
    int m_140;
    int m_144;
    unsigned char m_148;
    unsigned char m_149;
    CHBStringList m_152;
    CHBByteList m_168;
    CHBString m_184;
    CHBString m_188;
    int m_192;
    CNavSelectionCriteria m_196;
    unsigned char m_252;
    CNavSelectionCriteria m_256;
    CHBByteList m_312;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    unsigned char m_344;
    char m_pad345[3];
    CNavValue8e3a194 m_348;
    int m_452;
    int m_456;
    int m_460;
    CHBString m_464;
    CHBStringList m_468;
    CHBStringList m_484;
};

CHBInputStream &operator>>(CHBInputStream &stream, CSNCNavLocationInputData &data) __asm__("FUN_081d9790");

#endif
