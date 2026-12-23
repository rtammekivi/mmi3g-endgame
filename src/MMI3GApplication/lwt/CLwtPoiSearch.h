#ifndef CLWTPOISEARCH_H
#define CLWTPOISEARCH_H

#pragma interface

#include "CLwtPoiSearchResultBase.h"

class CISLitColumns;
class CISLitDatabaseIterator;
class CISLitSearchPool;
class CLwtPoiResultList;
class CLwtTextSource;

class CLwtPoiSearcher {
public:
    virtual ~CLwtPoiSearcher();
};

class CLwtPoiTypeSearcher : public CLwtPoiSearcher {
public:
    CLwtPoiTypeSearcher(void *source, CISLitSearchPool *pool, CLwtTextSource *texts);
    void prepare(int type, int number, int x, int y, int width, int country, int isCategory, int isWide) __asm__("FUN_08f2748c");
    void setNumber(int number) __asm__("FUN_08f1c6e6");

private:
    int m_values[288];
};

class CLwtPoiGeoSearcher : public CLwtPoiSearcher {
public:
    CLwtPoiGeoSearcher(void *source, CISLitSearchPool *pool, CLwtTextSource *texts);
    ~CLwtPoiGeoSearcher();
    void setPosition(int x, int y, int width) __asm__("FUN_08f27fd0");
    CISLitColumns *getColumns() __asm__("FUN_08f1c6d4");

private:
    int m_values[1131];
};

class CLwtPoiAreaSearcher : public CLwtPoiSearcher {
public:
    CLwtPoiAreaSearcher(void *source, CISLitSearchPool *pool, CLwtTextSource *texts);
    ~CLwtPoiAreaSearcher();
    void setPosition(int type, int number, int x, int y, int width, int isWide) __asm__("FUN_08f28244");
    void setCenter(int x, int y) __asm__("FUN_08f28278");

private:
    int m_values[24];
};

class CLwtPoiSearch {
public:
    enum { Unchanged = 0, FilterChanged = 1, Widened = 2, Different = 3 };
    enum { Finished = 1, Failed = 2 };

    void setIterator(CISLitDatabaseIterator *iterator) __asm__("FUN_08f2c590");
    unsigned compare(const SLwtPoiRequest &request) __asm__("FUN_08f1c5fc");
    int getFilterAmount(const SLwtPoiRequest &request) __asm__("FUN_08f1c614");
    void setMode(int mode) __asm__("FUN_08f1c62c");
    void reset() __asm__("FUN_08f2c5a0");
    void stop() __asm__("FUN_08f2c5ec");
    void updateFilter(const SLwtPoiRequest &request) __asm__("FUN_08f2c6f4");
    void refilter(int maximum, int isSorted) __asm__("FUN_08f2c620");
    int run(CLwtPoiSearcher *searcher, int isNew, int isNotifying) __asm__("FUN_08f2ce78");

private:
    int m_values[790];
};

#endif
