/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 _ZN13CCombiVersionC1ERKS_=0x09171030 _ZN13CCombiVersionD1Ev=0x09171050 _ZN17CDriveInformationC1ERKS_=0x08f6fc68 _ZN17CDriveInformationD1Ev=0x08f6fbb8 _ZN14CDmsStringListC1ERKS_=0x0806c508 _ZN14CDmsStringListD1Ev=0x0804d4b0 _ZN7CHBListIiEC1ERKS0_=0x080bbb08 _ZN7CHBListI13CPhoneVersionEC1ERKS1_=0x08941fc4 _ZN7CHBListI13CPhoneVersionED1Ev=0x084a65b4 _ZThn100_N38CEngineeringAccessPresCtrlVersionInfos12processEventERK32CSPHDataDisplayNotificationEvent=0x08951f8c _ZThn116_N38CEngineeringAccessPresCtrlVersionInfos12processEventERK31CSPSwdlDevCtrlNotificationEvent=0x08952a6c _ZThn132_N38CEngineeringAccessPresCtrlVersionInfos12processEventERK35CSPAudioManagementNotificationEvent=0x089517c8 _ZThn148_N38CEngineeringAccessPresCtrlVersionInfos12processEventERK32CSGDriveControlNotificationEvent=0x08951de4 _ZThn164_N38CEngineeringAccessPresCtrlVersionInfos12processEventERK32CSPHBthsHmiCtrlNotificationEvent=0x08951ac0 _ZThn180_N38CEngineeringAccessPresCtrlVersionInfos12processEventERK32CDiagnoseSpeechNotificationEvent=0x08951648 _ZThn196_N38CEngineeringAccessPresCtrlVersionInfos12processEventERK37CSGVersionInfoClientNotificationEvent=0x08952e04 _ZN7CHBListIiED1Ev=0x0804d504 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CEngineeringAccessPresCtrlVersionInfos.h"

extern const CHBTraceInfo traceProcessDiagnoseSpeechEvent __asm__("d_09d04da4");
extern const CHBTraceInfo traceProcessAudioManagementEvent __asm__("d_09d04d8c");
extern const CHBTraceInfo traceProcessBthsEvent __asm__("d_09d04db0");
extern const CHBTraceInfo traceProcessDriveControlEvent __asm__("d_09d04dbc");
extern const CHBTraceInfo traceProcessDataDisplayEvent __asm__("d_09d04dc8");
extern const CHBTraceInfo traceProcessSwdlDevCtrlEvent __asm__("d_09d04d98");
extern const CHBTraceInfo traceProcessVersionInfoClientEvent __asm__("d_09d04d80");
extern const char sBoschAm[] __asm__("s_096e5608");
extern const char sBoschOem[] __asm__("s_096e5614");
extern const char sHarmanBecker[] __asm__("s_096e5620");
extern const char sSiemensVdo[] __asm__("s_096e5630");
extern const char sMotoMeter[] __asm__("s_096e563c");
extern const char sNokia[] __asm__("s_096e5648");
extern const char sMagnetiMarelli[] __asm__("s_096e5650");
extern const char sUndefined[] __asm__("s_096e5660");
extern const char sNoInfo[] __asm__("s_096e566c");
extern const char sGermany[] __asm__("s_096e5674");
extern const char sUsa[] __asm__("s_096e567c");
extern const char sCanada[] __asm__("s_096e5680");
extern const char sUnitedKingdom[] __asm__("s_096e5688");
extern const char sAustralia[] __asm__("s_096e5698");
extern const char sJapan[] __asm__("s_096e56a4");
extern const char sRestOfWorld[] __asm__("s_096e56ac");
extern const char sLeftHandKm[] __asm__("s_096e56bc");
extern const char sRightHandKm[] __asm__("s_096e56cc");
extern const char sLeftHandMi[] __asm__("s_096e56dc");
extern const char sRightHandMi[] __asm__("s_096e56ec");
extern const char sGerman[] __asm__("s_096e56fc");
extern const char sEnglish[] __asm__("s_096e5704");
extern const char sFrench[] __asm__("s_096e570c");
extern const char sItalian[] __asm__("s_096e5714");
extern const char sSpanish[] __asm__("s_096e571c");
extern const char sPortuguese[] __asm__("s_096e5724");
extern const char s1[] __asm__("s_096e5730");
extern const char s2[] __asm__("s_096e5734");
extern const char s4[] __asm__("s_096e5738");
extern const char s8[] __asm__("s_096e573c");
extern const char s16[] __asm__("s_096e5740");
extern const char s24[] __asm__("s_096e5744");
extern const char s9999[] __asm__("s_096e5748");
extern const char sFormat[] __asm__("s_096e5750");
extern const char s99[] __asm__("s_096e5758");
extern const char sFormat2[] __asm__("s_096e575c");
extern const char s20[] __asm__("s_096e5760");
extern const char s19[] __asm__("s_096e5768");
extern const char s99992[] __asm__("s_096e5770");
extern const char sGetUpdIdDriveInformation[] __asm__("s_096e5b58");
extern const char sSdsDialogVersion[] __asm__("s_096e5a70");
extern const char sGetValidDataFromDiagnoseSpeechHbsi[] __asm__("s_096e5a8c");
extern const char sCouldNotGetValidDataFromDiagnoseSpeech[] __asm__("s_096e5abc");
extern const char sText[] __asm__("s_096e5b74");
extern const char sGotAnUnexpectedEvent[] __asm__("s_096e5b7c");
extern const char sGotEventWithUpdIdResponseAudioTableVersion[] __asm__("s_096e5b98");
extern const char sVersion[] __asm__("s_096e5bc8");
extern const char sAudioTableVersion[] __asm__("s_096e5bd4");
extern const char sNotAvailable[] __asm__("s_096e5bec");
extern const char sDate[] __asm__("s_096e5bfc");
extern const char sAudioTableDate[] __asm__("s_096e5c04");
extern const char sState[] __asm__("s_096e5c1c");
extern const char sAudioTableState[] __asm__("s_096e5c24");
extern const char sAuthor[] __asm__("s_096e5c3c");
extern const char sAudioTableAuthor[] __asm__("s_096e5c48");
extern const char sDateImported[] __asm__("s_096e5c60");
extern const char sAudioTableDateImported[] __asm__("s_096e5c70");
extern const char sBthsInfo[] __asm__("s_096e5c90");
extern const char sSerialNumber[] __asm__("s_096e5c9c");
extern const char sSystemName[] __asm__("s_096e5cac");
extern const char sHwVersionNumber[] __asm__("s_096e5cb8");
extern const char sHwNumber[] __asm__("s_096e5ccc");
extern const char sSwVersion[] __asm__("s_096e5cd8");
extern const char sSparePartNumber[] __asm__("s_096e5ce4");
extern const char sHandsetName[] __asm__("s_096e5cf8");
extern const char sBthsInfo1IsNotAvailable[] __asm__("s_096e5d08");
extern const char sNoDataAvailable[] __asm__("s_096e5d28");
extern const char sDvdDriveVersion[] __asm__("s_096e5d3c");
extern const char sDvdDriveVersionIsNotAvailable[] __asm__("s_096e5d54");
extern const char sGetDataDisplayVersion[] __asm__("s_096e5d78");
extern const char sSetCombiVersionData[] __asm__("s_096e5d90");
extern const char sDataNotOk[] __asm__("s_096e5da8");
extern const char sRequestReadStringMainUnitVersionIsNotAvailable[] __asm__("s_096e5f10");
extern const char sProccessEventGotEventWithUpdIdResponseGetVersionsForDevice[] __asm__("s_096e5f6c");
extern const char sText2[] __asm__("s_096e5fd8");
extern const char sText3[] __asm__("s_096e5fdc");
extern const char sMuImageVersions[] __asm__("s_096e5fe0");
extern const char sRequestReadStringVersionsForDeviceIsPendingOrNotReadyPlease[] __asm__("s_096e5ff8");
extern const char sRequestReadStringVersionsForDeviceIsNotAvailable[] __asm__("s_096e608c");
extern const char sGetEventForVersionInfoWithDataOk[] __asm__("s_096e60ec");
extern const char sGsmVersion[] __asm__("s_096e6114");
extern const char sProcessEventSomethingWrongBecauseTheStateIs[] __asm__("s_096e6128");

class CSPHDataDisplayNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPSwdlDevCtrlNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPAudioManagementNotificationEvent : public CEngineeringNotificationEvent {
};

class CSGDriveControlNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPHBthsHmiCtrlNotificationEvent : public CEngineeringNotificationEvent {
};

class CDiagnoseSpeechNotificationEvent : public CEngineeringNotificationEvent {
};

class CSGVersionInfoClientNotificationEvent : public CEngineeringNotificationEvent {
};

char *hbItoa(int value, char *text, int radix) __asm__("FUN_08049e18");

CHBString CEngineeringAccessPresCtrlVersionInfos::manufacturerName(const CCombiVersion &version)
{
    switch (version.m_manufacturer) {
    case 1:
        return sBoschAm;
    case 2:
        return sBoschOem;
    case 3:
        return sHarmanBecker;
    case 4:
        return sSiemensVdo;
    case 5:
        return sMotoMeter;
    case 6:
        return sNokia;
    case 7:
        return sMagnetiMarelli;
    default:
        return sUndefined;
    }
}

CHBString CEngineeringAccessPresCtrlVersionInfos::countryName(const CCombiVersion &version)
{
    switch (version.m_country) {
    case 1:
        return sNoInfo;
    case 2:
        return sGermany;
    case 3:
        return sUsa;
    case 4:
        return sCanada;
    case 5:
        return sUnitedKingdom;
    case 6:
        return sAustralia;
    case 7:
        return sJapan;
    case 8:
        return sRestOfWorld;
    default:
        return sUndefined;
    }
}

CHBString CEngineeringAccessPresCtrlVersionInfos::variantName(const CCombiVersion &version)
{
    switch (version.m_variant) {
    case 1:
        return sNoInfo;
    case 2:
        return sLeftHandKm;
    case 3:
        return sRightHandKm;
    case 4:
        return sLeftHandMi;
    case 5:
        return sRightHandMi;
    default:
        return sUndefined;
    }
}

CHBString CEngineeringAccessPresCtrlVersionInfos::languageName(const CCombiVersion &version)
{
    switch (version.m_language) {
    case 1:
        return sNoInfo;
    case 2:
        return sGerman;
    case 3:
        return sEnglish;
    case 4:
        return sFrench;
    case 5:
        return sItalian;
    case 6:
        return sSpanish;
    case 7:
        return sPortuguese;
    default:
        return sUndefined;
    }
}

CHBString CEngineeringAccessPresCtrlVersionInfos::memorySize(const CCombiVersion &version)
{
    switch (version.m_memory) {
    case 1:
        return s1;
    case 2:
        return s2;
    case 3:
        return s4;
    case 4:
        return s8;
    case 5:
        return s16;
    case 6:
        return s24;
    default:
        return sUndefined;
    }
}

CHBString CEngineeringAccessPresCtrlVersionInfos::softwareVersion(const CCombiVersion &version)
{
    CHBString text;
    signed char major = version.m_softwareMajor;
    signed char minor = version.m_softwareMinor;
    bool valid = major >= 0 && minor >= 0;
    if (!valid)
        return s9999;
    text.format(sFormat, major, minor);
    return text;
}

CHBString CEngineeringAccessPresCtrlVersionInfos::productionWeek(const CCombiVersion &version)
{
    CHBString text;
    signed char week = version.m_week;
    if (!(week >= 1 && week <= 53))
        return s99;
    text.format(sFormat2, week);
    return text;
}

CHBString CEngineeringAccessPresCtrlVersionInfos::productionYear(const CCombiVersion &version)
{
    CHBString text;
    signed char year = version.m_year;
    if (year >= 0 && year <= 50)
        text.format(s20, year);
    else if (year >= 51 && year <= 99)
        text.format(s19, year);
    else
        return s99992;
    return text;
}

void CEngineeringAccessPresCtrlVersionInfos::processEvent(const CDiagnoseSpeechNotificationEvent &event)
{
    CHBTrace trace(&traceProcessDiagnoseSpeechEvent);
    switch (event.m_id) {
    case 0xc0000004: {
        trace.info(sGetUpdIdDriveInformation);
        const CHBString version(mDiagnoseSpeechProxyPtr->getDialogVersion(m_60));
        if (trace.isEnabled(64))
            trace.debug(sSdsDialogVersion, version.c_str());
        if (m_60 == 2) {
            if (trace.isEnabled(64))
                trace.debug(sGetValidDataFromDiagnoseSpeechHbsi, version.c_str());
            m_listener->responseReadString(1, 0x100c, version, 0);
        } else {
            trace.info(sCouldNotGetValidDataFromDiagnoseSpeech);
            m_listener->responseReadString(1, 0x100c, sText, 6);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlVersionInfos::processEvent(const CSPAudioManagementNotificationEvent &event)
{
    CHBTrace trace(&traceProcessAudioManagementEvent);
    CHBList<char> buffer;
    switch (event.m_id) {
    case 0x80000000: {
        trace.info(sGotEventWithUpdIdResponseAudioTableVersion);
        int state;
        const CHBString version = mSPAudioManagementProxyPtr->getTableVersion(state);
        hbBufferAppend(&buffer, sVersion);
        if (state == 2) {
            if (trace.isEnabled(64))
                trace.debug(sAudioTableVersion, version.c_str());
            hbBufferAppend(&buffer, version);
        } else {
            hbBufferAppend(&buffer, sNotAvailable);
        }
        const CHBString date = mSPAudioManagementProxyPtr->getTableDate(state);
        hbBufferAppend(&buffer, sDate);
        if (state == 2) {
            if (trace.isEnabled(64))
                trace.debug(sAudioTableDate, date.c_str());
            hbBufferAppend(&buffer, date);
        } else {
            hbBufferAppend(&buffer, sNotAvailable);
        }
        const CHBString tableState = mSPAudioManagementProxyPtr->getTableState(state);
        hbBufferAppend(&buffer, sState);
        if (state == 2) {
            if (trace.isEnabled(64))
                trace.debug(sAudioTableState, tableState.c_str());
            hbBufferAppend(&buffer, tableState);
        } else {
            hbBufferAppend(&buffer, sNotAvailable);
        }
        const CHBString author = mSPAudioManagementProxyPtr->getTableAuthor(state);
        hbBufferAppend(&buffer, sAuthor);
        if (state == 2) {
            if (trace.isEnabled(64))
                trace.debug(sAudioTableAuthor, author.c_str());
            hbBufferAppend(&buffer, author);
        } else {
            hbBufferAppend(&buffer, sNotAvailable);
        }
        const CHBString importDate = mSPAudioManagementProxyPtr->getTableImportDate(state);
        hbBufferAppend(&buffer, sDateImported);
        if (state == 2) {
            if (trace.isEnabled(64))
                trace.debug(sAudioTableDateImported, importDate.c_str());
            hbBufferAppend(&buffer, importDate);
        } else {
            hbBufferAppend(&buffer, sNotAvailable);
        }
        hbBufferTerminate(&buffer);
        m_listener->responseReadBuffer(1, 0x1008, buffer, 0);
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlVersionInfos::processEvent(const CSPHBthsHmiCtrlNotificationEvent &event)
{
    CHBTrace trace(&traceProcessBthsEvent);
    CHBList<char> buffer;
    switch (event.m_id) {
    case 0xc0000001:
        trace.info(sBthsInfo);
        if (event.m_proxy == (int)mSPHBthsHmiCtrlProxy1Ptr) {
            const CBthsInfo &info = ((const CSPHBthsHmiCtrlProxy *)event.m_proxy)->getBthsInfo(m_60);
            if (m_60 == 2) {
                hbBufferAppend(&buffer, sSerialNumber);
                hbBufferAppend(&buffer, info.m_serialNumber);
                hbBufferAppend(&buffer, sSystemName);
                hbBufferAppend(&buffer, info.m_systemName);
                hbBufferAppend(&buffer, sHwVersionNumber);
                hbBufferAppend(&buffer, info.m_hardwareVersion);
                hbBufferAppend(&buffer, sHwNumber);
                hbBufferAppend(&buffer, info.m_hardwareNumber);
                hbBufferAppend(&buffer, sSwVersion);
                hbBufferAppend(&buffer, info.m_softwareVersion);
                hbBufferAppend(&buffer, sSparePartNumber);
                hbBufferAppend(&buffer, info.m_sparePartNumber);
                hbBufferAppend(&buffer, sHandsetName);
                hbBufferAppend(&buffer, info.m_handsetName);
                hbBufferTerminate(&buffer);
                m_listener->responseReadBuffer(1, 0x100a, buffer, 0);
            } else {
                trace.info(sBthsInfo1IsNotAvailable);
                hbBufferAppend(&buffer, sNoDataAvailable);
                hbBufferTerminate(&buffer);
                m_listener->responseReadBuffer(1, 0x100a, buffer, 6);
            }
        }
        if (event.m_proxy == (int)mSPHBthsHmiCtrlProxy2Ptr) {
            const CBthsInfo &info = ((const CSPHBthsHmiCtrlProxy *)event.m_proxy)->getBthsInfo(m_60);
            if (m_60 == 2) {
                hbBufferAppend(&buffer, sSerialNumber);
                hbBufferAppend(&buffer, info.m_serialNumber);
                hbBufferAppend(&buffer, sSystemName);
                hbBufferAppend(&buffer, info.m_systemName);
                hbBufferAppend(&buffer, sHwVersionNumber);
                hbBufferAppend(&buffer, info.m_hardwareVersion);
                hbBufferAppend(&buffer, sHwNumber);
                hbBufferAppend(&buffer, info.m_hardwareNumber);
                hbBufferAppend(&buffer, sSwVersion);
                hbBufferAppend(&buffer, info.m_softwareVersion);
                hbBufferAppend(&buffer, sSparePartNumber);
                hbBufferAppend(&buffer, info.m_sparePartNumber);
                hbBufferAppend(&buffer, sHandsetName);
                hbBufferAppend(&buffer, info.m_handsetName);
                hbBufferTerminate(&buffer);
                m_listener->responseReadBuffer(1, 0x100b, buffer, 0);
            } else {
                trace.info(sBthsInfo1IsNotAvailable);
                hbBufferAppend(&buffer, sNoDataAvailable);
                hbBufferTerminate(&buffer);
                m_listener->responseReadBuffer(1, 0x100b, buffer, 6);
            }
        }
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlVersionInfos::processEvent(const CSGDriveControlNotificationEvent &event)
{
    CHBTrace trace(&traceProcessDriveControlEvent);
    CHBList<char> buffer;
    switch (event.m_id) {
    case 0xc0000003: {
        trace.info(sGetUpdIdDriveInformation);
        CDriveInformation information(mSGDriveControlProxyPtr->getDriveInformation(m_60));
        if (m_60 == 2) {
            CHBString version(information.m_version);
            if (trace.isEnabled(64))
                trace.debug(sDvdDriveVersion, version.c_str());
            hbBufferAppend(&buffer, version);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, 0x1009, buffer, 0);
        } else {
            trace.info(sDvdDriveVersionIsNotAvailable);
            hbBufferAppend(&buffer, sNoDataAvailable);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, 0x1009, buffer, 6);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlVersionInfos::processEvent(const CSPHDataDisplayNotificationEvent &event)
{
    CHBTrace trace(&traceProcessDataDisplayEvent);
    CHBList<char> buffer;
    switch (event.m_id) {
    case 0xc0000001: {
        trace.info(sGetDataDisplayVersion);
        CCombiVersion version(mSPHDataDisplayProxyPtr->getCombiVersion(m_60));
        if (m_60 == 2) {
            trace.info(sSetCombiVersionData);
            hbBufferAppend(&buffer, manufacturerName(version));
            hbBufferAppend(&buffer, productionWeek(version));
            hbBufferAppend(&buffer, productionYear(version));
            hbBufferAppend(&buffer, version.m_partNumber);
            hbBufferAppend(&buffer, countryName(version));
            hbBufferAppend(&buffer, variantName(version));
            hbBufferAppend(&buffer, languageName(version));
            hbBufferAppend(&buffer, softwareVersion(version));
            hbBufferAppend(&buffer, version.m_hardwareMajor);
            hbBufferAppend(&buffer, version.m_hardwareMinor);
            hbBufferAppend(&buffer, memorySize(version));
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, 1, buffer, 0);
        } else {
            trace.info(sDataNotOk);
            hbBufferAppend(&buffer, sDataNotOk);
            hbBufferAppend(&buffer, sDataNotOk);
            hbBufferAppend(&buffer, sDataNotOk);
            hbBufferAppend(&buffer, sDataNotOk);
            hbBufferAppend(&buffer, sDataNotOk);
            hbBufferAppend(&buffer, sDataNotOk);
            hbBufferAppend(&buffer, sDataNotOk);
            hbBufferAppend(&buffer, sDataNotOk);
            hbBufferAppend(&buffer, (signed char)-1);
            hbBufferAppend(&buffer, (signed char)-1);
            hbBufferAppend(&buffer, sDataNotOk);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, 1, buffer, 6);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlVersionInfos::processEvent(const CSPSwdlDevCtrlNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSwdlDevCtrlEvent);
    CHBString version;
    switch (event.m_id) {
    case 0x80000007: {
        int state;
        const CHBString mainUnitVersion(mSPSwdlDevCtrlProxyPtr->getMainUnitVersion(state));
        if (state == 2) {
            version = mainUnitVersion.c_str();
            m_listener->responseReadString(1, 0x1006, version, 0);
        } else {
            trace.info(sRequestReadStringMainUnitVersionIsNotAvailable);
            m_listener->responseReadString(1, 0x1006, sText, 4);
        }
        break;
    }
    case 0x8000000b: {
        trace.info(sProccessEventGotEventWithUpdIdResponseGetVersionsForDevice);
        int state;
        int deviceVersions = mSPSwdlDevCtrlProxyPtr->getDeviceVersions(state);
        if (state == 2) {
            if (deviceVersions == 4) {
                int namesState;
                CDmsStringList names = mSPSwdlDevCtrlProxyPtr->getImageNames(namesState);
                int versionsState;
                CHBList<int> versions = mSPSwdlDevCtrlProxyPtr->getImageVersions(versionsState);
                if (namesState == 2 && versionsState == 2) {
                    version.truncate(0);
                    for (unsigned char i = 0; i < names.count() && i < versions.count(); ++i) {
                        char number[12];
                        version += names[i];
                        version += sText2;
                        version += hbItoa(versions[i], number, 10);
                        if (i != names.count() - 1)
                            version += sText3;
                    }
                    trace.info(sMuImageVersions, version.c_str());
                }
                m_listener->responseReadString(1, 0x1011, version, 0);
            } else {
                trace.info(sRequestReadStringVersionsForDeviceIsPendingOrNotReadyPlease);
                m_listener->responseReadString(1, 0x1011, sText, 4);
            }
        } else {
            trace.info(sRequestReadStringVersionsForDeviceIsNotAvailable);
            m_listener->responseReadString(1, 0x1011, sText, 4);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlVersionInfos::processEvent(const CSGVersionInfoClientNotificationEvent &event)
{
    CHBTrace trace(&traceProcessVersionInfoClientEvent);
    switch (event.m_id) {
    case 0x80000000: {
        int state;
        CHBList<CPhoneVersion> versions(mSGVersionInfoClientProxyPtr->getPhoneVersions(state));
        CHBString version;
        if (state == 2) {
            trace.info(sGetEventForVersionInfoWithDataOk);
            unsigned char count = versions.count();
            for (unsigned char i = 0; i < count; ++i) {
                const CPhoneVersion &phone = versions[i];
                if (phone.m_type == 1) {
                    version = phone.m_version;
                    if (trace.isEnabled(64))
                        trace.debug(sGsmVersion, version.c_str());
                }
            }
            m_listener->responseReadString(1, 0x100f, version, 0);
        } else {
            trace.warning(sProcessEventSomethingWrongBecauseTheStateIs);
            m_listener->responseReadString(1, 0x100f, version, 4);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        break;
    }
}
