#ifndef CTEMICBTCONNECTIONLIST_H
#define CTEMICBTCONNECTIONLIST_H

#pragma interface

#include "CBluetoothAddress.h"

extern const CHBTraceInfo connectionListTrace __asm__("d_09d08d68");

class CTemicBTConnectionListEntry {
public:
    CTemicBTConnectionListEntry();
    CTemicBTConnectionListEntry(const CBluetoothAddress &address, unsigned short instance, unsigned char state);
    virtual ~CTemicBTConnectionListEntry();

    CTemicBTConnectionListEntry &operator=(const CTemicBTConnectionListEntry &other) __asm__("FUN_089d64b0");

    CBluetoothAddress m_address;
    unsigned short m_instance;
    unsigned char m_state;
    unsigned char m_connectReason;
    unsigned char m_disconnectReason;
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
    int m_4[2];
    char m_default[36];
};

class CTemicBTConnectionList {
public:
    CTemicBTConnectionList();
    virtual ~CTemicBTConnectionList();
    CTemicBTConnectionListEntry &at(int index) __asm__("FUN_089d6928");
    int find(const CTemicBTConnectionListEntry &entry) const __asm__("FUN_089d69e8");
    int count() const __asm__("FUN_089cc248");
    void add(const CTemicBTConnectionListEntry &entry) __asm__("FUN_089d6a80");

private:
    CTemicBTConnectionListEntry m_invalid;
    CTemicBTConnectionEntries m_entries;
};

#endif
