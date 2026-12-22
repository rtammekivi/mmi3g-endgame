#ifndef CLWTSDSDATACOLLECTORPOI_H
#define CLWTSDSDATACOLLECTORPOI_H

#pragma interface

#include "CISLitSearchPool.h"
#include "CLwtListRequest.h"
#include "CLwtPoiCategorieSpeller.h"
#include "CLwtSDSDataCollector.h"
#include "lwtPosition.h"

class CLwtSDSDataCollectorPoi : public CLwtSDSDataCollectorBase {
public:
    enum Kind { KindList = 1, KindCategories = 2, KindSearch = 3, KindSubcategories = 4 };
    enum { PrefixSize = 256, BufferSize = 1024, CountingMode = 2, NoCategory = -1, IconSourceRecord = 1, IconSourceCategory = 2 };

    CLwtSDSDataCollectorPoi(CISLitColumns *columns, CISLitSearchPool *pool, CISLitDatabaseIterator *iterator, CLwtPoiCategorieSpeller *speller,
                            int kind, int mode, int isComplete, int isLatin1);
    virtual ~CLwtSDSDataCollectorPoi();
    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f2275c");
    virtual int moveToFirst() __asm__("FUN_08f22560");
    virtual int moveToNext() __asm__("FUN_08f224e8");

private:
    void readRecord() __asm__("FUN_08f22390");
    int printText(const char *text, int number, char *buffer, int size) __asm__("FUN_08f226bc");

    CISLitColumns *m_columns;
    CISLitSearchPool *m_pool;
    CISLitDatabaseIterator *m_iterator;
    CLwtPoiCategorieSpeller *m_speller;
    CISLitSearch *m_search;
    unsigned m_index;
    int m_isValid;
    unsigned m_amount;
    CLwtPoiCategorie *m_categories;
    CLwtPoiCategorie **m_list;
    CISLitLocation m_last;
    CISLitLocation m_location;
    const char *m_text;
    int m_distance;
    short m_direction;
    SLwtPosition m_position;
    SLwtPosition m_currentPosition;
    int m_icon;
    int m_category;
    int m_isComplete;
    int m_isLatin1;
    int m_kind;
    int m_isList;
    int m_isSubcategory;
    char m_prefix[PrefixSize];
    CLwtListRequest m_request;
};

#endif
