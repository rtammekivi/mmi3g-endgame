#ifndef CSGNAVAPPPROXY_H
#define CSGNAVAPPPROXY_H

#pragma interface

#include "CHBProxy.h"
#include "CSGNavAppData.h"

class CHBClient {
public:
    CHBClient(int owner, int address, int id, const void *version, int *requests, int *responses);
    virtual ~CHBClient();

protected:
    void disconnect() __asm__("FUN_080933dc");
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned responseId, unsigned id, unsigned type, int sequence) __asm__("FUN_08093a20");

    int m_4[8];
    CInterfaceVersion m_version;
    char m_42[58];
};

class CSGNavAppMessage : public CHBProxyMessage {
public:
    const CSGNavAppData &data() const { return m_data; }

private:
    CSGNavAppData m_data;
};

class CSGNavAppProxy : public CHBClient {
public:
    CSGNavAppProxy(int owner, int address);
    virtual ~CSGNavAppProxy();
    void operator delete(void *object) __asm__("FUN_0807e414");
    void handleMessage(const CSGNavAppMessage &message) __asm__("FUN_08107a44");

private:
    friend class CSGNavClientBase;

    unsigned m_0;
    unsigned m_4;
    unsigned m_8;
    unsigned m_12;
    ENavStatus m_status;
    ENavGuidanceStatus m_guidanceStatus;
    ENavStreamStatus m_streamStatus;
    unsigned m_28;
    ENavDemoMode m_demoMode;
    ENavPositionStatus m_positionStatus;
    ENavRouteStatus m_routeStatus;
    CNavRoute m_route;
    CNavLocation m_location;
    CNavLocationInput m_locationInput;
    ENavSpellerStatus m_spellerStatus;
    bool m_260;
    ENavSortOrder m_sortOrder;
    long m_268;
    long m_272;
    CNavRouteInfo m_routeInfo;
    int m_308;
    unsigned m_312;
    CHBString m_316;
    bool m_320;
    int m_324;
    CNavVoiceList m_voiceList;
    CNavDistanceInfo m_distanceInfo;
    CNavArrivalInfo m_arrivalInfo;
    CNavSpellerInfo m_spellerInfo;
    CHBByteStream m_byteStream;
    CHBByteStream m_byteStream2;
    CNavManeuverList m_maneuverList;
    CNavManeuverList m_maneuverList2;
    CHBByteStream m_byteStream3;
    CNavMessageInfo m_messageInfo;
    ENavTrailMode m_trailMode;
    ENavTrailStatus m_trailStatus;
    long m_600;
    CNavAdditionalData m_additionalData;
    int m_628;
    int m_632;
    CHBString m_636;
    CNavRouteOption m_routeOption;
    unsigned m_652;
    CNavPoiInfo m_poiInfo;
    long m_692;
    long m_696;
    long m_700;
    long m_704;
    long m_708;
    CNavLocationElements m_locationElements;
    long m_1092;
    CNavLocationElements m_locationElements2;
    CNavLocationElements m_locationElements3;
    CNavRequestLocation m_requestLocation;
    CNavLocationElements m_locationElements4;
    CNavLocationElements m_locationElements5;
    CNavLocationElements m_locationElements6;
    CNavLocationElements m_locationElements7;
    CNavLocationElements m_locationElements8;
    CNavPosition m_position;
    CNavMapState m_mapState;
    CNavLocation m_location2;
    CNavCountry m_country;
    CNavTextInfo m_textInfo;
    CNavTimeInfo m_timeInfo;
    CNavZoomInfo m_zoomInfo;
    ENavMediumStatus m_mediumStatus;
    CNavLocationElements m_locationElements9;
    CNavConfiguration m_configuration;
    int m_requestStates[70];
    int m_responseStates[51];
    ENavResult m_result;
    unsigned short m_4704;
    CHBString m_4708;
    ENavResult m_result2;
    CNavValueList m_valueList;
    unsigned m_4796;
    CHBString m_4800;
    unsigned short m_4804;
    ENavResult m_result3;
    CNavStringList m_stringList;
    long m_4828;
    CHBString m_4832;
    CNavSegmentId m_segmentId;
    ENavDataFormat m_dataFormat;
    CNavLocation m_location3;
    unsigned m_4888;
    unsigned m_4892;
    unsigned m_4896;
    CNavIntList m_intList;
    CHBString m_4916;
    CHBString m_4920;
    unsigned m_4924;
    CNavValueList m_valueList2;
    unsigned m_5008;
    unsigned m_5012;
    int m_5016;
    CNavRoute m_route2;
    bool m_5156;
    CNavLocation m_location4;
    CNavByteList m_byteList;
    CNavMemoryInfo m_memoryInfo;
    unsigned m_5276;
    unsigned m_5280;
    unsigned short m_5284;
    CHBByteStream m_byteStream4;
    CNavLocationElements m_locationElements10;
    CNavLocationElements m_locationElements11;
    unsigned m_6072;
    CNavStringList m_stringList2;
    CHBString m_6092;
    CNavStringList m_stringList3;
    CNavLocation m_location5;
    CNavAdditionalData m_additionalData2;
    CNavLocation m_location6;
    CNavAdditionalData m_additionalData3;
    CNavLocation m_location7;
    CNavAdditionalData m_additionalData4;
    int m_6280;
    ENavTraceStatus m_traceStatus;
    CNavSegmentId m_segmentId2;
    CNavVersionInfo m_versionInfo;
};

#endif
