#ifndef CSGNAVAPPDATA_H
#define CSGNAVAPPDATA_H

#pragma interface

#include "CHBString.h"

class CHBMessageStream;

enum ENavStatus { STATUS_UNKNOWN };
enum ENavGuidanceStatus { GUIDANCE_STATUS_UNKNOWN };
enum ENavStreamStatus { STREAM_STATUS_UNKNOWN };
enum ENavDemoMode { DEMO_MODE_UNKNOWN };
enum ENavPositionStatus { POSITION_STATUS_UNKNOWN };
enum ENavRouteStatus { ROUTE_STATUS_UNKNOWN };
enum ENavSpellerStatus { SPELLER_STATUS_UNKNOWN };
enum ENavSortOrder { SORT_ORDER_UNKNOWN };
enum ENavTrailMode { TRAIL_MODE_UNKNOWN };
enum ENavTrailStatus { TRAIL_STATUS_UNKNOWN };
enum ENavMediumStatus { MEDIUM_STATUS_UNKNOWN };
enum ENavResult { RESULT_UNKNOWN };
enum ENavDataFormat { DATA_FORMAT_UNKNOWN };
enum ENavTraceStatus { TRACE_STATUS_UNKNOWN };

class CNavRoute {
public:
    CNavRoute();
    ~CNavRoute();
    CNavRoute &operator=(const CNavRoute &other) __asm__("FUN_0833f170");

private:
    int m_0[34];
};

class CNavLocation {
public:
    CNavLocation();
    ~CNavLocation();
    CNavLocation &operator=(const CNavLocation &other) __asm__("FUN_0834498c");

private:
    int m_0[8];
};

class CNavLocationInput {
public:
    CNavLocationInput();
    ~CNavLocationInput();
    CNavLocationInput &operator=(const CNavLocationInput &other) __asm__("FUN_08101e50");
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_081094f8");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_0810ab70");

private:
    int m_0[11];
};

class CNavStringList {
public:
    CNavStringList();
    ~CNavStringList();
    CNavStringList &operator=(const CNavStringList &other) __asm__("FUN_080b1208");
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_0806c720");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_0806c67c");

private:
    int m_0[4];
};

class CNavRouteInfo {
public:
    CNavRouteInfo();
    ~CNavRouteInfo() {}
    CNavRouteInfo &operator=(const CNavRouteInfo &other) __asm__("FUN_083353c8");

private:
    int m_0[4];
    CNavStringList m_entries;
};

class CNavVoiceList {
public:
    CNavVoiceList();
    ~CNavVoiceList();
    CNavVoiceList &operator=(const CNavVoiceList &other) __asm__("FUN_08345608");

private:
    int m_0[4];
};

class CNavDistanceInfo {
public:
    CNavDistanceInfo();
    CNavDistanceInfo &operator=(const CNavDistanceInfo &other) __asm__("FUN_0833574c");

private:
    int m_0[4];
};

class CNavArrivalInfo {
public:
    CNavArrivalInfo();
    CNavArrivalInfo &operator=(const CNavArrivalInfo &other) __asm__("FUN_0833a168");

private:
    int m_0[5];
};

class CNavSpellerInfo {
public:
    CNavSpellerInfo();
    ~CNavSpellerInfo();
    CNavSpellerInfo &operator=(const CNavSpellerInfo &other) __asm__("FUN_08101824");
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_08109560");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_0810a768");

private:
    int m_0[16];
};

class CHBByteStream {
public:
    CHBByteStream();
    ~CHBByteStream();
    CHBByteStream &operator=(const CHBByteStream &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CNavManeuverList {
public:
    CNavManeuverList();
    ~CNavManeuverList();
    CNavManeuverList &operator=(const CNavManeuverList &other) __asm__("FUN_08340234");

private:
    int m_0[6];
};

class CNavMessageInfo {
public:
    CNavMessageInfo();
    CNavMessageInfo &operator=(const CNavMessageInfo &other) __asm__("FUN_08339140");

private:
    int m_0[7];
};

class CNavAdditionalData {
public:
    CNavAdditionalData();
    ~CNavAdditionalData();
    CNavAdditionalData &operator=(const CNavAdditionalData &other) __asm__("FUN_08341458");

private:
    int m_0[6];
};

class CNavRouteOption {
public:
    CNavRouteOption();
    ~CNavRouteOption();
    CNavRouteOption &operator=(const CNavRouteOption &other) __asm__("FUN_0833e998");

private:
    int m_0[3];
};

class CNavPoiInfo {
public:
    CNavPoiInfo();
    CNavPoiInfo &operator=(const CNavPoiInfo &other) __asm__("FUN_08339f92");

private:
    int m_0[9];
};

class CNavLocationElements {
public:
    CNavLocationElements();
    ~CNavLocationElements();
    CNavLocationElements &operator=(const CNavLocationElements &other) __asm__("FUN_08100aec");
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_081095c8");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_08109e5c");

private:
    int m_0[95];
};

class CNavRequestLocation {
public:
    CNavRequestLocation();
    ~CNavRequestLocation();
    CNavRequestLocation &operator=(const CNavRequestLocation &other) __asm__("FUN_0833be90");

private:
    int m_0[92];
};

class CNavPosition {
public:
    CNavPosition();
    ~CNavPosition();
    CNavPosition &operator=(const CNavPosition &other) __asm__("FUN_0833c9e0");

private:
    int m_0[5];
};

class CNavMapState {
public:
    CNavMapState();
    CNavMapState &operator=(const CNavMapState &other) __asm__("FUN_0833c806");

private:
    int m_0[7];
};

class CNavCountry {
public:
    CNavCountry();
    ~CNavCountry();
    CNavCountry &operator=(const CNavCountry &other) __asm__("FUN_083391e0");

private:
    int m_0[1];
};

class CNavTextInfo {
public:
    CNavTextInfo();
    ~CNavTextInfo();
    CNavTextInfo &operator=(const CNavTextInfo &other) __asm__("FUN_083392cc");

private:
    int m_0[3];
};

class CNavTimeInfo {
public:
    CNavTimeInfo();
    CNavTimeInfo &operator=(const CNavTimeInfo &other) __asm__("FUN_08335c3c");

private:
    int m_0[4];
};

class CNavZoomInfo {
public:
    CNavZoomInfo();
    CNavZoomInfo &operator=(const CNavZoomInfo &other) __asm__("FUN_08339528");

private:
    int m_0[4];
};

class CNavConfiguration {
public:
    CNavConfiguration();
    CNavConfiguration &operator=(const CNavConfiguration &other) __asm__("FUN_083368cc");

private:
    int m_0[16];
};

class CNavValueList {
public:
    CNavValueList();
    ~CNavValueList();
    CNavValueList &operator=(const CNavValueList &other) __asm__("FUN_08101974");
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_08109ed4");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_0810a8ac");

private:
    int m_0[20];
};

class CNavSegmentId {
public:
    CNavSegmentId();
    CNavSegmentId &operator=(const CNavSegmentId &other) __asm__("FUN_08339850");

private:
    int m_0[4];
};

class CNavIntList {
public:
    CNavIntList();
    ~CNavIntList();
    CNavIntList &operator=(const CNavIntList &other) __asm__("FUN_080d6bd4");
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_080ec7f4");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_080ec98c");

private:
    int m_0[4];
};

class CNavByteList {
public:
    CNavByteList();
    ~CNavByteList();
    CNavByteList &operator=(const CNavByteList &other) __asm__("FUN_08086194");
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_0808c4d8");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_0808c5b4");

private:
    int m_0[4];
};

class CNavMemoryInfoEntries {
public:
    ~CNavMemoryInfoEntries();

private:
    int m_0[11];
};

class CNavMemoryInfo {
public:
    CNavMemoryInfo();
    ~CNavMemoryInfo() {}
    CNavMemoryInfo &operator=(const CNavMemoryInfo &other) __asm__("FUN_08335b40");

private:
    int m_0[6];
    CNavMemoryInfoEntries m_entries;
};

class CNavVersionInfo {
public:
    CNavVersionInfo();
    CNavVersionInfo &operator=(const CNavVersionInfo &other) __asm__("FUN_083393b4");

private:
    int m_0[4];
};

CHBMessageStream &operator<<(CHBMessageStream &stream, const unsigned &value) __asm__("FUN_0805edb2");
CHBMessageStream &operator>>(CHBMessageStream &stream, unsigned &value) __asm__("FUN_0805ed94");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavStatus &value) __asm__("FUN_081093ba");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavStatus &value) __asm__("FUN_0810939c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavGuidanceStatus &value) __asm__("FUN_08108e4e");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavGuidanceStatus &value) __asm__("FUN_08108e30");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavStreamStatus &value) __asm__("FUN_081093f6");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavStreamStatus &value) __asm__("FUN_081093d8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavDemoMode &value) __asm__("FUN_08108e12");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavDemoMode &value) __asm__("FUN_08108df4");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavPositionStatus &value) __asm__("FUN_0810928e");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavPositionStatus &value) __asm__("FUN_08109270");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavRouteStatus &value) __asm__("FUN_0810937e");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavRouteStatus &value) __asm__("FUN_08109360");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavRoute &value) __asm__("FUN_0833f2cc");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavRoute &value) __asm__("FUN_0833f22c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavLocation &value) __asm__("FUN_08344ab0");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavLocation &value) __asm__("FUN_08344a24");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavSpellerStatus &value) __asm__("FUN_081092ca");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavSpellerStatus &value) __asm__("FUN_081092ac");
CHBMessageStream &operator<<(CHBMessageStream &stream, const bool &value) __asm__("FUN_0805e97e");
CHBMessageStream &operator>>(CHBMessageStream &stream, bool &value) __asm__("FUN_0805e960");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavSortOrder &value) __asm__("FUN_08109306");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavSortOrder &value) __asm__("FUN_081092e8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const long &value) __asm__("FUN_0806232e");
CHBMessageStream &operator>>(CHBMessageStream &stream, long &value) __asm__("FUN_08062310");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavRouteInfo &value) __asm__("FUN_08335450");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavRouteInfo &value) __asm__("FUN_08335400");
CHBMessageStream &operator<<(CHBMessageStream &stream, const int &value) __asm__("FUN_0805e9f6");
CHBMessageStream &operator>>(CHBMessageStream &stream, int &value) __asm__("FUN_0805e9d8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CHBString &value) __asm__("FUN_08077954");
CHBMessageStream &operator>>(CHBMessageStream &stream, CHBString &value) __asm__("FUN_0807809c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavVoiceList &value) __asm__("FUN_08108dd6");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavVoiceList &value) __asm__("FUN_08108db8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavDistanceInfo &value) __asm__("FUN_08108f3e");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavDistanceInfo &value) __asm__("FUN_08108f20");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavArrivalInfo &value) __asm__("FUN_0833a208");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavArrivalInfo &value) __asm__("FUN_0833a1a8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CHBByteStream &value) __asm__("FUN_0807d92c");
CHBMessageStream &operator>>(CHBMessageStream &stream, CHBByteStream &value) __asm__("FUN_0807daf4");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavManeuverList &value) __asm__("FUN_0833fdec");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavManeuverList &value) __asm__("FUN_083400b4");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavMessageInfo &value) __asm__("FUN_08109126");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavMessageInfo &value) __asm__("FUN_08109108");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavTrailMode &value) __asm__("FUN_08109216");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavTrailMode &value) __asm__("FUN_081091f8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavTrailStatus &value) __asm__("FUN_08109252");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavTrailStatus &value) __asm__("FUN_08109234");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavAdditionalData &value) __asm__("FUN_083412bc");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavAdditionalData &value) __asm__("FUN_083415cc");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavRouteOption &value) __asm__("FUN_0833ea28");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavRouteOption &value) __asm__("FUN_0833e9f0");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavPoiInfo &value) __asm__("FUN_0833a034");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavPoiInfo &value) __asm__("FUN_08339fcc");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavRequestLocation &value) __asm__("FUN_0833b82c");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavRequestLocation &value) __asm__("FUN_0833bc50");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavPosition &value) __asm__("FUN_08109072");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavPosition &value) __asm__("FUN_08109054");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavMapState &value) __asm__("FUN_081090ae");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavMapState &value) __asm__("FUN_08109090");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavCountry &value) __asm__("FUN_08108d5e");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavCountry &value) __asm__("FUN_08108d40");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavTextInfo &value) __asm__("FUN_08108d9a");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavTextInfo &value) __asm__("FUN_08108d7c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavTimeInfo &value) __asm__("FUN_0810919e");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavTimeInfo &value) __asm__("FUN_08109180");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavZoomInfo &value) __asm__("FUN_08109162");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavZoomInfo &value) __asm__("FUN_08109144");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavMediumStatus &value) __asm__("FUN_08108f02");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavMediumStatus &value) __asm__("FUN_08108ee4");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavConfiguration &value) __asm__("FUN_0833682c");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavConfiguration &value) __asm__("FUN_0833678c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavResult &value) __asm__("FUN_08108e8a");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavResult &value) __asm__("FUN_08108e6c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const unsigned short &value) __asm__("FUN_0805e9ba");
CHBMessageStream &operator>>(CHBMessageStream &stream, unsigned short &value) __asm__("FUN_0805e99c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavSegmentId &value) __asm__("FUN_081090ea");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavSegmentId &value) __asm__("FUN_081090cc");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavDataFormat &value) __asm__("FUN_08109342");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavDataFormat &value) __asm__("FUN_08109324");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavMemoryInfo &value) __asm__("FUN_0833587c");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavMemoryInfo &value) __asm__("FUN_08335a00");
CHBMessageStream &operator<<(CHBMessageStream &stream, const ENavTraceStatus &value) __asm__("FUN_08108ec6");
CHBMessageStream &operator>>(CHBMessageStream &stream, ENavTraceStatus &value) __asm__("FUN_08108ea8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNavVersionInfo &value) __asm__("FUN_081091da");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNavVersionInfo &value) __asm__("FUN_081091bc");


class CSGNavAppData {
public:
    CSGNavAppData();
    CSGNavAppData(CHBMessageStream &stream);
    CSGNavAppData(const CSGNavAppData &other);
    ~CSGNavAppData();

    const unsigned &attribute0() const { return m_0; }
    const unsigned &attribute4() const { return m_4; }
    const unsigned &attribute8() const { return m_8; }
    const unsigned &attribute12() const { return m_12; }
    const ENavStatus &status() const { return m_status; }
    const ENavGuidanceStatus &guidanceStatus() const { return m_guidanceStatus; }
    const ENavStreamStatus &streamStatus() const { return m_streamStatus; }
    const unsigned &attribute28() const { return m_28; }
    const ENavDemoMode &demoMode() const { return m_demoMode; }
    const ENavPositionStatus &positionStatus() const { return m_positionStatus; }
    const ENavRouteStatus &routeStatus() const { return m_routeStatus; }
    const CNavRoute &route() const { return m_route; }
    const CNavLocation &location() const { return m_location; }
    const CNavLocationInput &locationInput() const { return m_locationInput; }
    const ENavSpellerStatus &spellerStatus() const { return m_spellerStatus; }
    const bool &attribute260() const { return m_260; }
    const ENavSortOrder &sortOrder() const { return m_sortOrder; }
    const long &attribute268() const { return m_268; }
    const long &attribute272() const { return m_272; }
    const CNavRouteInfo &routeInfo() const { return m_routeInfo; }
    const int &attribute308() const { return m_308; }
    const unsigned &attribute312() const { return m_312; }
    const CHBString &attribute316() const { return m_316; }
    const bool &attribute320() const { return m_320; }
    const int &attribute324() const { return m_324; }
    const CNavVoiceList &voiceList() const { return m_voiceList; }
    const CNavDistanceInfo &distanceInfo() const { return m_distanceInfo; }
    const CNavArrivalInfo &arrivalInfo() const { return m_arrivalInfo; }
    const CNavSpellerInfo &spellerInfo() const { return m_spellerInfo; }
    const CHBByteStream &byteStream() const { return m_byteStream; }
    const CHBByteStream &byteStream2() const { return m_byteStream2; }
    const CNavManeuverList &maneuverList() const { return m_maneuverList; }
    const CNavManeuverList &maneuverList2() const { return m_maneuverList2; }
    const CHBByteStream &byteStream3() const { return m_byteStream3; }
    const CNavMessageInfo &messageInfo() const { return m_messageInfo; }
    const ENavTrailMode &trailMode() const { return m_trailMode; }
    const ENavTrailStatus &trailStatus() const { return m_trailStatus; }
    const long &attribute600() const { return m_600; }
    const CNavAdditionalData &additionalData() const { return m_additionalData; }
    const int &attribute628() const { return m_628; }
    const int &attribute632() const { return m_632; }
    const CHBString &attribute636() const { return m_636; }
    const CNavRouteOption &routeOption() const { return m_routeOption; }
    const unsigned &attribute652() const { return m_652; }
    const CNavPoiInfo &poiInfo() const { return m_poiInfo; }
    const long &attribute692() const { return m_692; }
    const long &attribute696() const { return m_696; }
    const long &attribute700() const { return m_700; }
    const long &attribute704() const { return m_704; }
    const long &attribute708() const { return m_708; }
    const CNavLocationElements &locationElements() const { return m_locationElements; }
    const long &attribute1092() const { return m_1092; }
    const CNavLocationElements &locationElements2() const { return m_locationElements2; }
    const CNavLocationElements &locationElements3() const { return m_locationElements3; }
    const CNavRequestLocation &requestLocation() const { return m_requestLocation; }
    const CNavLocationElements &locationElements4() const { return m_locationElements4; }
    const CNavLocationElements &locationElements5() const { return m_locationElements5; }
    const CNavLocationElements &locationElements6() const { return m_locationElements6; }
    const CNavLocationElements &locationElements7() const { return m_locationElements7; }
    const CNavLocationElements &locationElements8() const { return m_locationElements8; }
    const CNavPosition &position() const { return m_position; }
    const CNavMapState &mapState() const { return m_mapState; }
    const CNavLocation &location2() const { return m_location2; }
    const CNavCountry &country() const { return m_country; }
    const CNavTextInfo &textInfo() const { return m_textInfo; }
    const CNavTimeInfo &timeInfo() const { return m_timeInfo; }
    const CNavZoomInfo &zoomInfo() const { return m_zoomInfo; }
    const ENavMediumStatus &mediumStatus() const { return m_mediumStatus; }
    const CNavLocationElements &locationElements9() const { return m_locationElements9; }
    const CNavConfiguration &configuration() const { return m_configuration; }
    const ENavResult &result() const { return m_result; }
    const unsigned short &attribute4704() const { return m_4704; }
    const CHBString &attribute4708() const { return m_4708; }
    const ENavResult &result2() const { return m_result2; }
    const CNavValueList &valueList() const { return m_valueList; }
    const unsigned &attribute4796() const { return m_4796; }
    const CHBString &attribute4800() const { return m_4800; }
    const unsigned short &attribute4804() const { return m_4804; }
    const ENavResult &result3() const { return m_result3; }
    const CNavStringList &stringList() const { return m_stringList; }
    const long &attribute4828() const { return m_4828; }
    const CHBString &attribute4832() const { return m_4832; }
    const CNavSegmentId &segmentId() const { return m_segmentId; }
    const ENavDataFormat &dataFormat() const { return m_dataFormat; }
    const CNavLocation &location3() const { return m_location3; }
    const unsigned &attribute4888() const { return m_4888; }
    const unsigned &attribute4892() const { return m_4892; }
    const unsigned &attribute4896() const { return m_4896; }
    const CNavIntList &intList() const { return m_intList; }
    const CHBString &attribute4916() const { return m_4916; }
    const CHBString &attribute4920() const { return m_4920; }
    const unsigned &attribute4924() const { return m_4924; }
    const CNavValueList &valueList2() const { return m_valueList2; }
    const unsigned &attribute5008() const { return m_5008; }
    const unsigned &attribute5012() const { return m_5012; }
    const int &attribute5016() const { return m_5016; }
    const CNavRoute &route2() const { return m_route2; }
    const bool &attribute5156() const { return m_5156; }
    const CNavLocation &location4() const { return m_location4; }
    const CNavByteList &byteList() const { return m_byteList; }
    const CNavMemoryInfo &memoryInfo() const { return m_memoryInfo; }
    const unsigned &attribute5276() const { return m_5276; }
    const unsigned &attribute5280() const { return m_5280; }
    const unsigned short &attribute5284() const { return m_5284; }
    const CHBByteStream &byteStream4() const { return m_byteStream4; }
    const CNavLocationElements &locationElements10() const { return m_locationElements10; }
    const CNavLocationElements &locationElements11() const { return m_locationElements11; }
    const unsigned &attribute6072() const { return m_6072; }
    const CNavStringList &stringList2() const { return m_stringList2; }
    const CHBString &attribute6092() const { return m_6092; }
    const CNavStringList &stringList3() const { return m_stringList3; }
    const CNavLocation &location5() const { return m_location5; }
    const CNavAdditionalData &additionalData2() const { return m_additionalData2; }
    const CNavLocation &location6() const { return m_location6; }
    const CNavAdditionalData &additionalData3() const { return m_additionalData3; }
    const CNavLocation &location7() const { return m_location7; }
    const CNavAdditionalData &additionalData4() const { return m_additionalData4; }
    const int &attribute6280() const { return m_6280; }
    const ENavTraceStatus &traceStatus() const { return m_traceStatus; }
    const CNavSegmentId &segmentId2() const { return m_segmentId2; }
    const CNavVersionInfo &versionInfo() const { return m_versionInfo; }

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

CHBMessageStream &operator<<(CHBMessageStream &stream, const CSGNavAppData &data) __asm__("FUN_08109f3c");
CHBMessageStream &operator>>(CHBMessageStream &stream, CSGNavAppData &data) __asm__("FUN_0810abe4");

#endif
