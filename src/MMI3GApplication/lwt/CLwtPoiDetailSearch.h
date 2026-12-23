#ifndef CLWTPOIDETAILSEARCH_H
#define CLWTPOIDETAILSEARCH_H

#pragma interface

#include "CLwtNameList.h"
#include "CLwtPoiSearchResult.h"
#include "CLwtPoiSearchResultBase.h"

class CLwtPoiDetailSearch {
public:
    enum { TextSize = 120, NameAmount = 32, AttributeAmount = 32, AttributeColumn = 22, NameColumn = 23 };
    enum { TypeSchema = 5000, CategorySchema = 6000, ChildType = 1, ParentType = 4098 };

    void sendDetails(const SLwtPoiRequest &request, const CLwtPoiResultEntry *entry) __asm__("FUN_08f249b0");

private:
    int openEntry(const CLwtPoiResultEntry *entry) __asm__("FUN_08f246e4");
    void sendType(const SLwtPoiRequest &request, const CLwtPoiResultEntry *entry, int isChild) __asm__("FUN_08f243c4");
    void sendCategories(const SLwtPoiRequest &request, const CLwtPoiResultEntry *entry) __asm__("FUN_08f244cc");
    void sendNames(const SLwtPoiRequest &request, const CLwtPoiResultEntry *entry) __asm__("FUN_08f2488c");
    void addName(const SLwtNameResult *result) __asm__("FUN_08f24760");

    CLwtColumns m_columns;
    CISLitLocation m_location;
    CLwtPoiResultList m_list;
    SLwtPosition m_position;
};

CLwtPoiDetailSearch *getLwtPoiDetailSearch() __asm__("FUN_08f24380");

#endif
