/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSGNavStub.h"

void CSGNavStub::sendAttributes(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000007:
        m_0_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_0 = attribute0();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000009:
        m_4_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_4 = attribute4();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000008:
        m_8_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_8 = attribute8();
            sendAttribute(client, message);
        }
        break;
    case 0xc000000f:
        m_12_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_12 = attribute12();
            sendAttribute(client, message);
        }
        break;
    case 0xc000003d:
        m_statusState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_status = status();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000013:
        m_guidanceStatusState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_guidanceStatus = guidanceStatus();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000044:
        m_streamStatusState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_streamStatus = streamStatus();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000012:
        m_28_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_28 = attribute28();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000011:
        m_demoModeState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_demoMode = demoMode();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000006:
        m_positionStatusState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_positionStatus = positionStatus();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000027:
        m_routeStatusState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_routeStatus = routeStatus();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000029:
        m_routeState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_route = route();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000028:
        m_locationState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_location = location();
            sendAttribute(client, message);
        }
        break;
    case 0xc000003a:
        m_locationInputState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationInput = locationInput();
            sendAttribute(client, message);
        }
        break;
    case 0xc000001d:
        m_spellerStatusState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_spellerStatus = spellerStatus();
            sendAttribute(client, message);
        }
        break;
    case 0xc000002a:
        m_260_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_260 = attribute260();
            sendAttribute(client, message);
        }
        break;
    case 0xc000001f:
        m_sortOrderState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_sortOrder = sortOrder();
            sendAttribute(client, message);
        }
        break;
    case 0xc000001e:
        m_268_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_268 = attribute268();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000041:
        m_272_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_272 = attribute272();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000040:
        m_routeInfoState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_routeInfo = routeInfo();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000020:
        m_308_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_308 = attribute308();
            sendAttribute(client, message);
        }
        break;
    case 0xc000000e:
        m_312_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_312 = attribute312();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000001:
        m_316_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_316 = attribute316();
            sendAttribute(client, message);
        }
        break;
    case 0xc000000d:
        m_320_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_320 = attribute320();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000005:
        m_324_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_324 = attribute324();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000003:
        m_voiceListState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_voiceList = voiceList();
            sendAttribute(client, message);
        }
        break;
    case 0xc000003f:
        m_distanceInfoState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_distanceInfo = distanceInfo();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000025:
        m_arrivalInfoState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_arrivalInfo = arrivalInfo();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000014:
        m_spellerInfoState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_spellerInfo = spellerInfo();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000024:
        m_byteStreamState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_byteStream = byteStream();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000045:
        m_byteStream2State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_byteStream2 = byteStream2();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000004:
        m_maneuverListState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_maneuverList = maneuverList();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000039:
        m_maneuverList2State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_maneuverList2 = maneuverList2();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000031:
        m_byteStream3State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_byteStream3 = byteStream3();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000030:
        m_messageInfoState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_messageInfo = messageInfo();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000038:
        m_trailModeState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_trailMode = trailMode();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000000:
        m_trailStatusState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_trailStatus = trailStatus();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000037:
        m_600_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_600 = attribute600();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000026:
        m_additionalDataState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_additionalData = additionalData();
            sendAttribute(client, message);
        }
        break;
    case 0xc000000c:
        m_628_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_628 = attribute628();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000043:
        m_632_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_632 = attribute632();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000002:
        m_636_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_636 = attribute636();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000010:
        m_routeOptionState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_routeOption = routeOption();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000022:
        m_652_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_652 = attribute652();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000023:
        m_poiInfoState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_poiInfo = poiInfo();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000021:
        m_692_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_692 = attribute692();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000018:
        m_696_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_696 = attribute696();
            sendAttribute(client, message);
        }
        break;
    case 0xc000001b:
        m_700_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_700 = attribute700();
            sendAttribute(client, message);
        }
        break;
    case 0xc000001c:
        m_704_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_704 = attribute704();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000019:
        m_708_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_708 = attribute708();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000016:
        m_locationElementsState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationElements = locationElements();
            sendAttribute(client, message);
        }
        break;
    case 0xc000001a:
        m_1092_state = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_1092 = attribute1092();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000015:
        m_locationElements2State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationElements2 = locationElements2();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000017:
        m_locationElements3State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationElements3 = locationElements3();
            sendAttribute(client, message);
        }
        break;
    case 0xc000002c:
        m_requestLocationState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_requestLocation = requestLocation();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000036:
        m_locationElements4State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationElements4 = locationElements4();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000042:
        m_locationElements5State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationElements5 = locationElements5();
            sendAttribute(client, message);
        }
        break;
    case 0xc000003c:
        m_locationElements6State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationElements6 = locationElements6();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000034:
        m_locationElements7State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationElements7 = locationElements7();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000035:
        m_locationElements8State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationElements8 = locationElements8();
            sendAttribute(client, message);
        }
        break;
    case 0xc000000a:
        m_positionState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_position = position();
            sendAttribute(client, message);
        }
        break;
    case 0xc000002b:
        m_mapStateState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_mapState = mapState();
            sendAttribute(client, message);
        }
        break;
    case 0xc000000b:
        m_location2State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_location2 = location2();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000033:
        m_countryState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_country = country();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000032:
        m_textInfoState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_textInfo = textInfo();
            sendAttribute(client, message);
        }
        break;
    case 0xc000003e:
        m_timeInfoState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_timeInfo = timeInfo();
            sendAttribute(client, message);
        }
        break;
    case 0xc000002e:
        m_zoomInfoState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_zoomInfo = zoomInfo();
            sendAttribute(client, message);
        }
        break;
    case 0xc000002f:
        m_mediumStatusState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_mediumStatus = mediumStatus();
            sendAttribute(client, message);
        }
        break;
    case 0xc000002d:
        m_locationElements9State = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_locationElements9 = locationElements9();
            sendAttribute(client, message);
        }
        break;
    case 0xc000003b:
        m_configurationState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavMessage *message = createMessage(m_clients.at(client));
            message->data().m_configuration = configuration();
            sendAttribute(client, message);
        }
        break;
    }
}
