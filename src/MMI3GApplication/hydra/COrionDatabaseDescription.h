#ifndef CORIONDATABASEDESCRIPTION_H
#define CORIONDATABASEDESCRIPTION_H

#pragma interface

#include "CGLoader.h"

int compareBytes(const char *a, const char *b, unsigned size) __asm__("memcmp");

struct COrionName {
    enum { MaximumLength = 15 };

    int operator==(const char *text) const
    {
        if (compareBytes(text, m_text, m_length) != 0)
            return 0;
        return text[m_length] == 0;
    }
    int operator!=(const char *text) const
    {
        if (compareBytes(text, m_text, m_length) != 0)
            return 1;
        return text[m_length] != 0;
    }

    unsigned char m_length;
    char m_text[MaximumLength];
};

struct COrionDatabaseDescription {
    COrionName m_model;
    unsigned long long m_timestamp;
    unsigned long long m_size;
    COrionName m_name;
    unsigned char m_resourceAmount;
    unsigned char m_resourceIndex;
};

bool getDatabaseDescription(CHeapManagement *heap, COrionLoader *loader, COrionDatabaseDescription &description)
    __asm__("FUN_08cdfc54");

#endif
