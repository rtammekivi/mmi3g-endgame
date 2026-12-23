#ifndef CLWTPOISEARCHFILTER_H
#define CLWTPOISEARCHFILTER_H

#pragma interface

#include "CLwtPoiSearchResult.h"
#include "CLwtPoiSearchResultBase.h"

struct CLwtFilterRange {
    CLwtFilterRange();
    CLwtFilterRange(unsigned short first, unsigned short last);

    unsigned short m_first;
    unsigned short m_last;
};

struct CLwtPoiAttribute {
    short m_criterion;
    short m_value;
};

class CLwtPoiAttributes {
public:
    enum { Capacity = 96 };

    CLwtPoiAttributes();

    CLwtPoiAttribute m_attributes[Capacity];
};

class CLwtPoiFilter {
public:
    enum { Unchanged = 0, Refined = 1, Widened = 2, Different = 3 };

    CLwtPoiFilter();
    virtual ~CLwtPoiFilter();
    virtual int isMatching(const CLwtPoiResultEntry &entry) = 0;
    virtual int compare(const SLwtPoiRequest &request, const CLwtFilterRange &range) = 0;
    virtual int set(const SLwtPoiRequest &request, const CLwtFilterRange &range) = 0;

    int getChange() const __asm__("FUN_08f2d026");

protected:
    int m_change;
};

class CLwtPoiNameFilter : public CLwtPoiFilter {
public:
    enum { TextSize = 128 };

    CLwtPoiNameFilter(const char *name = 0);
    virtual ~CLwtPoiNameFilter();
    virtual int isMatching(const CLwtPoiResultEntry &entry);
    virtual int compare(const SLwtPoiRequest &request, const CLwtFilterRange &range) __asm__("FUN_08f2d80c");
    virtual int set(const SLwtPoiRequest &request, const CLwtFilterRange &range) __asm__("FUN_08f2d888");

private:
    char m_name[TextSize];
};

class CLwtMultiCriterionFilter : public CLwtPoiFilter {
public:
    enum { ValueAmount = 16, CriterionType = 13 };

    CLwtMultiCriterionFilter();
    virtual ~CLwtMultiCriterionFilter();
    virtual int isMatching(const CLwtPoiResultEntry &entry) __asm__("FUN_08f2d4c0");
    virtual int compare(const SLwtPoiRequest &request, const CLwtFilterRange &range) __asm__("FUN_08f2d5ac");
    virtual int set(const SLwtPoiRequest &request, const CLwtFilterRange &range) __asm__("FUN_08f2d66c");

private:
    unsigned getAmount() const { return m_amount; }

    int m_criterion;
    int m_values[ValueAmount];
    unsigned short m_amount;
};

class CLwtPoiSearchFilterManager {
public:
    enum { FilterAmount = 32, CriterionAmount = 31 };

    CLwtPoiSearchFilterManager();
    ~CLwtPoiSearchFilterManager();
    int compare(const SLwtPoiRequest &request) __asm__("FUN_08f2d11c");
    int buildFilters(const SLwtPoiRequest &request) __asm__("FUN_08f2d21c");
    int isMatching(const CLwtPoiResultEntry &entry, int isRefining) __asm__("FUN_08f2d334");
    void attach(CISLitDatabaseIterator *iterator) __asm__("FUN_08f2d3ac");

private:
    unsigned getAmount() const { return m_filterAmount; }

    CLwtPoiFilter *m_filters[FilterAmount];
    unsigned short m_filterAmount;
    CLwtPoiNameFilter m_nameFilter;
    CLwtMultiCriterionFilter m_criteria[CriterionAmount];
    unsigned short m_criterionAmount;
    unsigned short m_requestAmount;
    CLwtPoiAttributes m_attributes;
};

#endif
