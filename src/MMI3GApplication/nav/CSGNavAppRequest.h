#ifndef CSGNAVAPPREQUEST_H
#define CSGNAVAPPREQUEST_H

#pragma interface

#include "CHBString.h"
#include "CNavLocation.h"
#include "CNavRoute.h"

struct CNavAppSegment {
    CNavAppSegment &operator=(const CNavAppSegment &other) __asm__("FUN_08339850");

    int m_0[4];
};

struct CNavAppSegmentRange {
    int m_first;
    int m_last;
};

struct CNavAppCoordinate {
    CNavAppCoordinate &operator=(const CNavAppCoordinate &other) __asm__("FUN_08340678");

    int m_longitude;
    int m_latitude;
};

class CNavAppStringList {
public:
    CNavAppStringList &operator=(const CNavAppStringList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CNavAppValueList {
public:
    CNavAppValueList &operator=(const CNavAppValueList &other) __asm__("FUN_0833be90");

private:
    int m_0[92];
};

struct CNavAppStringQuery {
    int m_0;
    int m_4;
    int m_8;
    CHBString m_text;
    int m_16;
};

struct CNavAppTrip {
    int m_0;
    int m_4;
    int m_8;
};

class CSGNavAppRequestData {
public:
    void setCode(const unsigned short &code) { m_code = code; }
    void setSubCode(const short &subCode) { m_subCode = subCode; }
    void setPersistent(const unsigned char &isPersistent) { m_isPersistent = isPersistent; }
    void setResumed(const unsigned char &isResumed) { m_isResumed = isResumed; }
    void setSegmentCount(const unsigned short &count) { m_segmentCount = count; }
    void setFirst(const int &first) { m_segmentRange.m_first = first; }
    void setLast(const int &last) { m_segmentRange.m_last = last; }
    void setCountRoutes(const short &count) { m_countRoutes = count; }

    int m_0[2];
    CHBString m_8;
    unsigned short m_code;
    short m_subCode;
    CHBString m_codeText;
    int m_20[22];
    int m_mode;
    int m_modeValue;
    unsigned char m_isPersistent;
    CNavLocation m_origin;
    CNavLocation m_location;
    int m_queryType;
    CNavAppStringQuery m_query;
    CNavRoute m_route;
    CNavLocation m_destination;
    unsigned char m_isResumed;
    int m_380[6];
    CNavAppValueList m_input;
    CNavAppValueList m_filter;
    int m_index;
    int m_routeIndex;
    short m_countRoutes;
    int m_1152[100];
    CNavAppTrip m_trip;
    CNavAppCoordinate m_corners[4];
    int m_1596[34];
    CNavAppValueList m_values;
    int m_2100;
    int m_2104;
    int m_2108;
    int m_2112;
    CHBString m_firstText;
    CHBString m_secondText;
    CHBString m_speakableText;
    int m_2128;
    CNavAppStringList m_names;
    CHBString m_namesText[3];
    int m_locationType;
    int m_locationValue;
    int m_2168;
    CNavAppSegment m_segment;
    CNavAppSegmentRange m_segmentRange;
    unsigned short m_segmentCount;
    int m_2200[6];
    int m_segmentMode;
    int m_2228[3];
};

class CSGNavAppRequest {
public:
    int m_0[13];
    int m_id;
    CSGNavAppRequestData m_data;
};

#endif
