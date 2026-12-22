#ifndef CASWDLLOGUNUSUALEVENTREADER_H
#define CASWDLLOGUNUSUALEVENTREADER_H

#pragma interface

#include "CASWDLLoggingDataContainer.h"

class CASWDLLogUnusualEventReader {
public:
    CASWDLLogUnusualEventReader();
    virtual ~CASWDLLogUnusualEventReader();
    int code(int index) const __asm__("FUN_0868cc64");
    const CSWString &version(int index) const __asm__("FUN_0868cd30");
    const CSWString &device(int index) const __asm__("FUN_0868cd9c");
    const CSWString &name(int index) const __asm__("FUN_0868ce08");
    void read() __asm__("FUN_0868ce74");

private:
    CSWUnusualEventList m_events;
    CSWString m_unknown;
};

#endif
