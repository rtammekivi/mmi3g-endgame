#ifndef CSMSSUBMITPDU_H
#define CSMSSUBMITPDU_H

#pragma interface

#include "CHBString.h"

class CSmsCoder {
public:
    CSmsCoder();
    ~CSmsCoder();

private:
    int m_0[20];
};

class CSmsAddress {
public:
    CSmsAddress(const CHBString &number);
    ~CSmsAddress();

private:
    int m_0[9];
};

class CSmsTime {
public:
    CSmsTime();
    ~CSmsTime();
    void setDate(unsigned short year, unsigned char month, unsigned char day) __asm__("FUN_0832adf0");
    void setTime(unsigned char hour, unsigned char minute, unsigned char second, int millisecond) __asm__("FUN_0832a98c");

private:
    int m_0[2];
};

class CSmsValidity {
public:
    CSmsValidity();
    ~CSmsValidity();
    void setAbsolute(const CSmsTime &time, unsigned char zone) __asm__("FUN_08f776d4");
    void setRelative(unsigned char period) __asm__("FUN_08f77714");

private:
    int m_0[8];
};

class CSmsSubmitPdu {
public:
    CSmsSubmitPdu(CSmsCoder &coder);
    ~CSmsSubmitPdu();
    int setKind(const unsigned char &kind) __asm__("FUN_08f781d0");
    int setDestination(const CSmsAddress &address) __asm__("FUN_08f78160");
    int setServiceCenter(const CSmsAddress &address) __asm__("FUN_08f77fa0");
    int setText(const CHBString &text) __asm__("FUN_08f783c4");
    int setReplyPath(const int &enabled) __asm__("FUN_08f78056");
    int setStatusReport(const int &enabled) __asm__("FUN_08f7808a");
    int setValidity(const CSmsValidity &validity) __asm__("FUN_08f78240");
    int encode(CHBString &pdu) __asm__("FUN_08f78520");

private:
    int m_0[129];
};

#endif
