#ifndef CGMAPFEATURE_H
#define CGMAPFEATURE_H

#include "CHBList.h"

struct CGMapRoutePath {
    int operator==(const CGMapRoutePath &other) const __asm__("FUN_08111dac");

    int m_count;
    char p4[40];
};

struct CGMapFeatureInfo {
    CGMapFeatureInfo();
    CGMapFeatureInfo(const CGMapRoutePath &path);
    ~CGMapFeatureInfo();
    CGMapFeatureInfo &operator=(const CGMapFeatureInfo &other) __asm__("FUN_08115058");

    const int &count() const { return m_path.m_count; }
    const CGMapRoutePath &path() const { return m_path; }

    int m_id;
    CGMapRoutePath m_path;
};

struct CGMapRouteCard : CGMapFeatureInfo {
    CGMapRouteCard();
    CGMapRouteCard(const CGMapFeatureInfo &info, int type, int state, int isZoomable, int dayColor, int nightColor);
    ~CGMapRouteCard();
    CGMapRouteCard &operator=(const CGMapRouteCard &other) __asm__("FUN_08d66248");
    int type() const __asm__("FUN_08d65da0");
    int color() const __asm__("FUN_08d65db0");
    int state() const __asm__("FUN_08d65dc0");
    int isZoomable() const __asm__("FUN_08d65dd0");

    int m_type;
    int m_dayColor;
    int m_nightColor;
    int m_state;
    int m_isZoomable;
};

struct CGMapRouteRange {
    CGMapRouteRange();
    CGMapRouteRange(const CGMapRouteRange &other, int state, int isZoomable, int dayColor, int nightColor);
    virtual ~CGMapRouteRange();
    CGMapRouteRange &operator=(const CGMapRouteRange &other) __asm__("FUN_08d65f90");
    int type() const __asm__("FUN_08d65f40");
    int color() const __asm__("FUN_08d65f50");
    int state() const __asm__("FUN_08d65f70");
    int isZoomable() const __asm__("FUN_08d65f80");

    char p4[20];
    int first() const { return m_first; }
    int last() const { return m_last; }

    int m_userId;
    int m_first;
    int m_last;
    char p36[28];
};

struct CGPathSection;

struct CGMapFeature {
    CGMapFeature();
    CGMapFeature(const CGMapRouteRange &range, int type, int dayColor, int nightColor, int isZoomable);
    CGMapFeature(const CGMapFeatureInfo &info, int type, int first, int last, int isVisible);
    CGMapFeature(const CGMapFeatureInfo &info, int type, int first, int last);
    ~CGMapFeature();
    CGMapFeature &operator=(const CGMapFeature &other) __asm__("FUN_08d30880");

    const void *range() const __asm__("FUN_08d30710");
    const CGPathSection *section() const __asm__("FUN_08d30722");

    int m_hasRange;
    int m_hasSection;
    char m_reserved[88];
    int m_kind;
    int m_dayColor;
    int m_nightColor;
    int m_isZoomable;
};

template <> const CGMapFeatureInfo &CHBList<CGMapFeatureInfo>::operator[](int i) const;
template <> CHBList<CGMapFeature>::CHBList();
template <> CHBList<CGMapFeature>::~CHBList();
template <> void CHBList<CGMapFeature>::append(const CGMapFeature &value);

template <> void CHBList<CGMapFeature>::reserve(int count);
template <> CHBList<CGMapFeature> &CHBList<CGMapFeature>::operator=(const CHBList<CGMapFeature> &other);
template <> CHBList<CGMapFeatureInfo>::CHBList();
template <> CHBList<CGMapFeatureInfo>::~CHBList();
template <> void CHBList<CGMapFeatureInfo>::append(const CGMapFeatureInfo &value);
template <> void CHBList<CGMapFeatureInfo>::clear();
template <> const CGMapRouteRange &CHBList<CGMapRouteRange>::operator[](int i) const;
template <> CGMapRouteRange &CHBList<CGMapRouteRange>::operator[](int i);
template <> CHBList<CGMapRouteRange>::CHBList();
template <> CHBList<CGMapRouteRange>::~CHBList();
extern template void CHBList<CGMapRouteRange>::reserve(int n);
template <> void CHBList<CGMapRouteRange>::append(const CGMapRouteRange &value);
template <> CGMapRouteCard &CHBList<CGMapRouteCard>::operator[](int i);
template <> const CGMapRouteCard &CHBList<CGMapRouteCard>::operator[](int i) const;
template <> CHBList<CGMapRouteCard>::CHBList();
template <> CHBList<CGMapRouteCard>::~CHBList();
template <> void CHBList<CGMapRouteCard>::reserve(int count);
template <> void CHBList<CGMapRouteCard>::clear();
template <> void CHBList<CGMapRouteCard>::append(const CGMapRouteCard &value);
template <> void CHBList<CGMapFeature>::clear();

#endif
