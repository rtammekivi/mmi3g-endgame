#ifndef CLWTPOISEARCH_H
#define CLWTPOISEARCH_H

#pragma interface

#include "CISLitColumns.h"
#include "CLwtIndexSet.h"
#include "CLwtPoiPendingSet.h"
#include "CLwtPoiSearchFilter.h"
#include "CLwtPoiSearchResult.h"
#include "CLwtPoiSearchResultBase.h"
#include "CLwtPoiTileTarget.h"

class CISLitColumns;
class CISLitDatabaseIterator;
class CISLitSearchPool;
class CLwtPoiResultList;
class CLwtPoiDatabase;

class CLwtPoiSearchTarget {
public:
    CLwtPoiSearchTarget();
    virtual ~CLwtPoiSearchTarget();
    virtual int addEntry(const CLwtPoiResultEntry &entry) = 0;
    virtual int setDistance(int distance) = 0;
    virtual int getAmount() = 0;
    virtual CLwtPoiResultEntry *getEntries() = 0;
    virtual int isFull() = 0;
    virtual int isComplete(unsigned distance) = 0;
};

class CLwtPoiSearcherBase {
public:
    CLwtPoiSearcherBase();
    virtual ~CLwtPoiSearcherBase();
    virtual int search(CLwtPoiSearchTarget *target) = 0;
    virtual void cancel() = 0;
    virtual int isSorted() = 0;
    virtual int isRefined() = 0;
    virtual int isRestarting() = 0;
    virtual int getDistance() = 0;
};

class CLwtPoiSearcher : public CLwtPoiSearcherBase {
public:
    CLwtPoiSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database);
    virtual ~CLwtPoiSearcher();
    virtual int search(CLwtPoiSearchTarget *target) = 0;
    virtual void cancel() __asm__("FUN_08f27438");
    virtual int isSorted() __asm__("FUN_08f2744c");
    virtual int isRefined() __asm__("FUN_08f2745c");
    virtual int isRestarting() __asm__("FUN_08f2746c");
    virtual int getDistance() __asm__("FUN_08f2747c");

    void setPosition(int x, int y) __asm__("FUN_08f2856c");
    void setCenterPosition(int x, int y) __asm__("FUN_08f2866c");
    void setEntryPosition(int x, int y) __asm__("FUN_08f28550");
    void measure(int x, int y, unsigned *distance, short *direction) __asm__("FUN_08f28688");
    int getPoiDistance(int x, int y) __asm__("FUN_08f286c4");
    int getCategoryTable(int category) __asm__("FUN_08f286fc");
    unsigned getScaledDistance(int distance) __asm__("FUN_08f28734");

    void *m_source;
    CISLitSearchPool *m_pool;
    CLwtPoiDatabase *m_database;
    CLwtPoiSearchTarget *m_target;
    SLwtPosition m_position;
    float m_scale;
    int m_x;
    int m_y;
    SLwtPosition m_center;
    SLwtPosition m_entryPosition;
    int m_isCancelled;
};

class CLwtPoiTypeSearcher : public CLwtPoiSearcher, public CLwtPoiTileTarget {
public:
    enum { TypeAmount = 256, BucketAmount = 57, TableCategories = 20, TableTypes = 2, SchemaCategory = 6000 };

    CLwtPoiTypeSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database);
    virtual ~CLwtPoiTypeSearcher();
    virtual int search(CLwtPoiSearchTarget *target) __asm__("FUN_08f278f0");
    virtual int addPoi(const char *name, const char *details, int x, int y, int type, int number, CISLitDatabaseIterator *iterator) __asm__("FUN_08f27cac");
    virtual int isActive() __asm__("FUN_08f27500");

    void prepare(int type, int number, int x, int y, int width, int country, int isCategory, int isWide) __asm__("FUN_08f2748c");
    void setNumber(int number) __asm__("FUN_08f1c6e6");
    void readSuperTypes() __asm__("FUN_08f27514");
    void readTypes() __asm__("FUN_08f2756c");
    void readTypesOfSuperType() __asm__("FUN_08f275c0");
    void readSubTypes() __asm__("FUN_08f27624");
    void reportTypes() __asm__("FUN_08f276f4");
    void collectTypes() __asm__("FUN_08f2788c");

private:
    int m_superType;
    int m_type;
    int m_width;
    int m_country;
    int m_number;
    int m_isCategory;
    int m_isWide;
    CLwtIndexSet m_found;
    int m_types[TypeAmount];
    unsigned m_typeAmount;
};

class CLwtPoiAttributeSearcher : public CLwtPoiSearcher, public CLwtPoiTileTarget {
public:
    CLwtPoiAttributeSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database);
    ~CLwtPoiAttributeSearcher();
    virtual int search(CLwtPoiSearchTarget *target) __asm__("FUN_08f27da8");
    virtual int addPoi(const char *name, const char *details, int x, int y, int type, int number, CISLitDatabaseIterator *iterator) __asm__("FUN_08f27e4c");
    virtual int isActive() __asm__("FUN_08f27eb0");

    int open(int number) __asm__("FUN_08f1c6b4");
    void setPosition(int number, int x, int y, int width, int country) __asm__("FUN_08f27d7c");
    int getType() const __asm__("FUN_08f1c6a0");

private:
    int m_number;
    int m_width;
    int m_country;
    int m_isFound;
    int m_table;
};

class CLwtPoiLocationTarget {
public:
    virtual int addLocation(const CISLitLocation &location, int x, int y, short type, short number, int range, CISLitDatabaseIterator *iterator) = 0;
    virtual ~CLwtPoiLocationTarget();
    virtual int handleEnd() __asm__("FUN_0822c4d4");
};

class CLwtPoiGeoSearcher : public CLwtPoiSearcher, public CLwtPoiLocationTarget {
public:
    CLwtPoiGeoSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database);
    ~CLwtPoiGeoSearcher();
    virtual int search(CLwtPoiSearchTarget *target) __asm__("FUN_08f27ff8");
    virtual int isSorted() __asm__("FUN_08f27ec4");
    virtual int getDistance() __asm__("FUN_08f27ed4");
    virtual int addLocation(const CISLitLocation &location, int x, int y, short type, short number, int range, CISLitDatabaseIterator *iterator)
        __asm__("FUN_08f28068");

    void setPosition(int x, int y, int width) __asm__("FUN_08f27fd0");
    CISLitColumns *getColumns() __asm__("FUN_08f1c6d4");

private:
    int m_width;
    int m_range;
    unsigned m_distance;
    CISLitColumns m_columns;
    CISLitDatabaseIterator *m_iterator;
};

class CLwtPoiAreaSearcher : public CLwtPoiSearcher, public CLwtPoiTileTarget {
public:
    CLwtPoiAreaSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database);
    ~CLwtPoiAreaSearcher();
    virtual int search(CLwtPoiSearchTarget *target) __asm__("FUN_08f2829c");
    virtual int isRefined() __asm__("FUN_08f28184");
    virtual int getDistance() __asm__("FUN_08f28194");
    virtual int addPoi(const char *name, const char *details, int x, int y, int type, int number, CISLitDatabaseIterator *iterator) __asm__("FUN_08f28388");
    virtual int isActive() __asm__("FUN_08f284b8");

    void setPosition(int type, int number, int x, int y, int width, int isWide) __asm__("FUN_08f28244");
    void setCenter(int x, int y) __asm__("FUN_08f28278");

private:
    int m_type;
    int m_number;
    int m_width;
    int m_isWide;
    int m_hasCenter;
    int m_distance;
};

class CLwtPoiSearch : public CLwtPoiSearchTarget {
public:
    enum { Unchanged = 0, FilterChanged = 1, Widened = 2, Different = 3 };
    enum { Finished = 1, Failed = 2 };
    enum { ModeDirect = 0, ModeFiltered = 1, ModePending = 2, ModeCollecting = 3 };

    CLwtPoiSearch(CLwtPoiResultList *list, unsigned short capacity);
    virtual ~CLwtPoiSearch();
    virtual int addEntry(const CLwtPoiResultEntry &entry) __asm__("FUN_08f2cda4");
    virtual int setDistance(int distance) __asm__("FUN_08f2cc84");
    virtual int getAmount() __asm__("FUN_08f2c744");
    virtual CLwtPoiResultEntry *getEntries() __asm__("FUN_08f2c75c");
    virtual int isFull() __asm__("FUN_08f2c774");
    virtual int isComplete(unsigned distance) __asm__("FUN_08f2c78c");

    void setIterator(CISLitDatabaseIterator *iterator) __asm__("FUN_08f2c590");
    unsigned compare(const SLwtPoiRequest &request) __asm__("FUN_08f1c5fc");
    int getFilterAmount(const SLwtPoiRequest &request) __asm__("FUN_08f1c614");
    void setMode(int mode) __asm__("FUN_08f1c62c");
    void reset() __asm__("FUN_08f2c5a0");
    void stop() __asm__("FUN_08f2c5ec");
    void updateFilter(const SLwtPoiRequest &request) __asm__("FUN_08f2c6f4");
    void refilter(int maximum, int isSorted) __asm__("FUN_08f2c620");
    void loadPending() __asm__("FUN_08f2cb4c");
    int run(CLwtPoiSearcherBase *searcher, int isNew, int isNotifying) __asm__("FUN_08f2ce78");

private:
    CLwtPoiResultList *m_list;
    CLwtPoiPendingSet m_pending;
    CISLitDatabaseIterator *m_iterator;
    CLwtPoiSearcherBase *m_searcher;
    CLwtPoiSearchFilterManager m_filters;
    int m_mode;
    int m_reserved;
    unsigned short m_pendingAmount;
    unsigned short m_capacity;
    int m_distance;
    int m_isSorted;
    int m_hasNewFilter;
    int m_isStopped;
};

void setLitAttributes(CISLitDatabaseIterator *iterator, CLwtPoiAttribute *attributes, int amount) __asm__("FUN_08ccb334");

#endif
