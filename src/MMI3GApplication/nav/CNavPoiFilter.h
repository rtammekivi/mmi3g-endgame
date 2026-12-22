#ifndef CNAVPOIFILTER_H
#define CNAVPOIFILTER_H

#pragma interface
#include "CHBList.h"
#include "CNavLocation.h"

template <> CHBList<long>::CHBList();
template <> CHBList<long>::~CHBList();
template <> void CHBList<long>::append(const long &value) __asm__("FUN_0806dfe8");
template <> void CHBList<long>::resize(int n, const long &fill) __asm__("FUN_0806de7c");
template <> CHBList<long> &CHBList<long>::operator=(const CHBList<long> &other) __asm__("FUN_0832d5f8");
template <> void CHBList<int>::append(const int &value) __asm__("FUN_08599174");
template <> void CHBList<int>::resize(int n, const int &fill) __asm__("FUN_08599008");

class CNavCriterionList : public CHBList<long> {
public:
    CNavCriterionList(long first, long second, long third, long fourth, long fifth, long sixth, long seventh, long eighth,
                      long ninth, long tenth);
};

class CNavPoiArea {
public:
    CNavPoiArea(int type);

    int m_type;
    CNavLocation m_location;
};

enum { NAV_POI_RADIUS = 1, NAV_POI_MAXIMUM = 2, NAV_POI_CORRIDOR = 3, NAV_POI_RESULT_CRITERION = 4 };

class CNavPoiOption {
public:
    CNavPoiOption();
    virtual ~CNavPoiOption();
    int getType() const { return m_type; }
    int getValue() const { return m_value; }

private:
    int m_type;
    int m_value;
};

class CNavPoiFilterOption : public CNavPoiOption {
public:
    CNavPoiFilterOption(const CNavPoiOption &option);
    virtual ~CNavPoiFilterOption();
};

struct CNavPoiCriterion {
    int operator()(int criterion) __asm__("FUN_085974a0");
};

struct CNavPoiRadius {
    CNavPoiOption operator()(int radius) __asm__("FUN_08597760");
};

struct CNavPoiCorridor {
    CNavPoiOption operator()(int width) __asm__("FUN_0859778c");
};

struct CNavPoiResultCriterion {
    CNavPoiOption operator()(int criterion) __asm__("FUN_085974b0");
};

class CNavPoiFilterBase {
public:
    CNavPoiFilterBase();
    virtual ~CNavPoiFilterBase();

protected:
    CHBList<long> m_criteria;
    int m_area;
    int m_radius;
    int m_maximum;
    CHBList<int> m_resultCriteria;
    int m_corridor;
    CNavLocation m_location;
};

class CNavPoiFilter : public CNavPoiFilterBase {
public:
    CNavPoiFilter(const CHBList<long> &criteria, const CNavPoiArea &area, const CNavPoiOption &first,
                  const CNavPoiOption &second = CNavPoiOption(), const CNavPoiOption &third = CNavPoiOption(),
                  const CNavPoiOption &fourth = CNavPoiOption(), const CNavPoiOption &fifth = CNavPoiOption(),
                  const CNavPoiOption &sixth = CNavPoiOption(), const CNavPoiOption &seventh = CNavPoiOption());
    virtual ~CNavPoiFilter();
};

#endif
