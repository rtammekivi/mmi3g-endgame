#ifndef CLWTBESTMATCHINSTANCE_H
#define CLWTBESTMATCHINSTANCE_H

#pragma interface

#include "CISLitSearchPool.h"
#include "CLwtRankingList.h"

struct SLwtRankedLocation {
    int m_city;
    int m_postalCode;
    int m_street;
    CISLitLocation m_state;
    int m_stateCity;
};

class CLwtTBMRankingList {
public:
    enum { TextSize = 120 };

    CLwtTBMRankingList();
    int containsLocation(const SLwtRankedLocation &location, int column) const __asm__("FUN_08f141e8");
    int goToItem(int index, int first, int last, int isFinal) __asm__("FUN_08f14404");
    int insertText(const char *text, const char *refinement, unsigned cost, SLwtRankedLocation location) __asm__("FUN_08f14368");
    void setCity(const char *city) __asm__("FUN_08f14194");
    void setPostalCode(const char *postalCode) __asm__("FUN_08f141b0");
    void setStreet(const char *street) __asm__("FUN_08f141cc");
    void initialize(CISLitSearchPool *pool, CISLitDatabaseIterator *iterator, CISLitColumns *columns, CISLitColumns *target) __asm__("FUN_08f14170");
    char *getTexts() __asm__("FUN_08f100c0");
    int getTextSize() __asm__("FUN_08f100d4");

    CLwtRankingList<SLwtRankedLocation> m_list;
    char m_texts[CLwtRankingList<SLwtRankedLocation>::MaximumAmount][2][TextSize];
    CISLitColumns *m_columns;
    CISLitColumns *m_target;
    CISLitSearchPool *m_pool;
    CISLitDatabaseIterator *m_iterator;
    char m_city[TextSize];
    char m_postalCode[TextSize];
    char m_street[TextSize];
};

class CLwtBestMatchInstance {
public:
    CLwtBestMatchInstance();

    CISLitColumns m_request;
    CLwtTBMRankingList m_ranking;
    CISLitColumns m_search;
    CISLitColumns m_result;
};

class CLwtBestMatchInstancePool {
public:
    enum { InstanceAmount = 1, LastHandle = 0x7fffffff };

    CLwtBestMatchInstancePool();
    virtual ~CLwtBestMatchInstancePool();

    int createInstance() __asm__("FUN_08f14020");
    int hasInstance(int handle) const __asm__("FUN_08f140dc");
    CLwtBestMatchInstance *getInstance(int handle) __asm__("FUN_08f14118");

    CLwtBestMatchInstance m_instances[InstanceAmount];
    int m_handles[InstanceAmount];
    int m_nextHandle;
};

#endif
