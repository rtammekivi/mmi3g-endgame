#ifndef CSGNAVAPPREQUESTDATA_H
#define CSGNAVAPPREQUESTDATA_H

#pragma interface

#include "CSGNavAppData.h"

enum ENavQueryType { QUERY_TYPE_UNKNOWN };
enum ENavListOrder { LIST_ORDER_UNKNOWN };
enum ENavRouteFilter { ROUTE_FILTER_UNKNOWN };
enum ENavTextFormat { TEXT_FORMAT_UNKNOWN };
enum ENavTransformMode { TRANSFORM_MODE_UNKNOWN };
enum ENavTripMode { TRIP_MODE_UNKNOWN };

class CNavPoint {
private:
    int m_0[2];
};

CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavQueryType &value) __asm__("FUN_0810c406");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavQueryType &value) __asm__("FUN_0810c3e8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavListOrder &value) __asm__("FUN_0810c4ba");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavListOrder &value) __asm__("FUN_0810c49c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavPoint &value) __asm__("FUN_083406c4");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavPoint &value) __asm__("FUN_08340694");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavRouteFilter &value) __asm__("FUN_0810c4f6");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavRouteFilter &value) __asm__("FUN_0810c4d8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavTextFormat &value) __asm__("FUN_0810c47e");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavTextFormat &value) __asm__("FUN_0810c460");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavTransformMode &value) __asm__("FUN_0810c3ca");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavTransformMode &value) __asm__("FUN_0810c3ac");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavTripMode &value) __asm__("FUN_0810c442");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavTripMode &value) __asm__("FUN_0810c424");

class CSGNavAppRequestData {
public:
    unsigned m_0;
    unsigned m_4;
    CHBString m_8;
    unsigned short m_12;
    unsigned short m_14;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    unsigned m_28;
    unsigned m_32;
    ENavDemoMode m_demoMode;
    CNavIntList m_intList;
    unsigned m_56;
    CHBString m_60;
    unsigned short m_64;
    unsigned short m_66;
    CHBString m_68;
    CNavIntList m_intList2;
    CNavSegmentId m_segmentId;
    ENavQueryType m_queryType;
    ENavSpellerStatus m_spellerStatus;
    ENavListOrder m_listOrder;
    bool m_116;
    CNavLocation m_location;
    CNavLocation m_location2;
    unsigned m_184;
    unsigned m_188;
    unsigned m_192;
    unsigned m_196;
    CHBString m_200;
    long m_204;
    CNavRoute m_route;
    CNavLocation m_location3;
    bool m_376;
    int m_380;
    int m_384;
    int m_388;
    bool m_392;
    bool m_393;
    int m_396;
    long m_400;
    CNavRequestLocation m_requestLocation;
    CNavRequestLocation m_requestLocation2;
    int m_1140;
    unsigned m_1144;
    unsigned short m_1148;
    long m_1152;
    bool m_1156;
    CHBString m_1160;
    CNavRouteOption m_routeOption;
    CNavRequestLocation m_requestLocation3;
    long m_1544;
    long m_1548;
    long m_1552;
    long m_1556;
    long m_1560;
    CNavPoint m_point;
    CNavPoint m_point2;
    CNavPoint m_point3;
    CNavPoint m_point4;
    CNavRoute m_route2;
    CNavRequestLocation m_requestLocation4;
    long m_2100;
    long m_2104;
    ENavRouteFilter m_routeFilter;
    unsigned m_2112;
    CHBString m_2116;
    CHBString m_2120;
    CHBString m_2124;
    CHBString m_2128;
    CNavStringList m_stringList;
    CHBString m_2148;
    CHBString m_2152;
    CHBString m_2156;
    unsigned m_2160;
    ENavTextFormat m_textFormat;
    ENavTransformMode m_transformMode;
    CNavSegmentId m_segmentId2;
    int m_2188;
    int m_2192;
    unsigned short m_2196;
    CHBByteStream m_byteStream;
    ENavTripMode m_tripMode;
    ENavMediumStatus m_mediumStatus;
    int m_2232;
    int m_2236;
};

CHBMessageStream &operator<<(CHBMessageStream &stream, const CSGNavAppRequestData &data) __asm__("FUN_0810c8c4");
CHBMessageStream &operator>>(CHBMessageStream &stream, CSGNavAppRequestData &data) __asm__("FUN_0810cda8");

#endif
