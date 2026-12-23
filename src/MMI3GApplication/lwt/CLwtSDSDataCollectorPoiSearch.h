#ifndef CLWTSDSDATACOLLECTORPOISEARCH_H
#define CLWTSDSDATACOLLECTORPOISEARCH_H

#pragma interface

#include "CLwtPoiSearchResult.h"
#include "CLwtSDSDataCollector.h"

class CLwtSDSDataCollectorPoiSearch : public CLwtSDSDataCollectorBase {
public:
    enum Kind { KindList = 1, KindCategories = 2, KindSearch = 3 };
    enum { BufferSize = 480 };

    CLwtSDSDataCollectorPoiSearch(CLwtPoiSearchResult *result, int kind, short first, int mode, int isLatin1);
    virtual ~CLwtSDSDataCollectorPoiSearch();
    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f21d98");
    virtual int moveToFirst() __asm__("FUN_08f22078");
    virtual int moveToNext() __asm__("FUN_08f220c0");

private:
    CLwtPoiSearchResult *m_result;
    int m_kind;
    short m_index;
    short m_amount;
    int m_isLatin1;
    const CLwtPoiItem *m_item;
    int m_isValid;
    SLwtPosition m_position;
    int m_distance;
    short m_direction;
};

#endif
