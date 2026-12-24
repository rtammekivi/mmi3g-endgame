#ifndef CABBREVIATIONLIST_H
#define CABBREVIATIONLIST_H

#pragma interface

#include "CAbbreviationEntry.h"

class CAbbreviationList {
public:
    CAbbreviationList(void *configuration);
    ~CAbbreviationList();
    int load(const char *country) __asm__("FUN_09384fa8");
    void clear() __asm__("FUN_093842e8");

private:
    enum { EntryAmount = 64 };

    char m_0[256];
    int m_amount;
    int m_260;
    char m_country[3140];
    int m_3404;
    CAbbreviationEntry m_entries[EntryAmount];
    int m_9296[66];
};

#endif
