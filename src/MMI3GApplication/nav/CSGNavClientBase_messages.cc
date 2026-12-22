/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSGNavAppProxy.h"

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CSGNavClientBase[] __asm__("s_093e854c");

enum { VALID = 2 };

enum ENavAttributeState { NAV_ATTRIBUTE_STATE_MAX = 0x7fffffff };

struct CHBClientEvent {
    int m_0[6];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
};

class CSGNavClientBase {
public:
    virtual ~CSGNavClientBase();
    virtual void onMessage(const CHBClientEvent &event) __asm__("FUN_080fc93c");
    virtual void onAttribute0(const unsigned &value, const ENavAttributeState &state);
    virtual void onAttribute4(const unsigned &value, const ENavAttributeState &state);
    virtual void onAttribute8(const unsigned &value, const ENavAttributeState &state);
    virtual void onAttribute12(const unsigned &value, const ENavAttributeState &state);
    virtual void onStatus(const ENavStatus &value, const ENavAttributeState &state);
    virtual void onGuidanceStatus(const ENavGuidanceStatus &value, const ENavAttributeState &state);
    virtual void onStreamStatus(const ENavStreamStatus &value, const ENavAttributeState &state);
    virtual void onAttribute28(const unsigned &value, const ENavAttributeState &state);
    virtual void onDemoMode(const ENavDemoMode &value, const ENavAttributeState &state);
    virtual void onPositionStatus(const ENavPositionStatus &value, const ENavAttributeState &state);
    virtual void onRouteStatus(const ENavRouteStatus &value, const ENavAttributeState &state);
    virtual void onRoute(const CNavRoute &value, const ENavAttributeState &state);
    virtual void onLocation(const CNavLocation &value, const ENavAttributeState &state);
    virtual void onLocationInput(const CNavLocationInput &value, const ENavAttributeState &state);
    virtual void onSpellerStatus(const ENavSpellerStatus &value, const ENavAttributeState &state);
    virtual void onAttribute260(const bool &value, const ENavAttributeState &state);
    virtual void onSortOrder(const ENavSortOrder &value, const ENavAttributeState &state);
    virtual void onAttribute268(const long &value, const ENavAttributeState &state);
    virtual void onAttribute272(const long &value, const ENavAttributeState &state);
    virtual void onRouteInfo(const CNavRouteInfo &value, const ENavAttributeState &state);
    virtual void onAttribute308(const int &value, const ENavAttributeState &state);
    virtual void onAttribute312(const unsigned &value, const ENavAttributeState &state);
    virtual void onAttribute316(const CHBString &value, const ENavAttributeState &state);
    virtual void onAttribute320(const bool &value, const ENavAttributeState &state);
    virtual void onAttribute324(const int &value, const ENavAttributeState &state);
    virtual void onVoiceList(const CNavVoiceList &value, const ENavAttributeState &state);
    virtual void onDistanceInfo(const CNavDistanceInfo &value, const ENavAttributeState &state);
    virtual void onArrivalInfo(const CNavArrivalInfo &value, const ENavAttributeState &state);
    virtual void onSpellerInfo(const CNavSpellerInfo &value, const ENavAttributeState &state);
    virtual void onByteStream(const CHBByteStream &value, const ENavAttributeState &state);
    virtual void onByteStream2(const CHBByteStream &value, const ENavAttributeState &state);
    virtual void onManeuverList(const CNavManeuverList &value, const ENavAttributeState &state);
    virtual void onManeuverList2(const CNavManeuverList &value, const ENavAttributeState &state);
    virtual void onByteStream3(const CHBByteStream &value, const ENavAttributeState &state);
    virtual void onMessageInfo(const CNavMessageInfo &value, const ENavAttributeState &state);
    virtual void onTrailMode(const ENavTrailMode &value, const ENavAttributeState &state);
    virtual void onTrailStatus(const ENavTrailStatus &value, const ENavAttributeState &state);
    virtual void onAttribute600(const long &value, const ENavAttributeState &state);
    virtual void onAdditionalData(const CNavAdditionalData &value, const ENavAttributeState &state);
    virtual void onAttribute628(const int &value, const ENavAttributeState &state);
    virtual void onAttribute632(const int &value, const ENavAttributeState &state);
    virtual void onAttribute636(const CHBString &value, const ENavAttributeState &state);
    virtual void onRouteOption(const CNavRouteOption &value, const ENavAttributeState &state);
    virtual void onAttribute652(const unsigned &value, const ENavAttributeState &state);
    virtual void onPoiInfo(const CNavPoiInfo &value, const ENavAttributeState &state);
    virtual void onAttribute692(const long &value, const ENavAttributeState &state);
    virtual void onAttribute696(const long &value, const ENavAttributeState &state);
    virtual void onAttribute700(const long &value, const ENavAttributeState &state);
    virtual void onAttribute704(const long &value, const ENavAttributeState &state);
    virtual void onAttribute708(const long &value, const ENavAttributeState &state);
    virtual void onLocationElements(const CNavLocationElements &value, const ENavAttributeState &state);
    virtual void onAttribute1092(const long &value, const ENavAttributeState &state);
    virtual void onLocationElements2(const CNavLocationElements &value, const ENavAttributeState &state);
    virtual void onLocationElements3(const CNavLocationElements &value, const ENavAttributeState &state);
    virtual void onRequestLocation(const CNavRequestLocation &value, const ENavAttributeState &state);
    virtual void onLocationElements4(const CNavLocationElements &value, const ENavAttributeState &state);
    virtual void onLocationElements5(const CNavLocationElements &value, const ENavAttributeState &state);
    virtual void onLocationElements6(const CNavLocationElements &value, const ENavAttributeState &state);
    virtual void onLocationElements7(const CNavLocationElements &value, const ENavAttributeState &state);
    virtual void onLocationElements8(const CNavLocationElements &value, const ENavAttributeState &state);
    virtual void onPosition(const CNavPosition &value, const ENavAttributeState &state);
    virtual void onMapState(const CNavMapState &value, const ENavAttributeState &state);
    virtual void onLocation2(const CNavLocation &value, const ENavAttributeState &state);
    virtual void onCountry(const CNavCountry &value, const ENavAttributeState &state);
    virtual void onTextInfo(const CNavTextInfo &value, const ENavAttributeState &state);
    virtual void onTimeInfo(const CNavTimeInfo &value, const ENavAttributeState &state);
    virtual void onZoomInfo(const CNavZoomInfo &value, const ENavAttributeState &state);
    virtual void onMediumStatus(const ENavMediumStatus &value, const ENavAttributeState &state);
    virtual void onLocationElements9(const CNavLocationElements &value, const ENavAttributeState &state);
    virtual void onConfiguration(const CNavConfiguration &value, const ENavAttributeState &state);
    virtual void onRequestError7(unsigned type);
    virtual void onRequestError52(unsigned type);
    virtual void onRequestError9(unsigned type);
    virtual void onRequestError8(unsigned type);
    virtual void onRequestError62(unsigned type);
    virtual void onRequestError64(unsigned type);
    virtual void onResponse33(const ENavResult &result, unsigned short value4704);
    virtual void onRequestError17(unsigned type);
    virtual void onRequestError18(unsigned type);
    virtual void onResponse5(const ENavResult &result, const CHBString &value4708);
    virtual void onRequestError41(unsigned type);
    virtual void onResponse20(const ENavResult &result, const CHBString &value4708);
    virtual void onRequestError2(unsigned type);
    virtual void onRequestError16(unsigned type);
    virtual void onRequestError25(unsigned type);
    virtual void onResponse11(const ENavResult &result2, const CNavValueList &valueList, unsigned value4796);
    virtual void onRequestError30(unsigned type);
    virtual void onResponse16(const CHBString &value4800);
    virtual void onRequestError63(unsigned type);
    virtual void onResponse32(unsigned short value4804);
    virtual void onRequestError58(unsigned type);
    virtual void onResponse28(const ENavResult &result3, const CNavStringList &stringList);
    virtual void onRequestError60(unsigned type);
    virtual void onResponse29(const ENavResult &result, long value4828, const CHBString &value4832);
    virtual void onRequestError59(unsigned type);
    virtual void onResponse30(const ENavResult &result, const CNavSegmentId &segmentId);
    virtual void onRequestError21(unsigned type);
    virtual void onRequestError27(unsigned type);
    virtual void onResponse13(const ENavDataFormat &dataFormat);
    virtual void onRequestError13(unsigned type);
    virtual void onResponse4(const ENavResult &result, const CNavLocation &location3, unsigned value4888, unsigned value4892, unsigned value4896);
    virtual void onRequestError5(unsigned type);
    virtual void onResponse2(const ENavResult &result, const CNavIntList &intList);
    virtual void onRequestError12(unsigned type);
    virtual void onResponse3(const ENavResult &result, const CNavLocation &location3);
    virtual void onRequestError4(unsigned type);
    virtual void onResponse1(const ENavResult &result, const CHBString &value4916, const CHBString &value4920, unsigned value4924);
    virtual void onRequestError3(unsigned type);
    virtual void onResponse0(const ENavResult &result, const CNavValueList &valueList2, unsigned value5008, unsigned value5012);
    virtual void onRequestError22(unsigned type);
    virtual void onResponse8(const ENavResult &result, int value5016);
    virtual void onRequestError23(unsigned type);
    virtual void onResponse10(const ENavResult &result, const CNavLocation &location3);
    virtual void onRequestError26(unsigned type);
    virtual void onResponse12(const ENavResult &result, const CNavRoute &route2);
    virtual void onRequestError54(unsigned type);
    virtual void onResponse26(const ENavResult &result, bool value5156, const CNavLocation &location4, const CNavByteList &byteList);
    virtual void onRequestError56(unsigned type);
    virtual void onResponse27(const ENavResult &result, const CNavMemoryInfo &memoryInfo);
    virtual void onRequestError14(unsigned type);
    virtual void onRequestError49(unsigned type);
    virtual void onResponse24(unsigned value5276);
    virtual void onRequestError37(unsigned type);
    virtual void onRequestError61(unsigned type);
    virtual void onResponse31(const ENavResult &result, long value4828);
    virtual void onRequestError15(unsigned type);
    virtual void onRequestError55(unsigned type);
    virtual void onRequestError11(unsigned type);
    virtual void onRequestError40(unsigned type);
    virtual void onRequestError39(unsigned type);
    virtual void onRequestError6(unsigned type);
    virtual void onRequestError31(unsigned type);
    virtual void onResponse19(const ENavResult &result, unsigned value5280);
    virtual void onRequestError10(unsigned type);
    virtual void onRequestError0(unsigned type);
    virtual void onRequestError38(unsigned type);
    virtual void onRequestError1(unsigned type);
    virtual void onRequestError34(unsigned type);
    virtual void onResponse17(const ENavResult &result, unsigned short value5284, const CHBByteStream &byteStream4);
    virtual void onRequestError32(unsigned type);
    virtual void onRequestError33(unsigned type);
    virtual void onRequestError35(unsigned type);
    virtual void onRequestError36(unsigned type);
    virtual void onResponse18(const ENavResult &result, const CNavLocationElements &locationElements10);
    virtual void onRequestError51(unsigned type);
    virtual void onResponse25(const ENavResult &result, const CNavLocationElements &locationElements11, unsigned value6072);
    virtual void onRequestError28(unsigned type);
    virtual void onResponse14(const ENavResult &result, const CNavStringList &stringList2);
    virtual void onRequestError19(unsigned type);
    virtual void onResponse6(const ENavResult &result, const CHBString &value6092);
    virtual void onRequestError20(unsigned type);
    virtual void onResponse7(const ENavResult &result);
    virtual void onRequestError29(unsigned type);
    virtual void onResponse15(const ENavResult &result, const CNavStringList &stringList3);
    virtual void onRequestError24(unsigned type);
    virtual void onResponse9(const ENavResult &result, const CNavLocation &location5, const CNavAdditionalData &additionalData2, const CNavLocation &location6, const CNavAdditionalData &additionalData3, const CNavLocation &location7, const CNavAdditionalData &additionalData4);
    virtual void onRequestError47(unsigned type);
    virtual void onRequestError48(unsigned type);
    virtual void onRequestError42(unsigned type);
    virtual void onRequestError45(unsigned type);
    virtual void onRequestError43(unsigned type);
    virtual void onRequestError44(unsigned type);
    virtual void onRequestError46(unsigned type);
    virtual void onRequestError50(unsigned type);
    virtual void onRequestError53(unsigned type);
    virtual void onRequestError57(unsigned type);
    virtual void onResponse22(const ENavResult &result, int value6280, const ENavTraceStatus &traceStatus);
    virtual void onResponse21(const ENavResult &result, const CNavSegmentId &segmentId2, const ENavTraceStatus &traceStatus);
    virtual void onResponse23(const ENavResult &result, const CNavVersionInfo &versionInfo, const ENavTraceStatus &traceStatus);
    virtual void onUnexpectedMessage(unsigned id);

private:
    int m_4[4];
    CSGNavAppProxy *m_proxy;
    int m_sequence;
};

void CSGNavClientBase::onMessage(const CHBClientEvent &event)
{
    if (!m_proxy) {
        hbAssertFailed(1195, s_CSGNavClientBase);
        return;
    }
    unsigned type = event.m_type;
    unsigned id = event.m_id;
    m_sequence = event.m_sequence;
    ENavAttributeState state;
    switch (type) {
    case CHBProxyMessage::Attribute:
    case CHBProxyMessage::AttributeError:
        switch (id) {
        case 0xc0000007:
            state = (ENavAttributeState)m_proxy->m_requestStates[7];
            onAttribute0(m_proxy->m_0, state);
            break;
        case 0xc0000009:
            state = (ENavAttributeState)m_proxy->m_requestStates[9];
            onAttribute4(m_proxy->m_4, state);
            break;
        case 0xc0000008:
            state = (ENavAttributeState)m_proxy->m_requestStates[8];
            onAttribute8(m_proxy->m_8, state);
            break;
        case 0xc000000f:
            state = (ENavAttributeState)m_proxy->m_requestStates[15];
            onAttribute12(m_proxy->m_12, state);
            break;
        case 0xc000003d:
            state = (ENavAttributeState)m_proxy->m_requestStates[61];
            onStatus(m_proxy->m_status, state);
            break;
        case 0xc0000013:
            state = (ENavAttributeState)m_proxy->m_requestStates[19];
            onGuidanceStatus(m_proxy->m_guidanceStatus, state);
            break;
        case 0xc0000044:
            state = (ENavAttributeState)m_proxy->m_requestStates[68];
            onStreamStatus(m_proxy->m_streamStatus, state);
            break;
        case 0xc0000012:
            state = (ENavAttributeState)m_proxy->m_requestStates[18];
            onAttribute28(m_proxy->m_28, state);
            break;
        case 0xc0000011:
            state = (ENavAttributeState)m_proxy->m_requestStates[17];
            onDemoMode(m_proxy->m_demoMode, state);
            break;
        case 0xc0000006:
            state = (ENavAttributeState)m_proxy->m_requestStates[6];
            onPositionStatus(m_proxy->m_positionStatus, state);
            break;
        case 0xc0000027:
            state = (ENavAttributeState)m_proxy->m_requestStates[39];
            onRouteStatus(m_proxy->m_routeStatus, state);
            break;
        case 0xc0000029:
            state = (ENavAttributeState)m_proxy->m_requestStates[41];
            onRoute(m_proxy->m_route, state);
            break;
        case 0xc0000028:
            state = (ENavAttributeState)m_proxy->m_requestStates[40];
            onLocation(m_proxy->m_location, state);
            break;
        case 0xc000003a:
            state = (ENavAttributeState)m_proxy->m_requestStates[58];
            onLocationInput(m_proxy->m_locationInput, state);
            break;
        case 0xc000001d:
            state = (ENavAttributeState)m_proxy->m_requestStates[29];
            onSpellerStatus(m_proxy->m_spellerStatus, state);
            break;
        case 0xc000002a:
            state = (ENavAttributeState)m_proxy->m_requestStates[42];
            onAttribute260(m_proxy->m_260, state);
            break;
        case 0xc000001f:
            state = (ENavAttributeState)m_proxy->m_requestStates[31];
            onSortOrder(m_proxy->m_sortOrder, state);
            break;
        case 0xc000001e:
            state = (ENavAttributeState)m_proxy->m_requestStates[30];
            onAttribute268(m_proxy->m_268, state);
            break;
        case 0xc0000041:
            state = (ENavAttributeState)m_proxy->m_requestStates[65];
            onAttribute272(m_proxy->m_272, state);
            break;
        case 0xc0000040:
            state = (ENavAttributeState)m_proxy->m_requestStates[64];
            onRouteInfo(m_proxy->m_routeInfo, state);
            break;
        case 0xc0000020:
            state = (ENavAttributeState)m_proxy->m_requestStates[32];
            onAttribute308(m_proxy->m_308, state);
            break;
        case 0xc000000e:
            state = (ENavAttributeState)m_proxy->m_requestStates[14];
            onAttribute312(m_proxy->m_312, state);
            break;
        case 0xc0000001:
            state = (ENavAttributeState)m_proxy->m_requestStates[1];
            onAttribute316(m_proxy->m_316, state);
            break;
        case 0xc000000d:
            state = (ENavAttributeState)m_proxy->m_requestStates[13];
            onAttribute320(m_proxy->m_320, state);
            break;
        case 0xc0000005:
            state = (ENavAttributeState)m_proxy->m_requestStates[5];
            onAttribute324(m_proxy->m_324, state);
            break;
        case 0xc0000003:
            state = (ENavAttributeState)m_proxy->m_requestStates[3];
            onVoiceList(m_proxy->m_voiceList, state);
            break;
        case 0xc000003f:
            state = (ENavAttributeState)m_proxy->m_requestStates[63];
            onDistanceInfo(m_proxy->m_distanceInfo, state);
            break;
        case 0xc0000025:
            state = (ENavAttributeState)m_proxy->m_requestStates[37];
            onArrivalInfo(m_proxy->m_arrivalInfo, state);
            break;
        case 0xc0000014:
            state = (ENavAttributeState)m_proxy->m_requestStates[20];
            onSpellerInfo(m_proxy->m_spellerInfo, state);
            break;
        case 0xc0000024:
            state = (ENavAttributeState)m_proxy->m_requestStates[36];
            onByteStream(m_proxy->m_byteStream, state);
            break;
        case 0xc0000045:
            state = (ENavAttributeState)m_proxy->m_requestStates[69];
            onByteStream2(m_proxy->m_byteStream2, state);
            break;
        case 0xc0000004:
            state = (ENavAttributeState)m_proxy->m_requestStates[4];
            onManeuverList(m_proxy->m_maneuverList, state);
            break;
        case 0xc0000039:
            state = (ENavAttributeState)m_proxy->m_requestStates[57];
            onManeuverList2(m_proxy->m_maneuverList2, state);
            break;
        case 0xc0000031:
            state = (ENavAttributeState)m_proxy->m_requestStates[49];
            onByteStream3(m_proxy->m_byteStream3, state);
            break;
        case 0xc0000030:
            state = (ENavAttributeState)m_proxy->m_requestStates[48];
            onMessageInfo(m_proxy->m_messageInfo, state);
            break;
        case 0xc0000038:
            state = (ENavAttributeState)m_proxy->m_requestStates[56];
            onTrailMode(m_proxy->m_trailMode, state);
            break;
        case 0xc0000000:
            state = (ENavAttributeState)m_proxy->m_requestStates[0];
            onTrailStatus(m_proxy->m_trailStatus, state);
            break;
        case 0xc0000037:
            state = (ENavAttributeState)m_proxy->m_requestStates[55];
            onAttribute600(m_proxy->m_600, state);
            break;
        case 0xc0000026:
            state = (ENavAttributeState)m_proxy->m_requestStates[38];
            onAdditionalData(m_proxy->m_additionalData, state);
            break;
        case 0xc000000c:
            state = (ENavAttributeState)m_proxy->m_requestStates[12];
            onAttribute628(m_proxy->m_628, state);
            break;
        case 0xc0000043:
            state = (ENavAttributeState)m_proxy->m_requestStates[67];
            onAttribute632(m_proxy->m_632, state);
            break;
        case 0xc0000002:
            state = (ENavAttributeState)m_proxy->m_requestStates[2];
            onAttribute636(m_proxy->m_636, state);
            break;
        case 0xc0000010:
            state = (ENavAttributeState)m_proxy->m_requestStates[16];
            onRouteOption(m_proxy->m_routeOption, state);
            break;
        case 0xc0000022:
            state = (ENavAttributeState)m_proxy->m_requestStates[34];
            onAttribute652(m_proxy->m_652, state);
            break;
        case 0xc0000023:
            state = (ENavAttributeState)m_proxy->m_requestStates[35];
            onPoiInfo(m_proxy->m_poiInfo, state);
            break;
        case 0xc0000021:
            state = (ENavAttributeState)m_proxy->m_requestStates[33];
            onAttribute692(m_proxy->m_692, state);
            break;
        case 0xc0000018:
            state = (ENavAttributeState)m_proxy->m_requestStates[24];
            onAttribute696(m_proxy->m_696, state);
            break;
        case 0xc000001b:
            state = (ENavAttributeState)m_proxy->m_requestStates[27];
            onAttribute700(m_proxy->m_700, state);
            break;
        case 0xc000001c:
            state = (ENavAttributeState)m_proxy->m_requestStates[28];
            onAttribute704(m_proxy->m_704, state);
            break;
        case 0xc0000019:
            state = (ENavAttributeState)m_proxy->m_requestStates[25];
            onAttribute708(m_proxy->m_708, state);
            break;
        case 0xc0000016:
            state = (ENavAttributeState)m_proxy->m_requestStates[22];
            onLocationElements(m_proxy->m_locationElements, state);
            break;
        case 0xc000001a:
            state = (ENavAttributeState)m_proxy->m_requestStates[26];
            onAttribute1092(m_proxy->m_1092, state);
            break;
        case 0xc0000015:
            state = (ENavAttributeState)m_proxy->m_requestStates[21];
            onLocationElements2(m_proxy->m_locationElements2, state);
            break;
        case 0xc0000017:
            state = (ENavAttributeState)m_proxy->m_requestStates[23];
            onLocationElements3(m_proxy->m_locationElements3, state);
            break;
        case 0xc000002c:
            state = (ENavAttributeState)m_proxy->m_requestStates[44];
            onRequestLocation(m_proxy->m_requestLocation, state);
            break;
        case 0xc0000036:
            state = (ENavAttributeState)m_proxy->m_requestStates[54];
            onLocationElements4(m_proxy->m_locationElements4, state);
            break;
        case 0xc0000042:
            state = (ENavAttributeState)m_proxy->m_requestStates[66];
            onLocationElements5(m_proxy->m_locationElements5, state);
            break;
        case 0xc000003c:
            state = (ENavAttributeState)m_proxy->m_requestStates[60];
            onLocationElements6(m_proxy->m_locationElements6, state);
            break;
        case 0xc0000034:
            state = (ENavAttributeState)m_proxy->m_requestStates[52];
            onLocationElements7(m_proxy->m_locationElements7, state);
            break;
        case 0xc0000035:
            state = (ENavAttributeState)m_proxy->m_requestStates[53];
            onLocationElements8(m_proxy->m_locationElements8, state);
            break;
        case 0xc000000a:
            state = (ENavAttributeState)m_proxy->m_requestStates[10];
            onPosition(m_proxy->m_position, state);
            break;
        case 0xc000002b:
            state = (ENavAttributeState)m_proxy->m_requestStates[43];
            onMapState(m_proxy->m_mapState, state);
            break;
        case 0xc000000b:
            state = (ENavAttributeState)m_proxy->m_requestStates[11];
            onLocation2(m_proxy->m_location2, state);
            break;
        case 0xc0000033:
            state = (ENavAttributeState)m_proxy->m_requestStates[51];
            onCountry(m_proxy->m_country, state);
            break;
        case 0xc0000032:
            state = (ENavAttributeState)m_proxy->m_requestStates[50];
            onTextInfo(m_proxy->m_textInfo, state);
            break;
        case 0xc000003e:
            state = (ENavAttributeState)m_proxy->m_requestStates[62];
            onTimeInfo(m_proxy->m_timeInfo, state);
            break;
        case 0xc000002e:
            state = (ENavAttributeState)m_proxy->m_requestStates[46];
            onZoomInfo(m_proxy->m_zoomInfo, state);
            break;
        case 0xc000002f:
            state = (ENavAttributeState)m_proxy->m_requestStates[47];
            onMediumStatus(m_proxy->m_mediumStatus, state);
            break;
        case 0xc000002d:
            state = (ENavAttributeState)m_proxy->m_requestStates[45];
            onLocationElements9(m_proxy->m_locationElements9, state);
            break;
        case 0xc000003b:
            state = (ENavAttributeState)m_proxy->m_requestStates[59];
            onConfiguration(m_proxy->m_configuration, state);
            break;
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled:
        switch (id) {
        case 0x7:
            onRequestError7(type);
            break;
        case 0x34:
            onRequestError52(type);
            break;
        case 0x9:
            onRequestError9(type);
            break;
        case 0x8:
            onRequestError8(type);
            break;
        case 0x3e:
            onRequestError62(type);
            break;
        case 0x40:
            onRequestError64(type);
            break;
        case 0x11:
            onRequestError17(type);
            break;
        case 0x12:
            onRequestError18(type);
            break;
        case 0x29:
            onRequestError41(type);
            break;
        case 0x19:
            onRequestError25(type);
            break;
        case 0x1e:
            onRequestError30(type);
            break;
        case 0x2:
            onRequestError2(type);
            break;
        case 0x10:
            onRequestError16(type);
            break;
        case 0x3f:
            onRequestError63(type);
            break;
        case 0x3a:
            onRequestError58(type);
            break;
        case 0x3c:
            onRequestError60(type);
            break;
        case 0x3b:
            onRequestError59(type);
            break;
        case 0x15:
            onRequestError21(type);
            break;
        case 0x1b:
            onRequestError27(type);
            break;
        case 0xd:
            onRequestError13(type);
            break;
        case 0x5:
            onRequestError5(type);
            break;
        case 0xc:
            onRequestError12(type);
            break;
        case 0x17:
            onRequestError23(type);
            break;
        case 0x1a:
            onRequestError26(type);
            break;
        case 0x4:
            onRequestError4(type);
            break;
        case 0x16:
            onRequestError22(type);
            break;
        case 0x3:
            onRequestError3(type);
            break;
        case 0x36:
            onRequestError54(type);
            break;
        case 0x38:
            onRequestError56(type);
            break;
        case 0xe:
            onRequestError14(type);
            break;
        case 0x31:
            onRequestError49(type);
            break;
        case 0x25:
            onRequestError37(type);
            break;
        case 0x3d:
            onRequestError61(type);
            break;
        case 0xf:
            onRequestError15(type);
            break;
        case 0x37:
            onRequestError55(type);
            break;
        case 0xb:
            onRequestError11(type);
            break;
        case 0x22:
            onRequestError34(type);
            break;
        case 0x28:
            onRequestError40(type);
            break;
        case 0x27:
            onRequestError39(type);
            break;
        case 0x6:
            onRequestError6(type);
            break;
        case 0x1f:
            onRequestError31(type);
            break;
        case 0xa:
            onRequestError10(type);
            break;
        case 0x26:
            onRequestError38(type);
            break;
        case 0x0:
            onRequestError0(type);
            break;
        case 0x1:
            onRequestError1(type);
            break;
        case 0x20:
            onRequestError32(type);
            break;
        case 0x21:
            onRequestError33(type);
            break;
        case 0x33:
            onRequestError51(type);
            break;
        case 0x24:
            onRequestError36(type);
            break;
        case 0x23:
            onRequestError35(type);
            break;
        case 0x1c:
            onRequestError28(type);
            break;
        case 0x13:
            onRequestError19(type);
            break;
        case 0x14:
            onRequestError20(type);
            break;
        case 0x1d:
            onRequestError29(type);
            break;
        case 0x18:
            onRequestError24(type);
            break;
        case 0x35:
            onRequestError53(type);
            break;
        case 0x32:
            onRequestError50(type);
            break;
        case 0x2c:
            onRequestError44(type);
            break;
        case 0x2b:
            onRequestError43(type);
            break;
        case 0x2d:
            onRequestError45(type);
            break;
        case 0x2f:
            onRequestError47(type);
            break;
        case 0x30:
            onRequestError48(type);
            break;
        case 0x2a:
            onRequestError42(type);
            break;
        case 0x39:
            onRequestError57(type);
            break;
        case 0x2e:
            onRequestError46(type);
            break;
        }
        break;
    case CHBProxyMessage::Response:
    case CHBProxyMessage::RequestError: {
        bool isUnexpected = true;
        switch (id) {
        case 0x80000021:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value4704State = m_proxy->m_responseStates[50];
                const unsigned short &value4704 = m_proxy->m_4704;
                if (hasResult) {
                    if (value4704State == VALID) {
                        onResponse33(result, value4704);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000005:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value4708State = m_proxy->m_responseStates[30];
                const CHBString &value4708 = m_proxy->m_4708;
                if (hasResult) {
                    if (value4708State == VALID) {
                        onResponse5(result, value4708);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000014:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value4708State = m_proxy->m_responseStates[30];
                const CHBString &value4708 = m_proxy->m_4708;
                if (hasResult) {
                    if (value4708State == VALID) {
                        onResponse20(result, value4708);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x8000000b:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result2 = m_proxy->m_result2;
                int hasResult2 = isComplete && m_proxy->m_responseStates[17] == VALID;
                int valueListState = m_proxy->m_responseStates[16];
                int hasValueList = 0;
                const CNavValueList &valueList = m_proxy->m_valueList;
                if (hasResult2) {
                    if (valueListState == VALID)
                        hasValueList = 1;
                }
                int value4796State = m_proxy->m_responseStates[42];
                const unsigned &value4796 = m_proxy->m_4796;
                if (hasValueList) {
                    if (value4796State == VALID) {
                        onResponse11(result2, valueList, value4796);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000010:
            if (type == CHBProxyMessage::Response) {
                int state = m_proxy->m_responseStates[22];
                const CHBString &value4800 = m_proxy->m_4800;
                if (state == VALID) {
                    onResponse16(value4800);
                    isUnexpected = false;
                }
            }
            break;
        case 0x80000020:
            if (type == CHBProxyMessage::Response) {
                int state = m_proxy->m_responseStates[49];
                const unsigned short &value4804 = m_proxy->m_4804;
                if (state == VALID) {
                    onResponse32(value4804);
                    isUnexpected = false;
                }
            }
            break;
        case 0x8000001c:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result3 = m_proxy->m_result3;
                int hasResult3 = isComplete && m_proxy->m_responseStates[43] == VALID;
                int stringListState = m_proxy->m_responseStates[44];
                const CNavStringList &stringList = m_proxy->m_stringList;
                if (hasResult3) {
                    if (stringListState == VALID) {
                        onResponse28(result3, stringList);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x8000001d:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value4828State = m_proxy->m_responseStates[48];
                int hasValue4828 = 0;
                const long &value4828 = m_proxy->m_4828;
                if (hasResult) {
                    if (value4828State == VALID)
                        hasValue4828 = 1;
                }
                int value4832State = m_proxy->m_responseStates[45];
                const CHBString &value4832 = m_proxy->m_4832;
                if (hasValue4828) {
                    if (value4832State == VALID) {
                        onResponse29(result, value4828, value4832);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x8000001e:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int segmentIdState = m_proxy->m_responseStates[46];
                const CNavSegmentId &segmentId = m_proxy->m_segmentId;
                if (hasResult) {
                    if (segmentIdState == VALID) {
                        onResponse30(result, segmentId);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x8000000d:
            if (type == CHBProxyMessage::Response) {
                int state = m_proxy->m_responseStates[19];
                const ENavDataFormat &dataFormat = m_proxy->m_dataFormat;
                if (state == VALID) {
                    onResponse13(dataFormat);
                    isUnexpected = false;
                }
            }
            break;
        case 0x80000004:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int location3State = m_proxy->m_responseStates[14];
                int hasLocation3 = 0;
                const CNavLocation &location3 = m_proxy->m_location3;
                if (hasResult) {
                    if (location3State == VALID)
                        hasLocation3 = 1;
                }
                int value4888State = m_proxy->m_responseStates[7];
                int hasValue4888 = 0;
                const unsigned &value4888 = m_proxy->m_4888;
                if (hasLocation3) {
                    if (value4888State == VALID)
                        hasValue4888 = 1;
                }
                int value4892State = m_proxy->m_responseStates[8];
                int hasValue4892 = 0;
                const unsigned &value4892 = m_proxy->m_4892;
                if (hasValue4888) {
                    if (value4892State == VALID)
                        hasValue4892 = 1;
                }
                int value4896State = m_proxy->m_responseStates[9];
                const unsigned &value4896 = m_proxy->m_4896;
                if (hasValue4892) {
                    if (value4896State == VALID) {
                        onResponse4(result, location3, value4888, value4892, value4896);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000002:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int intListState = m_proxy->m_responseStates[6];
                const CNavIntList &intList = m_proxy->m_intList;
                if (hasResult) {
                    if (intListState == VALID) {
                        onResponse2(result, intList);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000003:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int location3State = m_proxy->m_responseStates[14];
                const CNavLocation &location3 = m_proxy->m_location3;
                if (hasResult) {
                    if (location3State == VALID) {
                        onResponse3(result, location3);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x8000000a:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int location3State = m_proxy->m_responseStates[14];
                const CNavLocation &location3 = m_proxy->m_location3;
                if (hasResult) {
                    if (location3State == VALID) {
                        onResponse10(result, location3);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x8000000c:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int route2State = m_proxy->m_responseStates[18];
                const CNavRoute &route2 = m_proxy->m_route2;
                if (hasResult) {
                    if (route2State == VALID) {
                        onResponse12(result, route2);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000001:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value4916State = m_proxy->m_responseStates[3];
                int hasValue4916 = 0;
                const CHBString &value4916 = m_proxy->m_4916;
                if (hasResult) {
                    if (value4916State == VALID)
                        hasValue4916 = 1;
                }
                int value4920State = m_proxy->m_responseStates[4];
                int hasValue4920 = 0;
                const CHBString &value4920 = m_proxy->m_4920;
                if (hasValue4916) {
                    if (value4920State == VALID)
                        hasValue4920 = 1;
                }
                int value4924State = m_proxy->m_responseStates[5];
                const unsigned &value4924 = m_proxy->m_4924;
                if (hasValue4920) {
                    if (value4924State == VALID) {
                        onResponse1(result, value4916, value4920, value4924);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000008:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value5016State = m_proxy->m_responseStates[11];
                const int &value5016 = m_proxy->m_5016;
                if (hasResult) {
                    if (value5016State == VALID) {
                        onResponse8(result, value5016);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000000:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int valueList2State = m_proxy->m_responseStates[0];
                int hasValueList2 = 0;
                const CNavValueList &valueList2 = m_proxy->m_valueList2;
                if (hasResult) {
                    if (valueList2State == VALID)
                        hasValueList2 = 1;
                }
                int value5008State = m_proxy->m_responseStates[1];
                int hasValue5008 = 0;
                const unsigned &value5008 = m_proxy->m_5008;
                if (hasValueList2) {
                    if (value5008State == VALID)
                        hasValue5008 = 1;
                }
                int value5012State = m_proxy->m_responseStates[2];
                const unsigned &value5012 = m_proxy->m_5012;
                if (hasValue5008) {
                    if (value5012State == VALID) {
                        onResponse0(result, valueList2, value5008, value5012);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x8000001b:
            if (type == CHBProxyMessage::Response) {
                int resultState = m_proxy->m_responseStates[33];
                const ENavResult &result = m_proxy->m_result;
                int hasResult = 0;
                if (resultState == VALID)
                    hasResult = 1;
                int memoryInfoState = m_proxy->m_responseStates[41];
                const CNavMemoryInfo &memoryInfo = m_proxy->m_memoryInfo;
                if (hasResult) {
                    if (memoryInfoState == VALID) {
                        onResponse27(result, memoryInfo);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x8000001a:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value5156State = m_proxy->m_responseStates[38];
                int hasValue5156 = 0;
                const bool &value5156 = m_proxy->m_5156;
                if (hasResult) {
                    if (value5156State == VALID)
                        hasValue5156 = 1;
                }
                int location4State = m_proxy->m_responseStates[39];
                int hasLocation4 = 0;
                const CNavLocation &location4 = m_proxy->m_location4;
                if (hasValue5156) {
                    if (location4State == VALID)
                        hasLocation4 = 1;
                }
                int byteListState = m_proxy->m_responseStates[40];
                const CNavByteList &byteList = m_proxy->m_byteList;
                if (hasLocation4) {
                    if (byteListState == VALID) {
                        onResponse26(result, value5156, location4, byteList);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000018:
            if (type == CHBProxyMessage::Response) {
                int state = m_proxy->m_responseStates[36];
                const unsigned &value5276 = m_proxy->m_5276;
                if (state == VALID) {
                    onResponse24(value5276);
                    isUnexpected = false;
                }
            }
            break;
        case 0x8000001f:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value4828State = m_proxy->m_responseStates[48];
                const long &value4828 = m_proxy->m_4828;
                if (hasResult) {
                    if (value4828State == VALID) {
                        onResponse31(result, value4828);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000011:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value5284State = m_proxy->m_responseStates[23];
                int hasValue5284 = 0;
                const unsigned short &value5284 = m_proxy->m_5284;
                if (hasResult) {
                    if (value5284State == VALID)
                        hasValue5284 = 1;
                }
                int byteStream4State = m_proxy->m_responseStates[24];
                const CHBByteStream &byteStream4 = m_proxy->m_byteStream4;
                if (hasValue5284) {
                    if (byteStream4State == VALID) {
                        onResponse17(result, value5284, byteStream4);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000013:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value5280State = m_proxy->m_responseStates[26];
                const unsigned &value5280 = m_proxy->m_5280;
                if (hasResult) {
                    if (value5280State == VALID) {
                        onResponse19(result, value5280);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000019:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int locationElements11State = m_proxy->m_responseStates[37];
                int hasLocationElements11 = 0;
                const CNavLocationElements &locationElements11 = m_proxy->m_locationElements11;
                if (hasResult) {
                    if (locationElements11State == VALID)
                        hasLocationElements11 = 1;
                }
                int value6072State = m_proxy->m_responseStates[47];
                const unsigned &value6072 = m_proxy->m_6072;
                if (hasLocationElements11) {
                    if (value6072State == VALID) {
                        onResponse25(result, locationElements11, value6072);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000012:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int locationElements10State = m_proxy->m_responseStates[25];
                const CNavLocationElements &locationElements10 = m_proxy->m_locationElements10;
                if (hasResult) {
                    if (locationElements10State == VALID) {
                        onResponse18(result, locationElements10);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x8000000e:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int stringList2State = m_proxy->m_responseStates[20];
                const CNavStringList &stringList2 = m_proxy->m_stringList2;
                if (hasResult) {
                    if (stringList2State == VALID) {
                        onResponse14(result, stringList2);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000006:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value6092State = m_proxy->m_responseStates[10];
                const CHBString &value6092 = m_proxy->m_6092;
                if (hasResult) {
                    if (value6092State == VALID) {
                        onResponse6(result, value6092);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000007:
            if (type == CHBProxyMessage::Response) {
                int state = m_proxy->m_responseStates[33];
                const ENavResult &result = m_proxy->m_result;
                if (state == VALID) {
                    onResponse7(result);
                    isUnexpected = false;
                }
            }
            break;
        case 0x8000000f:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int stringList3State = m_proxy->m_responseStates[21];
                const CNavStringList &stringList3 = m_proxy->m_stringList3;
                if (hasResult) {
                    if (stringList3State == VALID) {
                        onResponse15(result, stringList3);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000009:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int location5State = m_proxy->m_responseStates[12];
                int hasLocation5 = 0;
                const CNavLocation &location5 = m_proxy->m_location5;
                if (hasResult) {
                    if (location5State == VALID)
                        hasLocation5 = 1;
                }
                int additionalData2State = m_proxy->m_responseStates[27];
                int hasAdditionalData2 = 0;
                const CNavAdditionalData &additionalData2 = m_proxy->m_additionalData2;
                if (hasLocation5) {
                    if (additionalData2State == VALID)
                        hasAdditionalData2 = 1;
                }
                int location6State = m_proxy->m_responseStates[13];
                int hasLocation6 = 0;
                const CNavLocation &location6 = m_proxy->m_location6;
                if (hasAdditionalData2) {
                    if (location6State == VALID)
                        hasLocation6 = 1;
                }
                int additionalData3State = m_proxy->m_responseStates[28];
                int hasAdditionalData3 = 0;
                const CNavAdditionalData &additionalData3 = m_proxy->m_additionalData3;
                if (hasLocation6) {
                    if (additionalData3State == VALID)
                        hasAdditionalData3 = 1;
                }
                int location7State = m_proxy->m_responseStates[15];
                int hasLocation7 = 0;
                const CNavLocation &location7 = m_proxy->m_location7;
                if (hasAdditionalData3) {
                    if (location7State == VALID)
                        hasLocation7 = 1;
                }
                int additionalData4State = m_proxy->m_responseStates[29];
                const CNavAdditionalData &additionalData4 = m_proxy->m_additionalData4;
                if (hasLocation7) {
                    if (additionalData4State == VALID) {
                        onResponse9(result, location5, additionalData2, location6, additionalData3, location7, additionalData4);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000016:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int value6280State = m_proxy->m_responseStates[32];
                int hasValue6280 = 0;
                const int &value6280 = m_proxy->m_6280;
                if (hasResult) {
                    if (value6280State == VALID)
                        hasValue6280 = 1;
                }
                int traceStatusState = m_proxy->m_responseStates[35];
                const ENavTraceStatus &traceStatus = m_proxy->m_traceStatus;
                if (hasValue6280) {
                    if (traceStatusState == VALID) {
                        onResponse22(result, value6280, traceStatus);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000015:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int segmentId2State = m_proxy->m_responseStates[31];
                int hasSegmentId2 = 0;
                const CNavSegmentId &segmentId2 = m_proxy->m_segmentId2;
                if (hasResult) {
                    if (segmentId2State == VALID)
                        hasSegmentId2 = 1;
                }
                int traceStatusState = m_proxy->m_responseStates[35];
                const ENavTraceStatus &traceStatus = m_proxy->m_traceStatus;
                if (hasSegmentId2) {
                    if (traceStatusState == VALID) {
                        onResponse21(result, segmentId2, traceStatus);
                        isUnexpected = false;
                    }
                }
            }
            break;
        case 0x80000017:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const ENavResult &result = m_proxy->m_result;
                int hasResult = isComplete && m_proxy->m_responseStates[33] == VALID;
                int versionInfoState = m_proxy->m_responseStates[34];
                int hasVersionInfo = 0;
                const CNavVersionInfo &versionInfo = m_proxy->m_versionInfo;
                if (hasResult) {
                    if (versionInfoState == VALID)
                        hasVersionInfo = 1;
                }
                int traceStatusState = m_proxy->m_responseStates[35];
                const ENavTraceStatus &traceStatus = m_proxy->m_traceStatus;
                if (hasVersionInfo) {
                    if (traceStatusState == VALID) {
                        onResponse23(result, versionInfo, traceStatus);
                        isUnexpected = false;
                    }
                }
            }
            break;
        }
        if (isUnexpected)
            onUnexpectedMessage(id);
        break;
    }
    }
}
