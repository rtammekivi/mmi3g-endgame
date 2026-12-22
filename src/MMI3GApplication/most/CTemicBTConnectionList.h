#ifndef CTEMICBTCONNECTIONLIST_H
#define CTEMICBTCONNECTIONLIST_H

#pragma interface

#include "CBluetoothAddress.h"

extern const CHBTraceInfo connectionListTrace __asm__("d_09d08d68");

class CTemicBTConnectionListEntry {
public:
    virtual ~CTemicBTConnectionListEntry();

    CBluetoothAddress m_address;
    unsigned short m_profile;
    char m_22;
    char m_23;
    char m_24;
    CHBString m_name;
    CHBString m_service;
};

class CTemicBTConnectionEntries {
public:
    CTemicBTConnectionListEntry &operator[](int i) __asm__("FUN_089d68f0");
    const CTemicBTConnectionListEntry &operator[](int i) const __asm__("FUN_089d69b0");
    int count() const { return m_count; }

private:
    int m_count;
};

class CTemicBTConnectionList {
public:
    virtual ~CTemicBTConnectionList();
    CTemicBTConnectionListEntry &at(int index) __asm__("FUN_089d6928");
    int find(const CTemicBTConnectionListEntry &entry) const __asm__("FUN_089d69e8");

private:
    CTemicBTConnectionListEntry m_invalid;
    CTemicBTConnectionEntries m_entries;
};

#endif
