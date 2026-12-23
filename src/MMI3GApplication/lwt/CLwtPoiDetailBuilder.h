#ifndef CLWTPOIDETAILBUILDER_H
#define CLWTPOIDETAILBUILDER_H

#pragma interface

#include "CLwtPoiSearchResult.h"
#include "CLwtTextQuery.h"

class CLwtPoiDetailBuilder {
public:
    enum { TextSize = 120, DetailSize = 256, TypeSchema = 5000, CategorySchema = 6000 };
    enum { StreetColumn = 1, NumberColumn = 3, CityColumn = 5, CategoryColumn = 19 };
    enum { StreetTag = '8', NumberTag = '1', CityTag = '9' };

    CLwtPoiDetailBuilder();

    int buildPoiDetails(CLwtPoiResultEntry *entry, int country) __asm__("FUN_08f24e60");
    const char *getTypeText() const __asm__("FUN_08f24ffc");
    const char *getGroupText() const __asm__("FUN_08f25010");

private:
    void loadTexts(int country) __asm__("FUN_08f24c24");

    CLwtColumns m_columns;
    short m_country;
    char m_typeText[TextSize];
    char m_groupText[TextSize];
};

#endif
