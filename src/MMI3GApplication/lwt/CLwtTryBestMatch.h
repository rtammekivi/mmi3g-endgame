#ifndef CLWTTRYBESTMATCH_H
#define CLWTTRYBESTMATCH_H

#pragma interface

#include "CISLitSearchPool.h"

class CLwtCountryDetails;
class CNavDataQueue;

struct SLwtBestMatchRequest;

class CLwtTryBestMatch {
public:
    enum { ColumnAmount = 34 };
    enum Column {
        Country = 1,
        City = 2,
        PostalCode = 3,
        Street = 5,
        State = 24,
        StateCity = 25,
        StateDistrict = 27,
        StateStreet = 28,
        AreaCity = 29,
        AreaPostalCode = 30,
        AreaStreet = 31,
        AreaNumber = 33,
        Position = 34
    };
    enum Result { Matched = 0, NotFound = 1, Incomplete = 3, Replaced = 4, Ambiguous = 5, Unused = -1 };

    CLwtTryBestMatch(CNavDataQueue *queue);
    ~CLwtTryBestMatch();

    void init() __asm__("FUN_08f147f4");
    void setResult(int column, int result) __asm__("FUN_08f148a2");
    int search(int column) __asm__("FUN_08f148b8");
    int isUnique(int isSeparatorAllowed) __asm__("FUN_08f14900");
    int matchColumn(int column) __asm__("FUN_08f14960");
    int matchState(int cityColumn) __asm__("FUN_08f149b4");
    int matchCity(int cityColumn, int postalColumn, int streetColumn) __asm__("FUN_08f14ab8");
    int tryBestMatch(SLwtBestMatchRequest *request) __asm__("FUN_08f14c08");

private:
    int check(int column)
    {
        int result = NotFound;
        if (search(column)) {
            result = Matched;
            if (!isUnique(0))
                result = Ambiguous;
        }
        setResult(column, result);
        return result;
    }

    CNavDataQueue *m_queue;
    CLwtCountryDetails *m_countries;
    CISLitSearchPool *m_pool;
    const CISLitColumns *m_request;
    CISLitColumns *m_columns;
    int *m_results;
    int m_hasCity;
    int m_isCityUsed;
    int m_isPostalUsed;
    int m_isStreetUsed;
    int m_isStateUsed;
    int m_isStateCityUsed;
    int m_isStateStreetUsed;
    int m_isDistrictUsed;
    int m_isNumberUsed;
};

#endif
