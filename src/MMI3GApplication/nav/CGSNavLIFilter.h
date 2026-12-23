#ifndef CGSNAVLIFILTER_H
#define CGSNAVLIFILTER_H

#pragma interface
#include "CGSNavCtrl.h"
#include "CGSNavLocationFilters.h"

class CGSNavLocationEntries : public CNavLocation {
public:
    CGSNavLocationEntries(const CNavLocationEntryList &entries);
    CNavLocationEntry &at(int index) __asm__("FUN_0811e798");
    int count() const { return *(const int *)this; }
};

class CGSNavLocationText : public CNavLocationEntry {
public:
    CGSNavLocationText(int criterion, const CHBString &text);
};

class CGSNavCriterionList {
public:
    const int &at(int index) const __asm__("FUN_08dc52b8");
    int count() const { return m_count; }

private:
    int m_count;
};

class CGSNavTownPartLocation : public CNavLocation {
public:
    CGSNavTownPartLocation(const CNavLocation &location);
};

class CGSNavHouseNumberPartLocation : public CNavLocation {
public:
    CGSNavHouseNumberPartLocation(const CNavLocation &location);
};

class CGSNavStreetPartLocation : public CNavLocation {
public:
    CGSNavStreetPartLocation(const CNavLocation &location);
};

class CGSNavCrossingPartLocation : public CNavLocation {
public:
    CGSNavCrossingPartLocation(const CNavLocation &location);
};

class CGSNavFilterObserver {
public:
    virtual void onLocationFiltered(const CNavLocation &location, int criterion);
};

class CGSNavLIFilterData {
public:
    CGSNavLIFilterData();
    ~CGSNavLIFilterData();

protected:
    CGSNavLocationAttribute m_filtered;
    int m_8[3];
    CGSNavFlagAttribute m_isLocationSet;
    CGSNavLocationReference m_location;
    int m_32;
};

class CGSNavLIFilter : public CGSNavLIFilterData {
public:
    CGSNavLIFilter();
    ~CGSNavLIFilter();
    void filter(const CNavLocation *location, int criterion) __asm__("FUN_08dc50e4");
    void remove(int criterion) __asm__("FUN_08dc5364");
    void build(const CGSNavCriterionList &criteria, const CHBString &radius, const CHBString &limit, CNavLocation &result) __asm__("FUN_08dc549c");
    int setRadius(const CHBString &radius) __asm__("FUN_08dc5720");
    int setLimit(const CHBString &limit) __asm__("FUN_08dc593c");
    void set(const int &criterion, const CHBString &value) __asm__("FUN_08dc5ac0");

private:
    CNavLocation m_result;
    CGSNavFilterObserver *m_observer;
};

#endif
