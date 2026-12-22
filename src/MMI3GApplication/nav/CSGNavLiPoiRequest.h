#ifndef CSGNAVLIPOIREQUEST_H
#define CSGNAVLIPOIREQUEST_H

#pragma interface
#include "CSGNavProxies.h"

struct SSGNavLiPoiParameters {
    char m_pad0[16];
    CNavLocationDetails m_details;
    CHBString m_title;
    int m_entryId;
    CNavSpeakableList m_texts;
    CNavRoute m_route;
    char m_pad376[152];
    CNavLocation m_location;
    char m_pad560[20];
    int m_mapMode;
    int m_mapType;
    bool m_mapActive;
    int m_viewMode;
    int m_viewX;
    int m_viewY;
    int m_viewWidth;
    int m_viewHeight;
    int m_viewScale;
    int m_viewFlags;
    char m_pad620[68];
    CHBString m_start;
    int m_first;
    int m_count;
    int m_index;
    CHBString m_input;
    int m_criterion;
    int m_locationMode;
    int m_locationFlags;
    int m_inputMode;
    int m_inputType;
    CHBString m_inputText;
    int m_inputCriterion;
    int m_inputCount;
    int m_inputOffset;
    int m_inputFlags;
    int m_inputRange;
    int m_rangeFlags;
    char m_pad756[4];
    int m_referenceType;
    CNavPoiReference m_reference;
    CNavLocation m_filter;
    int m_minimum;
    int m_maximum;
    int m_radiusFlags;
    int m_distance;
    CNavLocation m_routeFilter;
    char m_pad852[24];
    int m_flags;
    char m_pad880[128];
    int m_vicinityActive;
    int m_vicinityCycle;
    int m_vicinityDistance;
    int m_vicinityFlags;
};

class CSGNavLiPoiRequest {
public:
    SSGNavLiPoiParameters &parameters() { return m_parameters; }

private:
    char m_pad0[52];

public:
    int m_id;

private:
    SSGNavLiPoiParameters m_parameters;
};

#endif
