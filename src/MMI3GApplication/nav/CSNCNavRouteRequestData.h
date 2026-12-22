#ifndef CSNCNAVROUTEREQUESTDATA_H
#define CSNCNAVROUTEREQUESTDATA_H

#include "CHBString.h"

#pragma interface

class CHBInputStream;
class CHBOutputStream;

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

class CNavValue8e3df6c {
public:
    CNavValue8e3df6c();

private:
    int m_0[6];
};

class CHBByteList {
public:
    CHBByteList();
    CHBByteList &operator=(const CHBByteList &other) __asm__("FUN_08086194");
    void read(CHBInputStream &stream) __asm__("FUN_0808c5b4");
    void write(CHBOutputStream &stream) const __asm__("FUN_0808c4d8");

private:
    int m_0[4];
};

class CNavLocation {
public:
    CNavLocation();
    CNavLocation &operator=(const CNavLocation &other) __asm__("FUN_081b03bc");

private:
    int m_0[5];
};

class CNavValue8e3ce54 {
public:
    CNavValue8e3ce54();

private:
    int m_0[53];
};

class CHBByteBuffer {
public:
    CHBByteBuffer();
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CNavValue81d5110 {
public:

private:
    int m_0;
};

class CSNCNavRouteRequestData {
public:
    CSNCNavRouteRequestData(CHBInputStream &stream);

    CProxyHandle m_0;
    CNavTripRoute m_12;
    unsigned m_2212;
    CNavSelectionCriteria m_2216;
    unsigned short m_2272;
    unsigned char m_2274;
    char m_pad2275[1];
    CNavValue8e3df6c m_2276;
    unsigned short m_2300;
    unsigned char m_2302;
    CHBByteList m_2304;
    CNavLocation m_2320;
    unsigned char m_2340;
    CNavLocation m_2344;
    long m_2364;
    unsigned char m_2368;
    unsigned char m_2369;
    unsigned char m_2370;
    unsigned char m_2371;
    int m_2372;
    unsigned short m_2376;
    unsigned char m_2378;
    unsigned char m_2379;
    unsigned char m_2380;
    CHBString m_2384;
    CHBByteList m_2388;
    CNavValue8e3ce54 m_2404;
    CHBByteBuffer m_2616;
    CNavLocation m_2640;
    CNavValue81d5110 m_2660;
};

CHBInputStream &operator>>(CHBInputStream &stream, CSNCNavRouteRequestData &data) __asm__("FUN_081d55b4");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CSNCNavRouteRequestData &data) __asm__("FUN_081d53ac");

#endif
