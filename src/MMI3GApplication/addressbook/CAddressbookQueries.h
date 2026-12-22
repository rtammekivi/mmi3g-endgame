#ifndef CADDRESSBOOKQUERIES_H
#define CADDRESSBOOKQUERIES_H

#include "CHBDmsSqlClient.h"

#pragma interface

enum EViewType {
    VIEW_ALL,
    VIEW_PHONE,
    VIEW_NAVI,
    VIEW_TOP_DESTINATION,
    VIEW_VOICE_TAG,
    VIEW_BLUETOOTH = 6,
    VIEW_USB,
    VIEW_SD_CARD_LEFT,
    VIEW_SD_CARD_RIGHT,
    VIEW_NONE
};

class CAddressbookQueries {
public:
    CAddressbookQueries(int capacity);
    ~CAddressbookQueries();
    int find(const int &type) const __asm__("FUN_08880860");
    const CHBString &valueAt(int index) const __asm__("FUN_0887ebf4");
    void insert(const int &type, const CHBString &query) __asm__("FUN_08880bf4");

private:
    int m_0[7];
};

class CAddressbookListEntry {
public:
    CAddressbookListEntry();
    ~CAddressbookListEntry() {}
    long long id() const __asm__("FUN_09073316");

private:
    int m_0[4];
    CHBString m_name;
    int m_20[4];
};

class CAddressbookListEntries {
public:
    CAddressbookListEntries();
    ~CAddressbookListEntries();
    int count() const { return m_count; }
    void clear() __asm__("FUN_0887fc28");
    void remove(int from, int to) __asm__("FUN_08886420");
    void removeLast() __asm__("FUN_0888630a");
    const CAddressbookListEntry &operator[](int index) const __asm__("FUN_0887e99c");

private:
    int m_count;
    int m_4[11];
};

int readListEntries(CHBDmsSqlView *view, CAddressbookListEntries &entries) __asm__("FUN_0887fe2c");
void releaseView(CHBDmsSqlView *&view) __asm__("FUN_0887a724");

#endif
