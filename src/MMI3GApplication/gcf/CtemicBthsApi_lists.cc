/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11SApiVersionC1Ev=0x08fca9dc _ZN11SApiVersionC1ERKS_=0x08fcc158 _ZN11SApiVersionD1Ev=0x08fcaa28 _ZN7CHBListIiEC1ERKS0_=0x080bbb08 _ZN7CHBListIiED1Ev=0x0804d504 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI13EBthsPinStateEC1ERKS1_=0x08839ca4 _ZN7CHBListI13EBthsPinStateED1Ev=0x08839378 _ZN7CHBListI13EBthsCategoryEC1ERKS1_=0x0882cb0c _ZN7CHBListI13EBthsCategoryED1Ev=0x0882c4b8 _ZN7CHBListI13EBthsCategoryEC1Ev=0x0882c4a0 _ZN7CHBListIS_IiEEC1ERKS1_=0x08fcc9c8 _ZN7CHBListIS_IiEED1Ev=0x08fcaa94 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceRespSWDLReadFile __asm__("d_09d783b4");
extern const CHBTraceInfo traceEventEmergencyNumbers __asm__("d_09d783fc");
extern const CHBTraceInfo traceEventAddressBookProfiles __asm__("d_09d7842c");
extern const CHBTraceInfo traceRespAddressBookResolve __asm__("d_09d78450");
extern const CHBTraceInfo traceRespAddressBookProfiles __asm__("d_09d78498");
extern const CHBTraceInfo traceRespAddressBookReadDetails __asm__("d_09d7851c");
extern const CHBTraceInfo traceEventSmsDeleted __asm__("d_09d7899c");
extern const CHBTraceInfo traceEventSmsPush __asm__("d_09d789a8");
extern const CHBTraceInfo traceRespSmsReadList __asm__("d_09d789b4");
extern const CHBTraceInfo traceOnEventVersion __asm__("d_09d78bdc");
extern const CHBTraceInfo traceOnRespVersion __asm__("d_09d78be8");
extern const CHBTraceInfo traceStartConnecting __asm__("d_09d78dbc");

extern const char sResult[] __asm__("s_099627d4");
extern const char sNameList[] __asm__("s_099639f0");
extern const char sNumberList[] __asm__("s_0996436c");
extern const char sIndexList[] __asm__("s_09964c50");
extern const char sTextList[] __asm__("s_09964c5c");
extern const char sServiceCenterList[] __asm__("s_09964c68");
extern const char sTimestampList[] __asm__("s_09964c78");
extern const char sZoneList[] __asm__("s_09964c88");
extern const char sStatusList[] __asm__("s_09964c94");
extern const char sRespSMSReadDetails3ErrorCannotCreateList[] __asm__("s_09964ca0");
extern const char sRespSMSReadDetails3ErrorAppendingValueToList[] __asm__("s_09964ce0");
extern const char sStorage[] __asm__("s_09964d28");
extern const char sRespSMSReadDetails3NotAbleToAppendFv[] __asm__("s_09964d30");
extern const char sEventSmsPush[] __asm__("s_09964ec8");
extern const char sEventSMSPUSH4NotAbleToAddStorage[] __asm__("s_09964edc");
extern const char sEventSMSPUSH4ErrorCannotCreateList[] __asm__("s_09964f14");
extern const char sEventSMSPUSH4ErrorAppendingValueToList[] __asm__("s_09964f50");
extern const char sEventSMSPUSH4NotAbleToAppendFv[] __asm__("s_09964f90");
extern const char sTypeList[] __asm__("s_09965b98");
extern const char sData[] __asm__("s_0996627c");
extern const char sPhonebook[] __asm__("s_09966428");
extern const char sUsed[] __asm__("s_0996674c");
extern const char sTotal[] __asm__("s_09966754");
extern const char sCategoryList[] __asm__("s_099668f8");
extern const char sEntryId[] __asm__("s_09966a08");
extern const char sHash[] __asm__("s_09967284");
extern const char sFirstName[] __asm__("s_0996728c");
extern const char sLastName[] __asm__("s_09967298");
extern const char sRespAddressBookProfileDontGotAGcfStruct[] __asm__("s_09967b08");
extern const char s02x[] __asm__("s_09968bd4");
extern const char sRespSWDLReadFileErrorAppendingData[] __asm__("s_09968bdc");
extern const char sPduList[] __asm__("s_09968c14");
extern const char sEventSMSPUSH3ErrorCannotCreateList[] __asm__("s_09968c20");
extern const char sEventSMSPUSH3ErrorAppendingValueToList[] __asm__("s_09968c5c");
extern const char sEventSMSPUSH3NotAbleToAppendFv[] __asm__("s_09968c9c");
extern const char sEventEmergencynumbers[] __asm__("s_09968cd4");
extern const char sEventEmergencyNumbersDontGotAGcfStruct[] __asm__("s_09968cf0");
extern const char sEventEmergencyNumbersErrorAppendingData[] __asm__("s_09968d30");
extern const char sRespAddressBookResolveResultD[] __asm__("s_09968d70");
extern const char sNumberName[] __asm__("s_09968d94");
extern const char sRespAddressBookResolveDontGotAGcfStruct[] __asm__("s_09968dbc");
extern const char sRespAddressBookResolveListsHaveNotSameSize[] __asm__("s_09968dfc");
extern const char sRespAddressBookResolveNotAbleToAddValue[] __asm__("s_09968e3c");
extern const char sRespAddressBookResolveNotAbleToAddFeatures[] __asm__("s_09968e80");
extern const char sEventProfileInfo[] __asm__("s_09968ec0");
extern const char sProfileIdList[] __asm__("s_09968ed8");
extern const char sImeiList[] __asm__("s_09968ee8");
extern const char sImsiList[] __asm__("s_09968ef4");
extern const char sHomeList[] __asm__("s_09968f00");
extern const char sMemList[] __asm__("s_09968f0c");
extern const char sAccessList[] __asm__("s_09968f18");
extern const char sRespAddressBookProfileVectorsHaveNotTheSameLength[] __asm__("s_09968f24");
extern const char sRespAddressBookProfileNotAbleToAddValue[] __asm__("s_09968f70");
extern const char sMax[] __asm__("d_09968fb0");
extern const char sRespAddressBookProfileNotAbleToAddFeatures[] __asm__("s_09968fb4");
extern const char sEventAbDetails[] __asm__("s_09968ff8");
extern const char sRespAddressBookReadDetailsDontGotAGcfStruct[] __asm__("s_0996900c");
extern const char sRespAddressBookReadDetailsErrorAppendingLists[] __asm__("s_09969050");
extern const char sRespAddressBookReadDetailsNumberTypeAndCategorySizeNot[] __asm__("s_09969094");
extern const char sRespAddressBookReadDetailsNotAbleToAddElements[] __asm__("s_099690ec");
extern const char sRespAddressBookReadDetailsErrorAppendingData[] __asm__("s_09969134");
extern const char sEventSMSPUSH2ErrorCannotCreateList[] __asm__("s_09969178");
extern const char sEventSMSPUSH2ErrorAppendingValueToList[] __asm__("s_099691b4");
extern const char sEventSMSPUSH2NotAbleToAppendFv[] __asm__("s_099691f4");
extern const char sEventSMSPUSH1ErrorCannotCreateList[] __asm__("s_0996922c");
extern const char sEventSMSPUSH1ErrorAppendingValueToList[] __asm__("s_09969268");
extern const char sEventSMSPUSH1NotAbleToAppendFv[] __asm__("s_099692a8");
extern const char sRespSMSReadDetails2ErrorCannotCreateList[] __asm__("s_099692e0");
extern const char sRespSMSReadDetails2ErrorAppendingValueToList[] __asm__("s_09969320");
extern const char sRespSMSReadDetails2NotAbleToAppendFv[] __asm__("s_09969368");
extern const char sRespSMSReadDetails1ErrorGettingGcfStructure[] __asm__("s_099693a4");
extern const char sRespSMSReadDetails1ErrorCreatingList[] __asm__("s_099693e8");
extern const char sRespSMSReadDetails1ErrorAppendingValueToList[] __asm__("s_09969424");
extern const char sRespSMSReadDetails1NotAbleToAppendFv[] __asm__("s_0996946c");
extern const char sOnEventVersionNoCallbackObject[] __asm__("s_099694a8");
extern const char sOnEventVersionGcfStructIsNull[] __asm__("s_099694dc");
extern const char sOnRespVersionNoCallbackObject[] __asm__("s_09969510");
extern const char sOnRespVersionGcfStructIsNull[] __asm__("s_09969544");
extern const char sTrustedIdList[] __asm__("s_09969578");
extern const char sRespAddressBookProfileVectorsHaveNotTheSameLength2[] __asm__("s_09969588");
extern const char sRespAddressBookProfileNotAbleToAddValue2[] __asm__("s_099695d4");
extern const char sRespAddressBookProfileNotAbleToAddFeatures2[] __asm__("s_09969618");
extern const char sStartConnectingSetConnectionInformation[] __asm__("s_09969658");
extern const char sStartConnectingOpenSACConnection[] __asm__("s_09969698");
extern const char sStartConnectingWarningNoListenerAvailableYet[] __asm__("s_099696cc");
extern const char sStartConnectingAddListener[] __asm__("s_09969714");
extern const char sStartConnectingRegisterToSSS[] __asm__("s_09969744");

int CtemicBthsApi::eventSmsDeleted(int storage, unsigned count, const CBthsIntList &indices)
{
    CHBTrace trace(&traceEventSmsDeleted);
    GCFStruct *gcf = 0;
    GCFFV *indexList = 0;
    GCFFV *textList = 0;
    gcf = createEvent(m_service.c_str(), sEventSmsPush);
    if (gcf) {
        int ok = 1;
        if (GCFStruct_InitListFV(&textList, sPduList) || GCFStruct_InitListFV(&indexList, sIndexList)) {
            trace.error(sEventSMSPUSH3ErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                if (GCFStruct_AppendIntListFV(indexList, listValue(indices, i))) {
                    trace.error(sEventSMSPUSH3ErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok || GCFStruct_AppendIdentFV(gcf, sStorage, bthsEnumName(bthsSmsStorageNames, storage))
            || GCFStruct_AppendFV(gcf, indexList) || GCFStruct_AppendFV(gcf, textList))
            trace.error(sEventSMSPUSH3NotAbleToAppendFv);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventSmsChanged(int storage, unsigned count, const CBthsIntList &indices,
                                   const CBthsStringList &texts, const CBthsStringList &names, const SSmsStatusList &states)
{
    CHBTrace trace(&traceEventSmsDeleted);
    GCFStruct *gcf = 0;
    GCFFV *indexList = 0;
    GCFFV *textList = 0;
    GCFFV *nameList = 0;
    GCFFV *stateList = 0;
    CHBString text;
    gcf = createEvent(m_service.c_str(), sEventSmsPush);
    if (gcf) {
        int ok = 1;
        if (GCFStruct_InitListFV(&indexList, sIndexList) || GCFStruct_InitListFV(&textList, sPduList)
            || GCFStruct_InitListFV(&nameList, sNameList) || GCFStruct_InitListFV(&stateList, sStatusList)) {
            trace.error(sEventSMSPUSH2ErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                if (GCFStruct_AppendIntListFV(indexList, listValue(indices, i))
                    || GCFStruct_AppendStringListFV(textList, texts[i].c_str())
                    || GCFStruct_AppendStringListFV(nameList, names[i].c_str())
                    || GCFStruct_AppendIdentListFV(stateList, bthsEnumName(bthsSmsStatusNames, listValue(states, i)))) {
                    trace.error(sEventSMSPUSH2ErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok || GCFStruct_AppendIdentFV(gcf, sStorage, bthsEnumName(bthsSmsStorageNames, storage))
            || GCFStruct_AppendFV(gcf, indexList) || GCFStruct_AppendFV(gcf, textList)
            || GCFStruct_AppendFV(gcf, nameList) || GCFStruct_AppendFV(gcf, stateList))
            trace.error(sEventSMSPUSH2NotAbleToAppendFv);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventSmsPush(int storage, unsigned count, const CBthsIntList &indices, const CBthsStringList &texts,
                                const SSmsStatusList &states)
{
    CHBTrace trace(&traceEventSmsDeleted);
    GCFStruct *gcf = 0;
    GCFFV *indexList = 0;
    GCFFV *textList = 0;
    GCFFV *stateList = 0;
    CHBString text;
    gcf = createEvent(m_service.c_str(), sEventSmsPush);
    if (gcf) {
        int ok = 1;
        if (GCFStruct_InitListFV(&indexList, sIndexList) || GCFStruct_InitListFV(&textList, sPduList)
            || GCFStruct_InitListFV(&stateList, sStatusList)) {
            trace.error(sEventSMSPUSH1ErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                if (GCFStruct_AppendIntListFV(indexList, listValue(indices, i))
                    || GCFStruct_AppendStringListFV(textList, texts[i].c_str())
                    || GCFStruct_AppendIdentListFV(stateList, bthsEnumName(bthsSmsStatusNames, listValue(states, i)))) {
                    trace.error(sEventSMSPUSH1ErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok || GCFStruct_AppendIdentFV(gcf, sStorage, bthsEnumName(bthsSmsStorageNames, storage))
            || GCFStruct_AppendFV(gcf, indexList) || GCFStruct_AppendFV(gcf, textList)
            || GCFStruct_AppendFV(gcf, stateList))
            trace.error(sEventSMSPUSH1NotAbleToAppendFv);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respSmsReadList(int storage, unsigned count, const CBthsIntList &indices,
                                   const CBthsStringList &texts, const CBthsStringList &names, const SSmsStatusList &states, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    GCFFV *indexList = 0;
    GCFFV *textList = 0;
    GCFFV *nameList = 0;
    GCFFV *stateList = 0;
    CHBString text;
    CHBTrace trace(&traceRespSmsReadList);
    gcf = getGCFfromObj(ref);
    if (gcf) {
        int ok = 1;
        if (GCFStruct_InitListFV(&indexList, sIndexList) || GCFStruct_InitListFV(&textList, sPduList)
            || GCFStruct_InitListFV(&nameList, sNameList) || GCFStruct_InitListFV(&stateList, sStatusList)) {
            trace.error(sRespSMSReadDetails2ErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                if (GCFStruct_AppendIntListFV(indexList, listValue(indices, i))
                    || GCFStruct_AppendStringListFV(textList, texts[i].c_str())
                    || GCFStruct_AppendStringListFV(nameList, names[i].c_str())
                    || GCFStruct_AppendIdentListFV(stateList, bthsEnumName(bthsSmsStatusNames, listValue(states, i)))) {
                    trace.error(sRespSMSReadDetails2ErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok || GCFStruct_AppendIdentFV(gcf, sStorage, bthsEnumName(bthsSmsStorageNames, storage))
            || GCFStruct_AppendFV(gcf, indexList) || GCFStruct_AppendFV(gcf, textList)
            || GCFStruct_AppendFV(gcf, nameList) || GCFStruct_AppendFV(gcf, stateList))
            trace.error(sRespSMSReadDetails2NotAbleToAppendFv);
        else
            return sendResultResp(result, &gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respSmsReadList(int storage, unsigned count, const CBthsIntList &indices,
                                   const CBthsStringList &texts, const SSmsStatusList &states, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    GCFFV *indexList = 0;
    GCFFV *textList = 0;
    GCFFV *stateList = 0;
    CHBString text;
    CHBTrace trace(&traceRespSmsReadList);
    gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespSMSReadDetails1ErrorGettingGcfStructure);
    else {
        int ok = 1;
        if (GCFStruct_InitListFV(&indexList, sIndexList) || GCFStruct_InitListFV(&textList, sPduList)
            || GCFStruct_InitListFV(&stateList, sStatusList)) {
            trace.error(sRespSMSReadDetails1ErrorCreatingList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                if (GCFStruct_AppendIntListFV(indexList, listValue(indices, i))
                    || GCFStruct_AppendStringListFV(textList, texts[i].c_str())
                    || GCFStruct_AppendIdentListFV(stateList, bthsEnumName(bthsSmsStatusNames, listValue(states, i)))) {
                    trace.error(sRespSMSReadDetails1ErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok || GCFStruct_AppendIdentFV(gcf, sStorage, bthsEnumName(bthsSmsStorageNames, storage))
            || GCFStruct_AppendFV(gcf, indexList) || GCFStruct_AppendFV(gcf, textList)
            || GCFStruct_AppendFV(gcf, stateList))
            trace.error(sRespSMSReadDetails1NotAbleToAppendFv);
        else
            return sendResultResp(result, &gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respAddressBookResolve(int count, const CBthsStringList &numbers, const CBthsStringList &names, int result,
                                          CtemicGcfRef *ref)
{
    CHBTrace trace(&traceRespAddressBookResolve);
    GCFStruct *gcf = 0;
    GCFFV *numberList = 0;
    GCFFV *nameList = 0;
    trace.info(sRespAddressBookResolveResultD, result);
    for (int i = 0; i < numbers.count(); i++)
        trace.info(sNumberName, numbers[i].c_str(), names[i].c_str());
    gcf = getGCFfromObj(ref);
    if (gcf) {
        if (GCFStruct_InitListFV(&nameList, sNameList) || GCFStruct_InitListFV(&numberList, sNumberList)) {
            trace.error(sRespAddressBookResolveDontGotAGcfStruct);
            return 0;
        }
        if (names.count() != numbers.count())
            trace.error(sRespAddressBookResolveListsHaveNotSameSize);
        else {
            for (int i = 0; i < names.count(); i++) {
                if (GCFStruct_AppendStringListFV(nameList, names[i].c_str()) || GCFStruct_AppendStringListFV(numberList, numbers[i].c_str())) {
                    trace.error(sRespAddressBookResolveNotAbleToAddValue);
                    return 0;
                }
            }
        }
        if (GCFStruct_AppendFV(gcf, numberList) || GCFStruct_AppendFV(gcf, nameList)) {
            trace.error(sRespAddressBookResolveNotAbleToAddFeatures);
            return 0;
        }
        return sendResultResp(result, &gcf);
    }
    trace.error(sRespAddressBookResolveDontGotAGcfStruct);
    if (gcf)
        freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respAddressBookProfiles(int result, CtemicGcfRef *ref, CBthsIntList ids, CBthsStringList imeis,
                                           CBthsStringList imsis, CBthsStringList names, CBthsIntList homes, CBthsIntList sizes, CBthsPinStateList pinStates, int used, int storages, int maxEntries)
{
    CHBTrace trace(&traceRespAddressBookProfiles);
    GCFStruct *gcf = 0;
    GCFFV *idList = 0;
    GCFFV *imeiList = 0;
    GCFFV *imsiList = 0;
    GCFFV *nameList = 0;
    GCFFV *homeList = 0;
    GCFFV *sizeList = 0;
    GCFFV *pinStateList = 0;
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventProfileInfo);
    else
        gcf = getGCFfromObj(ref);
    if (gcf) {
        if (GCFStruct_InitListFV(&idList, sProfileIdList) || GCFStruct_InitListFV(&imeiList, sImeiList)
            || GCFStruct_InitListFV(&imsiList, sImsiList) || GCFStruct_InitListFV(&nameList, sNameList)
            || GCFStruct_InitListFV(&homeList, sHomeList) || GCFStruct_InitListFV(&sizeList, sMemList)
            || GCFStruct_InitListFV(&pinStateList, sAccessList)) {
            trace.error(sRespAddressBookProfileDontGotAGcfStruct);
            return 0;
        }
        if (ids.count() != imeis.count() || ids.count() != imsis.count() || ids.count() != names.count()
            || ids.count() != homes.count() || ids.count() != sizes.count() || ids.count() != pinStates.count()) {
            trace.error(sRespAddressBookProfileVectorsHaveNotTheSameLength);
            return 0;
        }
        for (int i = 0; i < ids.count(); i++) {
            if (GCFStruct_AppendIntListFV(idList, ids[i])
                || GCFStruct_AppendStringListFV(imeiList, imeis[i].c_str())
                || GCFStruct_AppendStringListFV(imsiList, imsis[i].c_str())
                || GCFStruct_AppendStringListFV(nameList, names[i].c_str())
                || GCFStruct_AppendIntListFV(homeList, homes[i]) || GCFStruct_AppendIntListFV(sizeList, sizes[i])
                || GCFStruct_AppendIdentListFV(pinStateList, bthsEnumName(bthsPinStateNames, pinStates[i]))) {
                trace.error(sRespAddressBookProfileNotAbleToAddValue);
                return 0;
            }
        }
        if (GCFStruct_AppendIntFV(gcf, sUsed, used) || GCFStruct_AppendIntFV(gcf, sMax, storages)
            || GCFStruct_AppendIntFV(gcf, sTotal, maxEntries) || GCFStruct_AppendFV(gcf, idList)
            || GCFStruct_AppendFV(gcf, imeiList) || GCFStruct_AppendFV(gcf, imsiList)
            || GCFStruct_AppendFV(gcf, nameList) || GCFStruct_AppendFV(gcf, homeList)
            || GCFStruct_AppendFV(gcf, sizeList) || GCFStruct_AppendFV(gcf, pinStateList)) {
            trace.error(sRespAddressBookProfileNotAbleToAddFeatures);
            return 0;
        }
        if (!ref)
            return sendGCF(&gcf);
        else
            return sendResultResp(result, &gcf);
    }
    trace.error(sRespAddressBookProfileDontGotAGcfStruct);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respAddressBookProfiles(int result, CtemicGcfRef *ref, CBthsIntList ids, CBthsStringList imeis,
                                           CBthsStringList imsis, CBthsStringList names, CBthsIntList homes, CBthsIntList sizes, CBthsIntLists trustedIds, int used, int storages, int maxEntries)
{
    CHBTrace trace(&traceRespAddressBookProfiles);
    GCFStruct *gcf = 0;
    GCFFV *idList = 0;
    GCFFV *imeiList = 0;
    GCFFV *imsiList = 0;
    GCFFV *nameList = 0;
    GCFFV *homeList = 0;
    GCFFV *sizeList = 0;
    GCFFV *trustedList = 0;
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventProfileInfo);
    else
        gcf = getGCFfromObj(ref);
    if (gcf) {
        if (GCFStruct_InitListFV(&idList, sProfileIdList) || GCFStruct_InitListFV(&imeiList, sImeiList)
            || GCFStruct_InitListFV(&imsiList, sImsiList) || GCFStruct_InitListFV(&nameList, sNameList)
            || GCFStruct_InitListFV(&homeList, sHomeList) || GCFStruct_InitListFV(&sizeList, sMemList)
            || GCFStruct_InitListFV(&trustedList, sTrustedIdList)) {
            trace.error(sRespAddressBookProfileDontGotAGcfStruct);
            return 0;
        }
        if (ids.count() != imeis.count() || ids.count() != imsis.count() || ids.count() != names.count()
            || ids.count() != homes.count() || ids.count() != sizes.count() || ids.count() != trustedIds.count()) {
            trace.error(sRespAddressBookProfileVectorsHaveNotTheSameLength2);
            return 0;
        }
        for (int i = 0; i < ids.count(); i++) {
            if (GCFStruct_AppendIntListFV(idList, ids[i])
                || GCFStruct_AppendStringListFV(imeiList, imeis[i].c_str())
                || GCFStruct_AppendStringListFV(imsiList, imsis[i].c_str())
                || GCFStruct_AppendStringListFV(nameList, names[i].c_str())
                || GCFStruct_AppendIntListFV(homeList, homes[i]) || GCFStruct_AppendIntListFV(sizeList, sizes[i])
                || GCFStruct_AppendFVListFV(trustedList, createIntList(listValue(trustedIds, i)))) {
                trace.error(sRespAddressBookProfileNotAbleToAddValue2);
                return 0;
            }
        }
        if (GCFStruct_AppendIntFV(gcf, sUsed, used) || GCFStruct_AppendIntFV(gcf, sMax, storages)
            || GCFStruct_AppendIntFV(gcf, sTotal, maxEntries) || GCFStruct_AppendFV(gcf, idList)
            || GCFStruct_AppendFV(gcf, imeiList) || GCFStruct_AppendFV(gcf, imsiList)
            || GCFStruct_AppendFV(gcf, nameList) || GCFStruct_AppendFV(gcf, homeList)
            || GCFStruct_AppendFV(gcf, sizeList) || GCFStruct_AppendFV(gcf, trustedList)) {
            trace.error(sRespAddressBookProfileNotAbleToAddFeatures2);
            return 0;
        }
        if (!ref)
            return sendGCF(&gcf);
        else
            return sendResultResp(result, &gcf);
    }
    trace.error(sRespAddressBookProfileDontGotAGcfStruct);
    if (gcf)
        freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventAddressBookProfiles(CBthsIntList ids, CBthsStringList imeis, CBthsStringList imsis,
                                            CBthsStringList names, CBthsIntList homes, CBthsIntList sizes, CBthsPinStateList pinStates, int storages, int maxEntries)
{
    CHBTrace trace(&traceEventAddressBookProfiles);
    return respAddressBookProfiles(1, 0, ids, imeis, imsis, names, homes, sizes, pinStates, ids.count(), storages, maxEntries);
}

int CtemicBthsApi::eventAddressBookProfiles(CBthsIntList ids, CBthsStringList imeis, CBthsStringList imsis,
                                            CBthsStringList names, CBthsIntList homes, CBthsIntList sizes, CBthsIntLists trustedIds, int storages, int maxEntries)
{
    CHBTrace trace(&traceEventAddressBookProfiles);
    return respAddressBookProfiles(1, 0, ids, imeis, imsis, names, homes, sizes, trustedIds, ids.count(), storages, maxEntries);
}

int CtemicBthsApi::respAddressBookReadDetails(int id, int crc, int storage, CHBString firstName, CHBString lastName, int count,
                                              const CBthsStringList &numbers, const CBthsIntList &types,
                                              const SCategoryLists &categories, int result, CtemicGcfRef *ref)
{
    CHBTrace trace(&traceRespAddressBookReadDetails);
    GCFStruct *gcf = 0;
    GCFFV *numberList = 0;
    GCFFV *typeList = 0;
    GCFFV *categoryList = 0;
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventAbDetails);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespAddressBookReadDetailsDontGotAGcfStruct);
    else {
        if (GCFStruct_InitListFV(&numberList, sNumberList) || GCFStruct_InitListFV(&typeList, sTypeList)
            || GCFStruct_InitListFV(&categoryList, sCategoryList)) {
            trace.error(sRespAddressBookReadDetailsErrorAppendingLists);
            return 0;
        }
        if (numbers.count() != types.count() || numbers.count() != categories.count())
            trace.error(sRespAddressBookReadDetailsNumberTypeAndCategorySizeNot);
        else {
            GCFFV *category = 0;
            for (int i = 0; i < numbers.count(); i++) {
                category = createCategoryList(listValue(categories, i));
                if (GCFStruct_AppendIntListFV(typeList, types[i])
                    || GCFStruct_AppendFVListFV(categoryList, category)
                    || GCFStruct_AppendStringListFV(numberList, numbers[i].c_str()))
                    trace.error(sRespAddressBookReadDetailsNotAbleToAddElements);
            }
        }
        if (GCFStruct_AppendIntFV(gcf, sEntryId, id) || GCFStruct_AppendIntFV(gcf, sHash, crc)
            || GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, storage))
            || GCFStruct_AppendStringFV(gcf, sFirstName, firstName.c_str())
            || GCFStruct_AppendStringFV(gcf, sLastName, lastName.c_str()) || GCFStruct_AppendFV(gcf, numberList)
            || GCFStruct_AppendFV(gcf, typeList) || GCFStruct_AppendFV(gcf, categoryList))
            trace.error(sRespAddressBookReadDetailsErrorAppendingData);
        else if (ref)
            return sendResultResp(result, &gcf);
        else
            return sendGCF(&gcf);
    }
    if (gcf)
        freeGCF(&gcf);
    return 0;
}

GCFFV *CtemicBthsApi::createIntList(CBthsIntList values)
{
    GCFFV *list = 0;
    if (!GCFStruct_InitListFV(&list, 0)) {
        for (int i = 0; i < values.count(); i++) {
            if (GCFStruct_AppendIntListFV(list, listValue((const CBthsIntList &)values, i))) {
                GCFStruct_FreeFV(list);
                list = 0;
                break;
            }
        }
    }
    return list;
}

GCFFV *CtemicBthsApi::createCategoryList(CBthsCategoryList values)
{
    GCFFV *list = 0;
    if (!GCFStruct_InitListFV(&list, 0)) {
        for (int i = 0; i < values.count(); i++) {
            const char *name = bthsEnumName(bthsCategoryNames, listValue((const CBthsCategoryList &)values, i));
            if (name && GCFStruct_AppendIdentListFV(list, name)) {
                GCFStruct_FreeFV(list);
                list = 0;
                break;
            }
        }
    }
    return list;
}

CBthsCategoryList CtemicBthsApi::parseCategoryList(GCFFV *list, int max)
{
    int count = 0;
    int i = 0;
    CBthsCategoryList categories;
    categories.resize(0, EBthsCategory());
    if (!GCFFV_GetListSize(list, (unsigned *)&count)) {
        if (max < count)
            count = max;
        if (count) {
            GCFFV *item = (GCFFV *)list->value;
            if (item) {
                while (i < count) {
                    i++;
                    categories.append((EBthsCategory)bthsEnumValue(bthsCategoryNames, item->value));
                    item = item->next;
                    if (!item)
                        break;
                }
            }
        }
    }
    return categories;
}

void CtemicBthsApi::onEventVersion(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnEventVersion);
    SApiVersion version;
    if (!callback)
        trace.error(sOnEventVersionNoCallbackObject);
    else if (!gcf)
        trace.error(sOnEventVersionGcfStructIsNull);
    else if (getVersion(version, gcf))
        callback->onEventVersion(version);
}

void CtemicBthsApi::onRespVersion(BTHSAPI_CB_IF *callback, GCFStruct *gcf, int userData)
{
    CHBTrace trace(&traceOnRespVersion);
    SApiVersion version;
    if (!callback)
        trace.error(sOnRespVersionNoCallbackObject);
    else if (!gcf)
        trace.error(sOnRespVersionGcfStructIsNull);
    else if (getVersion(version, gcf))
        callback->onRespVersion(version, getErrorCode(gcf), userData);
}

void CtemicBthsApi::formatHex(char *text, const unsigned char *data, unsigned count)
{
    for (unsigned i = 0; i < count; i++) {
        hbSprintf(text, s02x, data[i]);
        text += 2;
    }
    *text = 0;
}

int CtemicBthsApi::respSWDLReadFile(const unsigned char *data, unsigned count, int result, CtemicGcfRef *ref)
{
    CHBTrace trace(&traceRespSWDLReadFile);
    GCFStruct *gcf = 0;
    gcf = getGCFfromObj(ref);
    if (gcf) {
        char *text = new char[count * 2 + 1];
        formatHex(text, data, count);
        if (!GCFStruct_AppendStringFV(gcf, sData, text) && !GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
            delete[] text;
            return sendGCF(&gcf);
        }
        trace.error(sRespSWDLReadFileErrorAppendingData);
        delete[] text;
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventEmergencyNumbers(CBthsStringList numbers)
{
    int ok = 1;
    CHBTrace trace(&traceEventEmergencyNumbers);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventEmergencynumbers);
    GCFFV *list = 0;
    if (!gcf)
        trace.error(sEventEmergencyNumbersDontGotAGcfStruct);
    else if (GCFStruct_InitListFV(&list, sNumberList))
        trace.error(sEventEmergencyNumbersDontGotAGcfStruct);
    else {
        for (int i = 0; i < numbers.count(); i++) {
            if (GCFStruct_AppendStringListFV(list, numbers[i].c_str()))
                ok = 0;
        }
        if (ok) {
            if (GCFStruct_AppendFV(gcf, list))
                trace.error(sEventEmergencyNumbersErrorAppendingData);
            else
                return sendGCF(&gcf);
        }
    }
    freeGCF(&gcf);
    return 0;
}

void CtemicBthsApi::startConnecting(const char *connection, CBthsListenerList &listeners)
{
    CHBTrace trace(&traceStartConnecting);
    trace.info(sStartConnectingSetConnectionInformation, connection);
    setConnectionType(connection);
    trace.info(sStartConnectingOpenSACConnection);
    init();
    if (listeners.count() == 0)
        trace.info(sStartConnectingWarningNoListenerAvailableYet);
    else {
        trace.info(sStartConnectingAddListener);
        for (int i = 0; i < listeners.count(); i++)
            addListener(listeners[i]);
        listeners.resize(0, 0);
    }
    trace.info(sStartConnectingRegisterToSSS);
    start();
}

int CtemicBthsApi::respSmsRead(int storage, unsigned count, const int *indexList, const SApiSms *messages, int result,
                               CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    GCFFV *indices = 0;
    GCFFV *texts = 0;
    GCFFV *serviceCenters = 0;
    GCFFV *names = 0;
    GCFFV *numbers = 0;
    GCFFV *timestamps = 0;
    GCFFV *zones = 0;
    GCFFV *states = 0;
    CHBString text;
    CHBTrace trace(&traceRespSmsReadList);
    gcf = getGCFfromObj(ref);
    if (gcf) {
        int ok = 1;
        if (GCFStruct_InitListFV(&indices, sIndexList) || GCFStruct_InitListFV(&texts, sTextList)
            || GCFStruct_InitListFV(&serviceCenters, sServiceCenterList) || GCFStruct_InitListFV(&names, sNameList)
            || GCFStruct_InitListFV(&numbers, sNumberList) || GCFStruct_InitListFV(&timestamps, sTimestampList)
            || GCFStruct_InitListFV(&zones, sZoneList) || GCFStruct_InitListFV(&states, sStatusList)) {
            trace.error(sRespSMSReadDetails3ErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                const int *index = indexList;
                index += i;
                if (GCFStruct_AppendIntListFV(indices, *index)
                    || GCFStruct_AppendStringListFV(timestamps, messages[i].timestamp.c_str())
                    || GCFStruct_AppendIntListFV(zones, messages[i].timezone)
                    || GCFStruct_AppendStringListFV(texts, messages[i].text.c_str())
                    || GCFStruct_AppendStringListFV(serviceCenters, messages[i].serviceCenter.c_str())
                    || GCFStruct_AppendStringListFV(names, messages[i].name.c_str())
                    || GCFStruct_AppendStringListFV(numbers, messages[i].number.c_str())
                    || GCFStruct_AppendIdentListFV(states, bthsEnumName(bthsSmsStatusNames, messages[i].status))) {
                    trace.error(sRespSMSReadDetails3ErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok || GCFStruct_AppendIdentFV(gcf, sStorage, bthsEnumName(bthsSmsStorageNames, storage))
            || GCFStruct_AppendFV(gcf, indices) || GCFStruct_AppendFV(gcf, texts)
            || GCFStruct_AppendFV(gcf, serviceCenters) || GCFStruct_AppendFV(gcf, names)
            || GCFStruct_AppendFV(gcf, numbers) || GCFStruct_AppendFV(gcf, timestamps)
            || GCFStruct_AppendFV(gcf, zones) || GCFStruct_AppendFV(gcf, states))
            trace.error(sRespSMSReadDetails3NotAbleToAppendFv);
        else
            return sendResultResp(result, &gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventSmsPush(int storage, unsigned count, const int *indexList, const SApiSms *messages)
{
    CHBTrace trace(&traceEventSmsPush);
    GCFStruct *gcf = 0;
    int ok = 1;
    GCFFV *indices = 0;
    GCFFV *texts = 0;
    GCFFV *serviceCenters = 0;
    GCFFV *names = 0;
    GCFFV *numbers = 0;
    GCFFV *timestamps = 0;
    GCFFV *zones = 0;
    GCFFV *states = 0;
    CHBString text;
    gcf = createEvent(m_service.c_str(), sEventSmsPush);
    if (gcf) {
        if (GCFStruct_AppendIdentFV(gcf, sStorage, bthsEnumName(bthsSmsStorageNames, storage))) {
            trace.error(sEventSMSPUSH4NotAbleToAddStorage);
            ok = 0;
        }
        if (GCFStruct_InitListFV(&indices, sIndexList) || GCFStruct_InitListFV(&texts, sTextList)
            || GCFStruct_InitListFV(&serviceCenters, sServiceCenterList) || GCFStruct_InitListFV(&names, sNameList)
            || GCFStruct_InitListFV(&numbers, sNumberList) || GCFStruct_InitListFV(&timestamps, sTimestampList)
            || GCFStruct_InitListFV(&zones, sZoneList) || GCFStruct_InitListFV(&states, sStatusList)) {
            trace.error(sEventSMSPUSH4ErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                const int *index = indexList;
                index += i;
                if (GCFStruct_AppendIntListFV(indices, *index)
                    || GCFStruct_AppendStringListFV(timestamps, messages[i].timestamp.c_str())
                    || GCFStruct_AppendIntListFV(zones, messages[i].timezone)
                    || GCFStruct_AppendStringListFV(texts, messages[i].text.c_str())
                    || GCFStruct_AppendStringListFV(serviceCenters, messages[i].serviceCenter.c_str())
                    || GCFStruct_AppendStringListFV(names, messages[i].name.c_str())
                    || GCFStruct_AppendStringListFV(numbers, messages[i].number.c_str())
                    || GCFStruct_AppendIdentListFV(states, bthsEnumName(bthsSmsStatusNames, messages[i].status))) {
                    trace.error(sEventSMSPUSH4ErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok || GCFStruct_AppendFV(gcf, indices) || GCFStruct_AppendFV(gcf, texts)
            || GCFStruct_AppendFV(gcf, serviceCenters) || GCFStruct_AppendFV(gcf, names)
            || GCFStruct_AppendFV(gcf, numbers) || GCFStruct_AppendFV(gcf, timestamps)
            || GCFStruct_AppendFV(gcf, zones) || GCFStruct_AppendFV(gcf, states))
            trace.error(sEventSMSPUSH4NotAbleToAppendFv);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}
