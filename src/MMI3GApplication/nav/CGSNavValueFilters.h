#ifndef CGSNAVVALUEFILTERS_H
#define CGSNAVVALUEFILTERS_H

#pragma interface
#include "CGSNavLocationFilters.h"
#include "CSGNavProxies.h"

class CGSNavCriterionOrder {
public:
    const int &at(int index) const __asm__("FUN_08073230");
    int count() const { return m_count; }

private:
    int m_count;
};

class CGSNavCriterionPriority {
public:
    CGSNavCriterionPriority(const int &criterion, const int &priority);
    ~CGSNavCriterionPriority();

    int m_criterion;
    int m_priority;
};

class CGSNavCriterionPriorities {
public:
    CGSNavCriterionPriorities();
    ~CGSNavCriterionPriorities();
    void append(const CGSNavCriterionPriority &priority) __asm__("FUN_0855f4ec");
    CGSNavCriterionPriority &at(int index) __asm__("FUN_081213bc");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[4];
};

class CGSNavSingleTownFilter {
public:
    void filter(CNavValueListPage &values) __asm__("FUN_08dbce88");
};

class CGSNavPoiPositionConverter {
public:
    void convert(CNavLocation &location) __asm__("FUN_08dbcf28");
};

class CGSNavStreetFirstValueFilter {
public:
    void filter(CNavValueListPage &values) __asm__("FUN_08dbd120");
};

class CGSNavTownFirstValueFilter {
public:
    void filter(CNavValueListPage &values) __asm__("FUN_08dbd1e4");
};

class CGSNavPhonemeFirstValueFilter {
public:
    void filter(CNavValueListPage &values) __asm__("FUN_08dbd2a8");
};

class CGSNavDefaultValueFilter {
public:
    void filter(CNavValueListPage &values) __asm__("FUN_08dbd38c");
};

class CGSNavPoiFirstValueFilter {
public:
    void filter(CNavValueListPage &values) __asm__("FUN_08dbd484");
};

class CGSNavPriorityValueFilter {
public:
    void filter(CNavValueListPage &values, const CGSNavCriterionOrder &order) __asm__("FUN_08dbdbd8");
};

class CGSNavStreetFirstTown : public CNavLocation {
public:
    CGSNavStreetFirstTown(const CNavLocation &location);
};

class CGSNavStreetFirstStreet : public CNavLocation {
public:
    CGSNavStreetFirstStreet(const CNavLocation &location);
};

class CGSNavStreetFirstHouseNumber : public CNavLocation {
public:
    CGSNavStreetFirstHouseNumber(const CNavLocation &location);
};

class CGSNavTownFirstTown : public CNavLocation {
public:
    CGSNavTownFirstTown(const CNavLocation &location);
};

class CGSNavTownFirstStreet : public CNavLocation {
public:
    CGSNavTownFirstStreet(const CNavLocation &location);
};

class CGSNavTownFirstHouseNumber : public CNavLocation {
public:
    CGSNavTownFirstHouseNumber(const CNavLocation &location);
};

class CGSNavStreetFirstLocationFilter {
public:
    void filter(CNavLocation *location, int criterion) __asm__("FUN_08dbb660");
};

class CGSNavTownFirstLocationFilter {
public:
    void filter(CNavLocation *location, int criterion) __asm__("FUN_08dbb7e0");
};

#endif
