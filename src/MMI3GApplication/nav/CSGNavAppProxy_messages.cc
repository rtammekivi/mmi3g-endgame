/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CSGNavAppProxy.h"

extern const CHBProxyRequestMap navRequests __asm__("d_09a6cb88");

void CSGNavAppProxy::handleMessage(const CSGNavAppMessage &message)
{
    unsigned id = message.m_id;
    unsigned attribute = id;
    unsigned type = message.m_type;
    int isValid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        isValid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000007:
                m_0 = message.data().attribute0();
                break;
            case 0xc0000009:
                m_4 = message.data().attribute4();
                break;
            case 0xc0000008:
                m_8 = message.data().attribute8();
                break;
            case 0xc000000f:
                m_12 = message.data().attribute12();
                break;
            case 0xc000003d:
                m_status = message.data().status();
                break;
            case 0xc0000013:
                m_guidanceStatus = message.data().guidanceStatus();
                break;
            case 0xc0000044:
                m_streamStatus = message.data().streamStatus();
                break;
            case 0xc0000012:
                m_28 = message.data().attribute28();
                break;
            case 0xc0000011:
                m_demoMode = message.data().demoMode();
                break;
            case 0xc0000006:
                m_positionStatus = message.data().positionStatus();
                break;
            case 0xc0000027:
                m_routeStatus = message.data().routeStatus();
                break;
            case 0xc0000029:
                m_route = message.data().route();
                break;
            case 0xc0000028:
                m_location = message.data().location();
                break;
            case 0xc000003a:
                m_locationInput = message.data().locationInput();
                break;
            case 0xc000001d:
                m_spellerStatus = message.data().spellerStatus();
                break;
            case 0xc000002a:
                m_260 = message.data().attribute260();
                break;
            case 0xc000001f:
                m_sortOrder = message.data().sortOrder();
                break;
            case 0xc000001e:
                m_268 = message.data().attribute268();
                break;
            case 0xc0000041:
                m_272 = message.data().attribute272();
                break;
            case 0xc0000040:
                m_routeInfo = message.data().routeInfo();
                break;
            case 0xc0000020:
                m_308 = message.data().attribute308();
                break;
            case 0xc000000e:
                m_312 = message.data().attribute312();
                break;
            case 0xc0000001:
                m_316 = message.data().attribute316();
                break;
            case 0xc000000d:
                m_320 = message.data().attribute320();
                break;
            case 0xc0000005:
                m_324 = message.data().attribute324();
                break;
            case 0xc0000003:
                m_voiceList = message.data().voiceList();
                break;
            case 0xc000003f:
                m_distanceInfo = message.data().distanceInfo();
                break;
            case 0xc0000025:
                m_arrivalInfo = message.data().arrivalInfo();
                break;
            case 0xc0000014:
                m_spellerInfo = message.data().spellerInfo();
                break;
            case 0xc0000024:
                m_byteStream = message.data().byteStream();
                break;
            case 0xc0000045:
                m_byteStream2 = message.data().byteStream2();
                break;
            case 0xc0000004:
                m_maneuverList = message.data().maneuverList();
                break;
            case 0xc0000039:
                m_maneuverList2 = message.data().maneuverList2();
                break;
            case 0xc0000031:
                m_byteStream3 = message.data().byteStream3();
                break;
            case 0xc0000030:
                m_messageInfo = message.data().messageInfo();
                break;
            case 0xc0000038:
                m_trailMode = message.data().trailMode();
                break;
            case 0xc0000000:
                m_trailStatus = message.data().trailStatus();
                break;
            case 0xc0000037:
                m_600 = message.data().attribute600();
                break;
            case 0xc0000026:
                m_additionalData = message.data().additionalData();
                break;
            case 0xc000000c:
                m_628 = message.data().attribute628();
                break;
            case 0xc0000043:
                m_632 = message.data().attribute632();
                break;
            case 0xc0000002:
                m_636 = message.data().attribute636();
                break;
            case 0xc0000010:
                m_routeOption = message.data().routeOption();
                break;
            case 0xc0000022:
                m_652 = message.data().attribute652();
                break;
            case 0xc0000023:
                m_poiInfo = message.data().poiInfo();
                break;
            case 0xc0000021:
                m_692 = message.data().attribute692();
                break;
            case 0xc0000018:
                m_696 = message.data().attribute696();
                break;
            case 0xc000001b:
                m_700 = message.data().attribute700();
                break;
            case 0xc000001c:
                m_704 = message.data().attribute704();
                break;
            case 0xc0000019:
                m_708 = message.data().attribute708();
                break;
            case 0xc0000016:
                m_locationElements = message.data().locationElements();
                break;
            case 0xc000001a:
                m_1092 = message.data().attribute1092();
                break;
            case 0xc0000015:
                m_locationElements2 = message.data().locationElements2();
                break;
            case 0xc0000017:
                m_locationElements3 = message.data().locationElements3();
                break;
            case 0xc000002c:
                m_requestLocation = message.data().requestLocation();
                break;
            case 0xc0000036:
                m_locationElements4 = message.data().locationElements4();
                break;
            case 0xc0000042:
                m_locationElements5 = message.data().locationElements5();
                break;
            case 0xc000003c:
                m_locationElements6 = message.data().locationElements6();
                break;
            case 0xc0000034:
                m_locationElements7 = message.data().locationElements7();
                break;
            case 0xc0000035:
                m_locationElements8 = message.data().locationElements8();
                break;
            case 0xc000000a:
                m_position = message.data().position();
                break;
            case 0xc000002b:
                m_mapState = message.data().mapState();
                break;
            case 0xc000000b:
                m_location2 = message.data().location2();
                break;
            case 0xc0000033:
                m_country = message.data().country();
                break;
            case 0xc0000032:
                m_textInfo = message.data().textInfo();
                break;
            case 0xc000003e:
                m_timeInfo = message.data().timeInfo();
                break;
            case 0xc000002e:
                m_zoomInfo = message.data().zoomInfo();
                break;
            case 0xc000002f:
                m_mediumStatus = message.data().mediumStatus();
                break;
            case 0xc000002d:
                m_locationElements9 = message.data().locationElements9();
                break;
            case 0xc000003b:
                m_configuration = message.data().configuration();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        isValid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0x80000021:
                m_result = message.data().result();
                m_4704 = message.data().attribute4704();
                break;
            case 0x80000005:
                m_result = message.data().result();
                m_4708 = message.data().attribute4708();
                break;
            case 0x80000014:
                m_result = message.data().result();
                m_4708 = message.data().attribute4708();
                break;
            case 0x8000000b:
                m_result2 = message.data().result2();
                m_valueList = message.data().valueList();
                m_4796 = message.data().attribute4796();
                break;
            case 0x80000010:
                m_4800 = message.data().attribute4800();
                break;
            case 0x80000020:
                m_4804 = message.data().attribute4804();
                break;
            case 0x8000001c:
                m_result3 = message.data().result3();
                m_stringList = message.data().stringList();
                break;
            case 0x8000001d:
                m_result = message.data().result();
                m_4828 = message.data().attribute4828();
                m_4832 = message.data().attribute4832();
                break;
            case 0x8000001e:
                m_result = message.data().result();
                m_segmentId = message.data().segmentId();
                break;
            case 0x8000000d:
                m_dataFormat = message.data().dataFormat();
                break;
            case 0x80000004:
                m_result = message.data().result();
                m_location3 = message.data().location3();
                m_4888 = message.data().attribute4888();
                m_4892 = message.data().attribute4892();
                m_4896 = message.data().attribute4896();
                break;
            case 0x80000002:
                m_result = message.data().result();
                m_intList = message.data().intList();
                break;
            case 0x80000003:
                m_result = message.data().result();
                m_location3 = message.data().location3();
                break;
            case 0x80000001:
                m_result = message.data().result();
                m_4916 = message.data().attribute4916();
                m_4920 = message.data().attribute4920();
                m_4924 = message.data().attribute4924();
                break;
            case 0x80000000:
                m_result = message.data().result();
                m_valueList2 = message.data().valueList2();
                m_5008 = message.data().attribute5008();
                m_5012 = message.data().attribute5012();
                break;
            case 0x80000008:
                m_result = message.data().result();
                m_5016 = message.data().attribute5016();
                break;
            case 0x8000000a:
                m_result = message.data().result();
                m_location3 = message.data().location3();
                break;
            case 0x8000000c:
                m_result = message.data().result();
                m_route2 = message.data().route2();
                break;
            case 0x8000001a:
                m_result = message.data().result();
                m_5156 = message.data().attribute5156();
                m_location4 = message.data().location4();
                m_byteList = message.data().byteList();
                break;
            case 0x8000001b:
                m_result = message.data().result();
                m_memoryInfo = message.data().memoryInfo();
                break;
            case 0x80000018:
                m_5276 = message.data().attribute5276();
                break;
            case 0x8000001f:
                m_result = message.data().result();
                m_4828 = message.data().attribute4828();
                break;
            case 0x80000013:
                m_result = message.data().result();
                m_5280 = message.data().attribute5280();
                break;
            case 0x80000011:
                m_result = message.data().result();
                m_5284 = message.data().attribute5284();
                m_byteStream4 = message.data().byteStream4();
                break;
            case 0x80000012:
                m_result = message.data().result();
                m_locationElements10 = message.data().locationElements10();
                break;
            case 0x80000019:
                m_result = message.data().result();
                m_locationElements11 = message.data().locationElements11();
                m_6072 = message.data().attribute6072();
                break;
            case 0x8000000e:
                m_result = message.data().result();
                m_stringList2 = message.data().stringList2();
                break;
            case 0x80000006:
                m_result = message.data().result();
                m_6092 = message.data().attribute6092();
                break;
            case 0x80000007:
                m_result = message.data().result();
                break;
            case 0x8000000f:
                m_result = message.data().result();
                m_stringList3 = message.data().stringList3();
                break;
            case 0x80000009:
                m_result = message.data().result();
                m_location5 = message.data().location5();
                m_additionalData2 = message.data().additionalData2();
                m_location6 = message.data().location6();
                m_additionalData3 = message.data().additionalData3();
                m_location7 = message.data().location7();
                m_additionalData4 = message.data().additionalData4();
                break;
            case 0x80000016:
                m_result = message.data().result();
                m_6280 = message.data().attribute6280();
                m_traceStatus = message.data().traceStatus();
                break;
            case 0x80000015:
                m_result = message.data().result();
                m_segmentId2 = message.data().segmentId2();
                m_traceStatus = message.data().traceStatus();
                break;
            case 0x80000017:
                m_result = message.data().result();
                m_versionInfo = message.data().versionInfo();
                m_traceStatus = message.data().traceStatus();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned requested = navRequests.m_responseIds[id];
        if (requested < 0xc0000000) {
            setAttributeState(requested, 1);
            attribute = requested;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}
