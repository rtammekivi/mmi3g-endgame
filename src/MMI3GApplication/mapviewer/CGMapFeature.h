#ifndef CGMAPFEATURE_H
#define CGMAPFEATURE_H

#include "CHBList.h"

struct CGMapFeatureInfo {
    CGMapFeatureInfo();
    ~CGMapFeatureInfo();
    CGMapFeatureInfo &operator=(const CGMapFeatureInfo &other) __asm__("FUN_08115058");

    const int &count() const { return m_count; }

    int m_id;
    int m_count;
    char p8[40];
};

struct CGMapRouteRange {
    CGMapRouteRange();
    ~CGMapRouteRange();
    CGMapRouteRange &operator=(const CGMapRouteRange &other) __asm__("FUN_08d65f90");
    int color() const __asm__("FUN_08d65f50");
    int state() const __asm__("FUN_08d65f70");
    int isZoomable() const __asm__("FUN_08d65f80");

    char p0[24];
    int m_userId;
    int m_first;
    int m_last;
    char p36[28];
};

struct CGMapFeature {
    CGMapFeature();
    CGMapFeature(const CGMapRouteRange &range, int type, int dayColor, int nightColor, int isZoomable);
    CGMapFeature(const CGMapFeatureInfo &info, int type, int first, int last, int isVisible);
    CGMapFeature(const CGMapFeatureInfo &info, int type, int first, int last);
    ~CGMapFeature();
    CGMapFeature &operator=(const CGMapFeature &other) __asm__("FUN_08d30880");

    char p0[112];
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

#endif
