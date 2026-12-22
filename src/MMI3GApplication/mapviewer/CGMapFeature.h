#ifndef CGMAPFEATURE_H
#define CGMAPFEATURE_H

#include "CHBList.h"

struct CGMapFeatureInfo {
    char p0[48];
};

struct CGMapFeature {
    CGMapFeature(const CGMapFeatureInfo &info, int type, int first, int last, int isVisible);
    CGMapFeature(const CGMapFeatureInfo &info, int type, int first, int last);
    ~CGMapFeature();

    char p0[112];
};

template <> const CGMapFeatureInfo &CHBList<CGMapFeatureInfo>::operator[](int i) const;
template <> CHBList<CGMapFeature>::CHBList();
template <> CHBList<CGMapFeature>::~CHBList();
template <> void CHBList<CGMapFeature>::append(const CGMapFeature &value);

#endif
