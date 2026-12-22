#ifndef CSNCNAVROUTEDATA_H
#define CSNCNAVROUTEDATA_H

#include "CHBString.h"

#pragma interface

class CHBInputStream;
class CHBOutputStream;

class CNavValue81d2a6c {
public:
    CNavValue81d2a6c();
    CNavValue81d2a6c &operator=(const CNavValue81d2a6c &other) __asm__("FUN_081d2a8a");

private:
    int m_0[4];
};

class CNavValue81d2bc8 {
public:
    CNavValue81d2bc8();
    CNavValue81d2bc8 &operator=(const CNavValue81d2bc8 &other) __asm__("FUN_081d2c00");

private:
    int m_0[8];
};

struct CProxyHandle {
    CProxyHandle();
    int m_0[3];
};

class CNavTripRoute {
public:
    CNavTripRoute(int size = 8);
    CNavTripRoute &operator=(const CNavTripRoute &other) __asm__("FUN_081d3a68");

private:
    int m_0[550];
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

class CNavValue81d2b1c {
public:
    CNavValue81d2b1c();
    CNavValue81d2b1c &operator=(const CNavValue81d2b1c &other) __asm__("FUN_081d2b58");

private:
    int m_0[6];
};

class CNavValue8e34890 {
public:
    CNavValue8e34890();
    CNavValue8e34890 &operator=(const CNavValue8e34890 &other) __asm__("FUN_081d3b20");

private:
    int m_0[5];
};

class CNavLocation {
public:
    CNavLocation();
    CNavLocation &operator=(const CNavLocation &other) __asm__("FUN_081b03bc");

private:
    int m_0[5];
};

class CSNCNavRouteData {
public:
    CSNCNavRouteData(const CSNCNavRouteData &other);

    CNavValue81d2a6c m_0;
    unsigned char m_16;
    char m_pad17[3];
    CNavValue81d2bc8 m_20;
    CProxyHandle m_52;
    unsigned short m_64;
    CNavTripRoute m_68;
    unsigned m_2268;
    CNavSelectionCriteria m_2272;
    unsigned char m_2328;
    CHBByteBuffer m_2332;
    CNavValue81d2b1c m_2356;
    long m_2380;
    long m_2384;
    int m_2388;
    CNavValue8e34890 m_2392;
    long m_2412;
    long m_2416;
    long m_2420;
    unsigned char m_2424;
    unsigned char m_2425;
    unsigned m_2428;
    unsigned char m_2432;
    CHBByteBuffer m_2436;
    unsigned short m_2460;
    int m_2464;
    CHBString m_2468;
    CHBByteBuffer m_2472;
    CNavLocation m_2496;
};

CHBInputStream &operator>>(CHBInputStream &stream, CSNCNavRouteData &data) __asm__("FUN_081d47c8");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CSNCNavRouteData &data) __asm__("FUN_081d4a54");

#endif
