#ifndef CSWDOWNLOADEVENTLIST_H
#define CSWDOWNLOADEVENTLIST_H

#pragma interface

#include "CSWString.h"

class CSWDownloadRetryList {
public:
    int removeAll() __asm__("FUN_086562f0");

private:
    int m_0;
};

class CSWDownloadEvent {
public:
    int result(int &error, int &needed, int &installed, int *code) const __asm__("FUN_08655b7c");

    CSWString m_device;
    CSWString m_application;
    int m_number;
    unsigned char m_applicationNumber;
    int m_isData;
    int m_size;
    int m_validSize;
    int m_copiedSize;
    CSWDownloadRetryList m_retries;
    char m_52[44];
    CSWString m_oldVersion;
    int m_108;
    CSWString m_newVersion;
};

class CSWDownloadEventList {
public:
    unsigned count() const __asm__("FUN_08651870");
    CSWDownloadEvent &at(unsigned index) __asm__("FUN_086519e4");
};

#endif
