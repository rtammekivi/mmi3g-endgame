#ifndef CLWTTRYBESTMATCHPLUS_H
#define CLWTTRYBESTMATCHPLUS_H

#pragma interface

#include "CLwtBestMatchInstance.h"
#include "CLwtJobBase.h"
#include "CLwtNameList.h"

class CLocationDescription;

class CAbbreviationList {
public:
    CAbbreviationList(void *configuration);
    ~CAbbreviationList();
    int load(const char *country) __asm__("FUN_09384fa8");

private:
    char m_data[9560];
};

class CInputExpander {
public:
    CInputExpander();
    ~CInputExpander();
    int setAbbreviations(CAbbreviationList *abbreviations) __asm__("FUN_093850fc");
    void clear() __asm__("FUN_09385148");
    unsigned getAmount() __asm__("FUN_09385164");
    void disable() __asm__("FUN_08f1011c");
    unsigned expand(const char *text) __asm__("FUN_093855e0");
    const char *getText(unsigned index) __asm__("FUN_09385178");

private:
    char m_data[1044];
};

class CLevenshteinMatcher {
public:
    CLevenshteinMatcher(char wordSeparator, char separator, int editCost, int insertionCost, int isUtf8, int deletionCost, int swapCost, int umlautCost, int caseCost, int isPrefix);
    ~CLevenshteinMatcher();
    void reset() __asm__("FUN_09385ac6");
    unsigned getDistance(const char *name, const char *text, const char *nextText, int index, unsigned maximum) __asm__("FUN_09385f20");

    int m_values[2894];
    char m_isExact;
    char m_separator;
    unsigned m_editCost;
    unsigned m_insertionCost;
    int m_11588[6];
    int m_isPrefix;
};

class CLwtTryBestMatchPlus : public CLwtJobBase {
public:
    enum { ListAmount = 2, ResultAmount = 20, PageSize = 10, TextSize = 120 };
    enum { ColumnCountry = 1, ColumnCity = 2, ColumnPostalCode = 3, ColumnRefinement = 5, ColumnCountryCode = 8, ColumnDialCode = 10, ColumnStreet = 24, ColumnStreetRefinement = 25, ColumnHouseNumber = 27 };

    CLwtTryBestMatchPlus();
    virtual ~CLwtTryBestMatchPlus();
    virtual int openDatabase() __asm__("FUN_08f114ac");
    virtual void closeDatabase() __asm__("FUN_08f11554");
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f1375c");

    int isUtf8Interface() __asm__("FUN_08f102f4");
    int isUtf8Database() __asm__("FUN_08f10310");
    int isList(const char *text) __asm__("FUN_08f10d40");
    int getRangeDistance(unsigned number, const char *range, unsigned *nearest) __asm__("FUN_08f10d8c");
    int resolveHouseNumber(int isNearest) __asm__("FUN_08f10e18");
    void splitCountryCode(char *text, char **country, char **name) __asm__("FUN_08f11064");
    void splitHouseNumber(CISLitColumns *columns) __asm__("FUN_08f11150");
    void normalizeDialCode(char *text) __asm__("FUN_08f11324");
    void convertText(char *target, const char *source, int size) __asm__("FUN_08f11380");
    void getCountryFromCarPosition(char *country) __asm__("FUN_08f115d0");
    void normalizeRequest(const CISLitColumns *columns) __asm__("FUN_08f116b4");
    int fillRankingListCountries(CLwtRankingList<int> &ranking, const char *name, unsigned maximum) __asm__("FUN_08f103f8");
    int findCountry() __asm__("FUN_08f12cfc");
    int findPostalCode() __asm__("FUN_08f10954");
    int findStreet() __asm__("FUN_08f12054");
    int findCity() __asm__("FUN_08f128a4");
    int fillRankingListCities(const char *name, unsigned cost, unsigned maximum, SLwtRankedLocation location) __asm__("FUN_08f11878");
    int goToItem(int index) __asm__("FUN_08f11cd8");
    void createRanking() __asm__("FUN_08f12f8c");
    void describeLocation(CISLitColumns *columns, void *result, CLocationDescription *description) __asm__("FUN_08f1348c");
    void swapRankings() __asm__("FUN_08f1082c");

private:
    int m_countryTicks;
    int m_postalTicks;
    int m_cityTicks;
    int m_streetTicks;
    int m_startTicks;
    int m_totalTicks;
    int m_isUtf8Interface;
    int m_isUtf8Database;
    CLwtBestMatchInstancePool m_instances;
    CLwtBestMatchInstance *m_instance;
    CLwtTBMRankingList *m_ranking;
    CLwtTBMRankingList *m_nextRanking;
    CLevenshteinMatcher *m_matcher;
    SLwtNameResult m_results[ListAmount][ResultAmount];
    CAbbreviationList *m_abbreviations;
    CInputExpander *m_expander;
};

#endif
