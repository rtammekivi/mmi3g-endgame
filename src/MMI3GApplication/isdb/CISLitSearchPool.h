#ifndef CISLITSEARCHPOOL_H
#define CISLITSEARCHPOOL_H

#pragma interface

#include "CISLitCodeTable.h"
#include "CISLitColumns.h"
#include "CISLitSearch.h"

class CISLitSearchPool;

struct CISLitSearchSlot {
    CISLitSearchSlot(CISLitDatabase *database);

    void open(const char *name) __asm__("FUN_08ccd9e8");
    int openText(int index, CISLitSearchPool *pool) __asm__("FUN_08ccda44");
    int openNextText(CISLitSearchPool *pool) __asm__("FUN_08ccdae4");

    int advance()
    {
        if (m_index > 0) {
            m_index--;
            return 1;
        }
        return m_search.nextText(1);
    }

    int m_isUsed;
    int m_isActive;
    int m_isKept;
    CISLitSearch m_search;
    char m_prefix[120];
    char m_name[120];
    int m_reserved[2];
    char m_text[120];
    int m_index;
    int m_state;
    int m_isDuplicate;
    CISLitLocation m_first;
    CISLitLocation m_last;
    short m_extra[10];
    int m_isLoaded;
};

struct CISLitSearchResult {
    int m_number;
    char m_text[8];
    int m_state;
    CISLitSearchSlot *m_slot;
    int m_index;
};

struct CISLitSearchMatch {
    CISLitSearchMatch();

    char m_text[120];
    char m_name[240];
    CISLitLocation m_first;
    CISLitLocation m_last;
    int m_state;
    int m_isNumber;
    char m_suffix[32];
    CISLitSearchSlot *m_slot;
    int m_index;
};

class CISLitSearchPool {
public:
    enum { SlotAmount = 5, RecordRoot = 1, AliasTable = 7000 };

    CISLitSearchPool(CISLitDatabase *database) __asm__("FUN_08ccb574");
    void clear() __asm__("FUN_08ccb598");
    void release() __asm__("FUN_08ccb5e0");
    void releaseFinished() __asm__("FUN_08ccb5f6");
    CISLitSearchSlot *openSlot(const char *name) __asm__("FUN_08ccb640");
    CISLitSearchSlot *getActive() const __asm__("FUN_08ccbe40");
    int getResultAmount() const __asm__("FUN_08ccbe80");
    int isRootOpen() const __asm__("FUN_08ccbee0");
    int prepareTexts(const CISLitColumns *columns, int mode) __asm__("FUN_08ccc7c4");
    CISLitSearch *getSearch() const __asm__("FUN_08ccc444");
    CISLitDecodeTree *getTree() const __asm__("FUN_08ccc460");
    int find(int first, int last, int isExact, const char *text, CISLitSearchMatch *matches, int *isMore, CISLitCodeTable *codes, void *context) __asm__("FUN_08ccbff8");
    int findOne(int index, int isExact, const char *text, CISLitSearchMatch *matches, int *isMore, void *context) __asm__("FUN_08ccc35c");
    int getResults(int first, int last, CISLitSearchResult *results, int *isMore) __asm__("FUN_08ccc38c");
    int prepare(const CISLitColumns *columns, int mode) __asm__("FUN_08ccb6cc");
    int fillColumns(CISLitSearchSlot *slot, CISLitColumns *columns, int isComplete) __asm__("FUN_08ccc784");
    int countTexts(int total, int amount, int &position, int &matches, int &texts) __asm__("FUN_08ccbf38");
    int readColumns(CISLitSearchSlot *slot, CISLitColumns *columns) __asm__("FUN_08ccc480");
    int openResult(int index, CISLitColumns *columns, unsigned long long *types, int isChildOpen, int isComplete) __asm__("FUN_08ccc814");
    int getNextCharacters(const CISLitColumns *columns, int hasSeparator, short *characters, int maximum, int isComplete) __asm__("FUN_08ccbbe8");
    int openTexts(CISLitColumns *columns, int amount) __asm__("FUN_08ccca70");
    int searchName(const CISLitColumns *columns, int x, int y, CISLitPoiHandler *handler) __asm__("FUN_08ccd298");
    int openLocation(const CISLitLocation *location, CISLitColumns *columns) __asm__("FUN_08ccd33c");
    int openStreet(CISLitColumns *columns) __asm__("FUN_08ccd3c0");
    CISLitDatabaseIterator *openIterator() __asm__("FUN_08cccc1c");
    int getLowestValue(CISLitDatabaseIterator *iterator) __asm__("FUN_08cccc48");
    int getHighestValue(CISLitDatabaseIterator *iterator) __asm__("FUN_08cccc98");

    long long getCategoryFlags(CISLitDatabaseIterator *iterator) __asm__("FUN_08cccce8");
    int getCategoryLevel(int category, int *tile, int *level, int *size, CISLitDatabaseIterator *iterator) __asm__("FUN_08cccfb4");
    int getSuperTypes(int maximum, int *types, CISLitDatabaseIterator *iterator) __asm__("FUN_08cccd70");
    int getCategories(int type, int maximum, int *categories, CISLitDatabaseIterator *iterator) __asm__("FUN_08cccea0");
    int getCategoryTypes(int maximum, int *types, CISLitDatabaseIterator *iterator) __asm__("FUN_08cccd70");
    const char *openAlias(int alias, int value, CISLitDatabaseIterator *iterator) __asm__("FUN_08ccd098");

    CISLitDatabase *m_database;
    char m_separator[12];
    CISLitSearchSlot *m_slots[SlotAmount];
};

#endif
