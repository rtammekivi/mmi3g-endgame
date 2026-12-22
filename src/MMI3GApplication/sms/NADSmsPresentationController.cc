/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN12CSmsListItemD1Ev=0x08968c14 _ZN12CSmsListItemC1ERKS_=0x08968bf4 _ZThn28_N28NADSmsPresentationController12entryChangedERKiS1_S1_S1_RK9CHBStringS4_=0x0895fd9c _ZThn28_N28NADSmsPresentationController12responseListERKiRK12CSmsItemList=0x08960b74 _ZThn56_N28NADSmsPresentationController15responseConnectERK9CHBStringS2_RKiS4_=0x0895ffe8 _ZThn56_N28NADSmsPresentationController18responseDisconnectERK9CHBStringRKiS4_=0x08960068 _ZThn56_N28NADSmsPresentationController16serviceRequestedERK24CBluetoothServiceRequest=0x08960130 */
#include "NADSmsPresentationController.h"

extern const CHBTraceInfo traceUpdateIndication __asm__("d_09d055d0");
extern const CHBTraceInfo traceUpdateStorages __asm__("d_09d055dc");
extern const CHBTraceInfo traceUpdateEntries __asm__("d_09d055e8");
extern const CHBTraceInfo traceResponseReadMessage __asm__("d_09d05600");
extern const CHBTraceInfo traceResponseStatusReport __asm__("d_09d05510");
extern const CHBTraceInfo traceEntryChanged __asm__("d_09d05570");
extern const CHBTraceInfo traceResponseList __asm__("d_09d05564");
extern const CHBTraceInfo traceResponseConnect __asm__("d_09d05558");
extern const CHBTraceInfo traceResponseDisconnect __asm__("d_09d0554c");
extern const CHBTraceInfo traceServiceRequested __asm__("d_09d05540");
extern const char s03SMIndicationUpdate[] __asm__("s_096eaef8");
extern const char sNoUnread[] __asm__("s_096eaf14");
extern const char sUnread[] __asm__("s_096eaf20");
extern const char sNew[] __asm__("s_096eaf28");
extern const char sUnknown[] __asm__("s_096eaf2c");
extern const char sStatusChanged[] __asm__("s_096eaf34");
extern const char s02SMStoragesUpdate[] __asm__("s_096eb6f8");
extern const char sText[] __asm__("s_096eb714");
extern const char sSim[] __asm__("s_096eb5dc");
extern const char sMe[] __asm__("s_096eb5e0");
extern const char sUnspecified[] __asm__("s_096eb75c");
extern const char sStorageMaxUsed[] __asm__("s_096eb768");
extern const char s01SMListUpdate[] __asm__("s_096eb784");
extern const char sPhone[] __asm__("s_096eb79c");
extern const char sName[] __asm__("s_096eb7a8");
extern const char sId[] __asm__("s_096eb7b0");
extern const char sDate[] __asm__("s_096eb7b8");
extern const char sRead[] __asm__("s_096eb7d0");
extern const char sSent[] __asm__("s_096eb7d8");
extern const char sUnread2[] __asm__("s_096eb7e0");
extern const char sUnsent[] __asm__("s_096eb7e8");
extern const char sUnkown[] __asm__("s_096eb7f0");
extern const char sStatus[] __asm__("s_096eb7f8");
extern const char sBin[] __asm__("s_096eb804");
extern const char sCell[] __asm__("s_096eb808");
extern const char sText2[] __asm__("s_096eb810");
extern const char sStatusReport[] __asm__("s_096eb818");
extern const char sBinEm[] __asm__("s_096eb828");
extern const char sTxtEm[] __asm__("s_096eb830");
extern const char sType[] __asm__("s_096eb838");
extern const char sConcatInfoReferenceMsgOf[] __asm__("s_096eb840");
extern const char sText3[] __asm__("s_096eb868");
extern const char sErrorReadDetails[] __asm__("s_096eb004");
extern const char sText4[] __asm__("s_096eb01c");
extern const char s05RetrievedSms[] __asm__("s_096eb064");
extern const char sFormat[] __asm__("s_096eb07c");
extern const char sOk[] __asm__("s_096eb084");
extern const char sCongestion[] __asm__("s_096eb088");
extern const char sExpired[] __asm__("s_096eb094");
extern const char sGeneral[] __asm__("s_096eb09c");
extern const char sMeBusy[] __asm__("s_096eb0a4");
extern const char sNoResponse[] __asm__("s_096eb0ac");
extern const char sNotAvailable[] __asm__("s_096eb0b8");
extern const char sNotObtainable[] __asm__("s_096eb0c8");
extern const char sServiceReject[] __asm__("s_096eb0d8");
extern const char sUnkown2[] __asm__("s_096eb0e8");
extern const char s16RetrievedStatusReport[] __asm__("s_096eb0f0");
extern const char sStatus2[] __asm__("s_096eb114");
extern const char sSendTime[] __asm__("s_096eb128");
extern const char sDeliverTime[] __asm__("s_096eb158");
extern const char sDelete[] __asm__("s_096eb274");
extern const char sIncoming[] __asm__("s_096eb27c");
extern const char sNew2[] __asm__("s_096eb288");
extern const char sModify[] __asm__("s_096eb28c");
extern const char sNumberMatch[] __asm__("s_096eb294");
extern const char sUnkown3[] __asm__("s_096eb2a4");
extern const char sRead2[] __asm__("s_096eb2ac");
extern const char sUnread3[] __asm__("s_096eb2b4");
extern const char sSent2[] __asm__("s_096eb2bc");
extern const char sText5[] __asm__("s_096eb2c4");
extern const char s12[] __asm__("s_096eb304");
extern const char sSmsHasChanged[] __asm__("s_096eb310");
extern const char sStorageIndexState[] __asm__("s_096eb32c");
extern const char sName2[] __asm__("s_096eb354");
extern const char sPdu[] __asm__("s_096eb364");
extern const char sText6[] __asm__("s_096eb374");
extern const char s13[] __asm__("s_096eb664");
extern const char sPduListReceived[] __asm__("s_096eb674");
extern const char sText7[] __asm__("s_096eb688");
extern const char sStorageIndexState2[] __asm__("s_096eb6b8");
extern const char sName3[] __asm__("s_096eb6dc");
extern const char sPdu2[] __asm__("s_096eb6ec");
extern const char s14ConnectServiceResultBtAddrBtName[] __asm__("s_096eb3b4");
extern const char s15DisonnectServiceResultBtAddrService[] __asm__("s_096eb400");
extern const char sHfp[] __asm__("s_096eb45c");
extern const char sSimap[] __asm__("s_096eb460");
extern const char sOppClient[] __asm__("s_096eb468");
extern const char sOppServer[] __asm__("s_096eb474");
extern const char sStAudioSource[] __asm__("s_096eb480");
extern const char sStAudioSink[] __asm__("s_096eb490");
extern const char sPhonebook[] __asm__("s_096eb4a0");
extern const char sServiceId[] __asm__("s_096eb4ac");
extern const char sIncomingServiceRequestNameAddressServiceId[] __asm__("s_096eb4c0");

void NADSmsPresentationController::updateIndication(const int &indication)
{
    CHBTrace trace(&traceUpdateIndication);
    CHBString name;
    trace.info(s03SMIndicationUpdate);
    switch (indication) {
    case 0:
        name = CHBString(sNoUnread);
        break;
    case 2:
        name = CHBString(sUnread);
        break;
    case 1:
        name = CHBString(sNew);
        break;
    default:
        name = CHBString(sUnknown);
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(sStatusChanged, name.c_str());
}

void NADSmsPresentationController::updateStorages(const CSmsStorageInfoList &storages)
{
    CHBTrace trace(&traceUpdateStorages);
    trace.info(s02SMStoragesUpdate);
    trace.info(sText);
    for (int i = 0; i < storages.count(); ++i) {
        CHBString name;
        switch (storages[i].m_storage) {
        case 1:
            name = CHBString(sSim);
            break;
        case 0:
            name = CHBString(sMe);
            break;
        case 4:
            name = CHBString(sUnspecified);
            break;
        default:
            name = CHBString(sUnknown);
            break;
        }
        if (trace.isEnabled(64)) {
            const char *text = name.c_str();
            unsigned short size = storages[i].m_size;
            unsigned short used = storages[i].m_used;
            trace.debug(sStorageMaxUsed, text, size, used);
        }
    }
    trace.info(sText);
}

void NADSmsPresentationController::updateEntries(const CSmsPublishedList &entries)
{
    CHBTrace trace(&traceUpdateEntries);
    trace.info(s01SMListUpdate);
    trace.info(sText);
    for (int i = 0; i < entries.count(); ++i) {
        CHBString name;
        if (trace.isEnabled(64))
            trace.debug(sPhone, entries[i].m_number.c_str());
        if (trace.isEnabled(64))
            trace.debug(sName, entries[i].m_name.c_str());
        trace.info(sId, entries[i].m_index);
        short year = entries[i].m_time.m_year;
        unsigned char month = entries[i].m_time.m_month;
        unsigned char day = entries[i].m_time.m_day;
        unsigned char hour = entries[i].m_time.m_hour;
        unsigned char minute = entries[i].m_time.m_minute;
        unsigned char second = entries[i].m_time.m_second;
        trace.info(sDate, year, month, day, hour, minute, second);
        switch (entries[i].m_status) {
        case 2:
            name = CHBString(sRead);
            break;
        case 3:
            name = CHBString(sSent);
            break;
        case 1:
            name = CHBString(sUnread2);
            break;
        case 4:
            name = CHBString(sUnsent);
            break;
        default:
            name = CHBString(sUnkown);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sStatus, name.c_str());
        switch (entries[i].m_type) {
        case 1:
            name = CHBString(sBin);
            break;
        case 2:
            name = CHBString(sCell);
            break;
        case 0:
            name = CHBString(sText2);
            break;
        case 5:
            name = CHBString(sStatusReport);
            break;
        case 4:
            name = CHBString(sBinEm);
            break;
        case 3:
            name = CHBString(sTxtEm);
            break;
        default:
            name = CHBString(sUnkown);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sType, name.c_str());
        unsigned char reference = entries[i].m_reference;
        unsigned char part = entries[i].m_part;
        unsigned char partCount = entries[i].m_partCount;
        trace.info(sConcatInfoReferenceMsgOf, reference, part, partCount);
        trace.info(sText3);
    }
}

void NADSmsPresentationController::responseReadMessage(const int &error, const CSmsMessage &message)
{
    CHBTrace trace(&traceResponseReadMessage);
    if (error != 0) {
        trace.info(sErrorReadDetails, error);
    } else {
        trace.info(sText4);
        trace.info(s05RetrievedSms);
        if (trace.isEnabled(64))
            trace.debug(sFormat, message.m_number.c_str());
        if (trace.isEnabled(64))
            trace.debug(sFormat, message.m_text.c_str());
        trace.info(sText4);
    }
}

void NADSmsPresentationController::responseStatusReport(const int &error, const CSmsStatusReport &report)
{
    CHBTrace trace(&traceResponseStatusReport);
    if (error != 0) {
        trace.info(sErrorReadDetails, error);
    } else {
        CHBString name;
        switch (report.m_status) {
        case 0:
            name = CHBString(sOk);
            break;
        case 1:
            name = CHBString(sCongestion);
            break;
        case 5:
            name = CHBString(sExpired);
            break;
        case 8:
            name = CHBString(sGeneral);
            break;
        case 2:
            name = CHBString(sMeBusy);
            break;
        case 3:
            name = CHBString(sNoResponse);
            break;
        case 7:
            name = CHBString(sNotAvailable);
            break;
        case 6:
            name = CHBString(sNotObtainable);
            break;
        case 4:
            name = CHBString(sServiceReject);
            break;
        default:
            name = CHBString(sUnkown2);
            break;
        }
        trace.info(sText4);
        trace.info(s16RetrievedStatusReport);
        if (trace.isEnabled(64))
            trace.debug(sFormat, report.m_number.c_str());
        if (trace.isEnabled(64))
            trace.debug(sStatus2, report.m_status, name.c_str());
        trace.info(sSendTime, report.m_submitTime.m_hour,
                   report.m_submitTime.m_minute, report.m_submitTime.m_second, report.m_submitTime.m_day,
                   report.m_submitTime.m_month, report.m_submitTime.m_year);
        trace.info(sDeliverTime, report.m_dischargeTime.m_hour,
                   report.m_dischargeTime.m_minute, report.m_dischargeTime.m_second, report.m_dischargeTime.m_day,
                   report.m_dischargeTime.m_month, report.m_dischargeTime.m_year);
        trace.info(sText4);
    }
}

void NADSmsPresentationController::entryChanged(const int &change, const int &storage, const int &index,
                                                const int &status, const CHBString &data, const CHBString &name)
{
    CHBTrace trace(&traceEntryChanged);
    CHBString changeName;
    CHBString statusName;
    switch (change) {
    case 3:
        changeName = CHBString(sDelete);
        break;
    case 0:
        changeName = CHBString(sIncoming);
        break;
    case 2:
        changeName = CHBString(sNew2);
        break;
    case 1:
        changeName = CHBString(sModify);
        break;
    case 4:
        changeName = CHBString(sNumberMatch);
        break;
    default:
        changeName = CHBString(sUnkown3);
        break;
    }
    switch (status) {
    case 2:
        statusName = sRead2;
        break;
    case 1:
        statusName = sUnread3;
        break;
    case 3:
        statusName = sSent2;
        break;
    case 4:
        statusName = sRead2;
        break;
    default:
        statusName = sUnkown3;
        break;
    }
    trace.info(sText5);
    trace.info(s12);
    if (trace.isEnabled(64))
        trace.debug(sSmsHasChanged, changeName.c_str());
    if (trace.isEnabled(64))
        trace.debug(sStorageIndexState, storage, &index, statusName.c_str());
    if (trace.isEnabled(64))
        trace.debug(sName2, name.c_str());
    if (trace.isEnabled(64))
        trace.debug(sPdu, data.c_str());
    trace.info(sText6);
}

void NADSmsPresentationController::responseList(const int &error, const CSmsItemList &items)
{
    CHBTrace trace(&traceResponseList);
    trace.info(sText5);
    if (trace.isEnabled(64))
        trace.debug(s13, items.count());
    trace.info(sPduListReceived);
    for (int i = 0; i < items.count(); ++i) {
        CSmsListItem item = items[i];
        trace.info(sText7);
        trace.info(sStorageIndexState2, item.m_storage, item.m_index, item.m_status);
        if (trace.isEnabled(64))
            trace.debug(sName3, item.m_name.c_str());
        if (trace.isEnabled(64))
            trace.debug(sPdu2, item.m_data.c_str());
        trace.info(sText7);
    }
    trace.info(sText6);
}

void NADSmsPresentationController::responseConnect(const CHBString &address, const CHBString &name, const int &service,
                                                   const int &result)
{
    CHBTrace trace(&traceResponseConnect);
    if (trace.isEnabled(64))
        trace.debug(s14ConnectServiceResultBtAddrBtName, result,
                    address.c_str(), name.c_str(), service);
}

void NADSmsPresentationController::responseDisconnect(const CHBString &address, const int &service, const int &result)
{
    CHBTrace trace(&traceResponseDisconnect);
    if (trace.isEnabled(64))
        trace.debug(s15DisonnectServiceResultBtAddrService, result, address.c_str(),
                    service);
}

void NADSmsPresentationController::serviceRequested(const CBluetoothServiceRequest &request)
{
    CHBTrace trace(&traceServiceRequested);
    CHBString name;
    switch (request.m_service) {
    case 2:
        name = CHBString(sHfp);
        break;
    case 4:
        name = CHBString(sSimap);
        break;
    case 64:
        name = CHBString(sOppClient);
        break;
    case 65536:
        name = CHBString(sOppServer);
        break;
    case 1024:
        name = CHBString(sStAudioSource);
        break;
    case 2048:
        name = CHBString(sStAudioSink);
        break;
    case 262144:
        name = CHBString(sStAudioSource);
        break;
    case 524288:
        name = CHBString(sStAudioSink);
        break;
    case 32:
        name = CHBString(sPhonebook);
        break;
    default:
        name.format(sServiceId, request.m_service);
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(sIncomingServiceRequestNameAddressServiceId, request.m_name.c_str(),
                    request.m_address.c_str(), name.c_str(), request.m_service);
    m_acceptor.accept(request);
}
