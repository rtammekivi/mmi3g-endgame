#ifndef CSPHSWDLLOGGINGSTUBDEBUG_H
#define CSPHSWDLLOGGINGSTUBDEBUG_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CHBTrace.h"

template <> const int &CHBList<int>::operator[](int i) const;
template <> const CHBString &CHBList<CHBString>::operator[](int i) const;

template <class T> inline const T &item(const CHBList<T> &list, int i)
{
    return list[i];
}

class CSPHSwdlLoggingStub {
public:
    void responseGetUnusualEvent(const int &event, const CHBString &device, const CHBString &file,
                                 const CHBString &time, const char &retry, const int &count) __asm__("FUN_08723430");
    void responseGetUnusualEvents(const CHBList<int> &events, const CHBList<CHBString> &times)
        __asm__("FUN_08723524");
    void responseGetGeneralInformation(const int &standard, const CHBString &region, const CHBString &variant,
                                       const int &retry, const CHBString &release, const unsigned &crc,
                                       const CHBList<int> &signature, const int &engineering,
                                       const unsigned short &stage, const CHBList<int> &key) __asm__("FUN_087235dc");
    void responseGetHistory(const CHBList<CHBString> &devices, const CHBList<int> &results) __asm__("FUN_08723798");
};

class CSPHSwdlLoggingStubDebug : public CSPHSwdlLoggingStub {
public:
    CHBString eventToString(int event) const __asm__("FUN_08631b50");
    CHBString resultToString(int result) const __asm__("FUN_08632100");
    void responseGetUnusualEvent(const int &event, const CHBString &device, const CHBString &file,
                                 const CHBString &time, const char &retry, const int &count) __asm__("FUN_0863201c");
    void responseGetUnusualEvents(const CHBList<int> &events, const CHBList<CHBString> &times)
        __asm__("FUN_086321b0");
    void responseGetGeneralInformation(const int &standard, const CHBString &region, const CHBString &variant,
                                       const int &retry, const CHBString &release, const unsigned &crc,
                                       const CHBList<int> &signature, const int &engineering,
                                       const unsigned short &stage, const CHBList<int> &key) __asm__("FUN_08632294");
    void responseGetHistory(const CHBList<CHBString> &devices, const CHBList<int> &results) __asm__("FUN_08632438");
};

#endif
