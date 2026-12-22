#ifndef CLWTPOISEARCHRESULT_H
#define CLWTPOISEARCHRESULT_H

#pragma interface

#include "lwtPosition.h"

struct CLwtPoiItem {
    enum { NameSize = 512 };

    SLwtPosition m_position;
    char m_name[NameSize];
    unsigned m_distance;
    short m_direction;
    int m_identifier;
    int m_reserved[3];
    int m_category;
    int m_icon;
};

class CLwtPoiResultList {
public:
    short select(const char *text, int mode) __asm__("FUN_08f2c37c");
};

class CLwtPoiSearchResult {
public:
    enum { NotFound = -1 };

    int select(const char *text, short first, int mode) __asm__("FUN_08f22100");

    int m_reserved;
    CLwtPoiResultList *m_list;
    short m_first;
    short m_selected;
    short m_result;
    int m_mode;
};

#endif
