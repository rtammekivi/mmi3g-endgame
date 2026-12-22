/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN20SApiAddressBookEntryC1Ev=0x08fcab38 _ZN20SApiAddressBookEntryC1ERKS_=0x08fccdbc _ZN20SApiAddressBookEntryD1Ev=0x08fcaaec _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListIiEC1Ei=0x08069378 _ZN7CHBListIS_I13EBthsCategoryEEC1Ei=0x08fcc0e8 _ZN7CHBListIS_I13EBthsCategoryEED1Ev=0x0882c4e0 _ZN7CHBListIiED1Ev=0x0804d504 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI13EBthsCategoryED1Ev=0x0882c4b8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN12CtemicGcfRefC1EP9GCFStruct=0x08fd14c4 */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceOnAddressBookModifyEntry __asm__("d_09d784c8");
extern const CHBTraceInfo traceOnAddressBookCreateEntry __asm__("d_09d784e0");
extern const CHBTraceInfo traceGetVersion __asm__("d_09d78bd0");
extern const CHBTraceInfo traceRespGetCallList __asm__("d_09d78c24");

extern const char sResult[] __asm__("s_099627d4");
extern const char sNameList[] __asm__("s_099639f0");
extern const char sEventCalllist[] __asm__("s_099642ec");
extern const char sRespGetCallListDontGotAGcfStruct[] __asm__("s_09964300");
extern const char sCallIdList[] __asm__("s_0996433c");
extern const char sCallStateList[] __asm__("s_0996434c");
extern const char sCallTypeList[] __asm__("s_0996435c");
extern const char sNumberList[] __asm__("s_0996436c");
extern const char sNumberTypeList[] __asm__("s_09964378");
extern const char sConferenceList[] __asm__("s_0996438c");
extern const char sDurationList[] __asm__("s_0996439c");
extern const char sRespGetCallListErrorCannotCreateList[] __asm__("s_099643ac");
extern const char sRespGetCallListErrorAppendingValueToList[] __asm__("s_099643e8");
extern const char sCalltypeUndefined[] __asm__("s_09964428");
extern const char sCalltypeNormal[] __asm__("s_0996443c");
extern const char sCalltypeEmergency[] __asm__("s_0996444c");
extern const char sRespGetCallListErrorAppendingList[] __asm__("s_09964460");
extern const char sRespGetCallListErrorAppendingResultErrorCode[] __asm__("s_09964498");
extern const char sTypeList[] __asm__("s_09965b98");
extern const char sPhonebook[] __asm__("s_09966428");
extern const char sCategoryList[] __asm__("s_099668f8");
extern const char sEntryId[] __asm__("s_09966a08");
extern const char sHash[] __asm__("s_09967284");
extern const char sFirstName[] __asm__("s_0996728c");
extern const char sLastName[] __asm__("s_09967298");
extern const char sProtocol[] __asm__("s_099698fc");
extern const char sGetVersionNotAbleToGetProtocoll[] __asm__("s_09969908");
extern const char sHwNum[] __asm__("s_09969940");
extern const char sHwVer[] __asm__("s_09969948");
extern const char sSwNum[] __asm__("s_09969950");
extern const char sSwVer[] __asm__("s_09969958");
extern const char sGetVersionNotAbleToGetVersions[] __asm__("s_09969960");
extern const char sSysName[] __asm__("s_09969994");
extern const char sSerNum[] __asm__("s_099699a0");
extern const char sSparePartNum[] __asm__("s_099699a8");
extern const char sInfo[] __asm__("s_099699b8");
extern const char sGetVersionNotAbleToGetInfos[] __asm__("s_099699c0");
extern const char sModId[] __asm__("s_099699f4");
extern const char sModName[] __asm__("s_099699fc");
extern const char sAppVer[] __asm__("s_09969a08");
extern const char sGetVersionNotAbleToParseForLists[] __asm__("s_09969a10");
extern const char sGetVersionNotAbleToGetSizeOf[] __asm__("s_09969a48");
extern const char sGetVersionListSizeDoesNotMatch[] __asm__("s_09969a80");
extern const char sGetVersionWrongType[] __asm__("s_09969ab4");
extern const char sGetVersionElementIsFromWrongType[] __asm__("s_09969adc");
extern const char sOnAddressBookBookCreateEntryGcfStructIsNull[] __asm__("s_09969b14");
extern const char sOnAddressBookBookCreateEntryNotAbleToGetValues[] __asm__("s_09969b58");
extern const char sOnAddressBookBookCreateEntryDontAbleToGetCount[] __asm__("s_09969ba4");
extern const char sOnAddressBookBookCreateEntryListHaveDifferentSizes[] __asm__("s_09969bec");
extern const char sOnAddressBookBookCreateEntryWrongType[] __asm__("s_09969c34");
extern const char sOnAddressBookBookCreateEntryElementIsFromWrongType[] __asm__("s_09969c70");
extern const char sOnAddressBookBookCreateEntryCallbackDoesNotWorkedCorrect[] __asm__("s_09969cbc");

int CtemicBthsApi::getVersion(SApiVersion &version, GCFStruct *gcf)
{
    CHBTrace trace(&traceGetVersion);
    version.applicationVersions.resize(0, 0);
    version.moduleIds.resize(0, 0);
    version.moduleNames.clear();
    GCFFV *moduleIds = 0;
    GCFFV *moduleNames = 0;
    GCFFV *versions = 0;
    unsigned idCount = 0;
    unsigned nameCount = 0;
    unsigned versionCount = 0;
    char *systemName = 0;
    char *hardwareNumber = 0;
    char *hardwareVersion = 0;
    char *softwareNumber = 0;
    char *softwareVersion = 0;
    char *serialNumber = 0;
    char *sparePartNumber = 0;
    char *info = 0;
    int *protocol = 0;
    if (GCFStruct_GetInteger(gcf, sProtocol, &protocol))
        trace.warning(sGetVersionNotAbleToGetProtocoll);
    else
        version.protocol = *protocol;
    if (GCFStruct_GetString(gcf, sHwNum, &hardwareNumber) || GCFStruct_GetString(gcf, sHwVer, &hardwareVersion)
        || GCFStruct_GetString(gcf, sSwNum, &softwareNumber)
        || GCFStruct_GetString(gcf, sSwVer, &softwareVersion))
        trace.warning(sGetVersionNotAbleToGetVersions);
    else {
        version.hardwareNumber = CHBString(hardwareNumber);
        version.hardwareVersion = CHBString(hardwareVersion);
        version.softwareNumber = CHBString(softwareNumber);
        version.softwareVersion = CHBString(softwareVersion);
    }
    if (GCFStruct_GetString(gcf, sSysName, &systemName) || GCFStruct_GetString(gcf, sSerNum, &serialNumber)
        || GCFStruct_GetString(gcf, sSparePartNum, &sparePartNumber) || GCFStruct_GetString(gcf, sInfo, &info))
        trace.warning(sGetVersionNotAbleToGetInfos);
    else {
        version.systemName = CHBString(systemName);
        version.serialNumber = CHBString(serialNumber);
        version.sparePartNumber = CHBString(sparePartNumber);
        version.info = CHBString(info);
    }
    if (GCFStruct_GetNextFV4Name(gcf->params, sModId, &moduleIds)
        || GCFStruct_GetNextFV4Name(gcf->params, sModName, &moduleNames)
        || GCFStruct_GetNextFV4Name(gcf->params, sAppVer, &versions)) {
        trace.error(sGetVersionNotAbleToParseForLists);
        return 0;
    }
    if (GCFFV_GetListSize(moduleIds, &idCount) || GCFFV_GetListSize(moduleNames, &nameCount)
        || GCFFV_GetListSize(versions, &versionCount)) {
        trace.error(sGetVersionNotAbleToGetSizeOf);
        return 0;
    }
    if (idCount != nameCount || idCount != versionCount) {
        trace.error(sGetVersionListSizeDoesNotMatch);
        return 0;
    }
    if (moduleIds->valueType != 5) {
        trace.error(sGetVersionWrongType);
        return 0;
    }
    GCFFV *id = (GCFFV *)moduleIds->value;
    GCFFV *name = (GCFFV *)moduleNames->value;
    GCFFV *application = (GCFFV *)versions->value;
    unsigned i = 0;
    while (id && i < idCount) {
        if (id->valueType != 3) {
            trace.error(sGetVersionElementIsFromWrongType);
            return 0;
        }
        version.moduleIds.append((int)id->value);
        id = id->next;
        if (name->valueType != 2) {
            trace.error(sGetVersionElementIsFromWrongType);
            return 0;
        }
        version.moduleNames.append(CHBString(name->value));
        name = name->next;
        if (application->valueType != 3) {
            trace.error(sGetVersionElementIsFromWrongType);
            return 0;
        }
        version.applicationVersions.append((int)application->value);
        application = application->next;
        i++;
    }
    return 1;
}

void CtemicBthsApi::onAddressBookModifyEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnAddressBookModifyEntry);
    SApiAddressBookEntry entry;
    int *entryId = 0;
    int *hash = 0;
    char *phonebook = 0;
    char *firstName = 0;
    char *lastName = 0;
    GCFFV *numbers = 0;
    GCFFV *types = 0;
    GCFFV *categories = 0;
    unsigned numberCount = 0;
    unsigned typeCount = 0;
    unsigned categoryCount = 0;
    unsigned i = 0;
    entry.entryId = 0;
    entry.hash = 0;
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookBookCreateEntryGcfStructIsNull);
        if (GCFStruct_GetInteger(gcf, sEntryId, &entryId) || GCFStruct_GetInteger(gcf, sHash, &hash)
            || GCFStruct_GetIdentifier(gcf, sPhonebook, &phonebook)
            || GCFStruct_GetString(gcf, sFirstName, &firstName)
            || GCFStruct_GetString(gcf, sLastName, &lastName)
            || GCFStruct_GetNextFV4Name(gcf->params, sNumberList, &numbers)
            || GCFStruct_GetNextFV4Name(gcf->params, sTypeList, &types)
            || GCFStruct_GetNextFV4Name(gcf->params, sCategoryList, &categories))
            trace.error(sOnAddressBookBookCreateEntryNotAbleToGetValues);
        else {
            entry.entryId = *entryId;
            entry.hash = *hash;
            entry.storage = bthsEnumValue(bthsPhonebookNames, phonebook);
            entry.lastName = CHBString(lastName);
            entry.firstName = CHBString(firstName);
            if (GCFFV_GetListSize(numbers, &numberCount) || GCFFV_GetListSize(types, &typeCount)
                || GCFFV_GetListSize(categories, &categoryCount))
                trace.error(sOnAddressBookBookCreateEntryDontAbleToGetCount);
            else if (numberCount != typeCount || numberCount != categoryCount)
                trace.error(sOnAddressBookBookCreateEntryListHaveDifferentSizes);
            else if (numbers->valueType != 5 || types->valueType != 5 || categories->valueType != 5)
                trace.error(sOnAddressBookBookCreateEntryWrongType);
            else {
                entry.numbers = CBthsStringList(numberCount);
                entry.types = CBthsIntList(typeCount);
                entry.categories = SCategoryLists(categoryCount);
                GCFFV *item = (GCFFV *)numbers->value;
                while (item && i < numberCount) {
                    if (item->valueType != 2) {
                        trace.info(sOnAddressBookBookCreateEntryElementIsFromWrongType);
                        return;
                    }
                    i++;
                    entry.numbers.append(CHBString(item->value));
                    item = item->next;
                }
                item = (GCFFV *)types->value;
                i = 0;
                while (item && i < categoryCount) {
                    if (item->valueType != 3) {
                        trace.info(sOnAddressBookBookCreateEntryElementIsFromWrongType);
                        return;
                    }
                    i++;
                    entry.types.append((int)item->value);
                    item = item->next;
                }
                item = (GCFFV *)categories->value;
                i = 0;
                while (item && i < categoryCount) {
                    if (item->valueType != 5) {
                        trace.info(sOnAddressBookBookCreateEntryElementIsFromWrongType);
                        return;
                    }
                    i++;
                    entry.categories.append(parseCategoryList(item, categoryCount));
                    item = item->next;
                }
            }
            int failed = callback->onAddressBookModifyEntry(entry, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnAddressBookBookCreateEntryCallbackDoesNotWorkedCorrect);
        }
    }
}

void CtemicBthsApi::onAddressBookCreateEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnAddressBookCreateEntry);
    SApiAddressBookEntry entry;
    char *phonebook = 0;
    char *firstName = 0;
    char *lastName = 0;
    GCFFV *numbers = 0;
    GCFFV *types = 0;
    GCFFV *categories = 0;
    unsigned numberCount = 0;
    unsigned typeCount = 0;
    unsigned categoryCount = 0;
    unsigned i = 0;
    entry.entryId = 0;
    entry.hash = 0;
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookBookCreateEntryGcfStructIsNull);
        if (GCFStruct_GetIdentifier(gcf, sPhonebook, &phonebook)
            || GCFStruct_GetString(gcf, sFirstName, &firstName)
            || GCFStruct_GetString(gcf, sLastName, &lastName)
            || GCFStruct_GetNextFV4Name(gcf->params, sNumberList, &numbers)
            || GCFStruct_GetNextFV4Name(gcf->params, sTypeList, &types)
            || GCFStruct_GetNextFV4Name(gcf->params, sCategoryList, &categories))
            trace.error(sOnAddressBookBookCreateEntryNotAbleToGetValues);
        else {
            entry.storage = bthsEnumValue(bthsPhonebookNames, phonebook);
            entry.lastName = CHBString(lastName);
            entry.firstName = CHBString(firstName);
            if (GCFFV_GetListSize(numbers, &numberCount) || GCFFV_GetListSize(types, &typeCount)
                || GCFFV_GetListSize(categories, &categoryCount))
                trace.error(sOnAddressBookBookCreateEntryDontAbleToGetCount);
            else if (numberCount != typeCount || numberCount != categoryCount)
                trace.error(sOnAddressBookBookCreateEntryListHaveDifferentSizes);
            else if (numbers->valueType != 5 || types->valueType != 5 || categories->valueType != 5)
                trace.error(sOnAddressBookBookCreateEntryWrongType);
            else {
                entry.numbers = CBthsStringList(numberCount);
                entry.types = CBthsIntList(typeCount);
                entry.categories = SCategoryLists(categoryCount);
                GCFFV *item = (GCFFV *)numbers->value;
                while (item && i < numberCount) {
                    if (item->valueType != 2) {
                        trace.info(sOnAddressBookBookCreateEntryElementIsFromWrongType);
                        return;
                    }
                    i++;
                    entry.numbers.append(CHBString(item->value));
                    item = item->next;
                }
                item = (GCFFV *)types->value;
                i = 0;
                while (item && i < categoryCount) {
                    if (item->valueType != 3) {
                        trace.info(sOnAddressBookBookCreateEntryElementIsFromWrongType);
                        return;
                    }
                    i++;
                    entry.types.append((int)item->value);
                    item = item->next;
                }
                item = (GCFFV *)categories->value;
                i = 0;
                while (item && i < categoryCount) {
                    if (item->valueType != 5) {
                        trace.info(sOnAddressBookBookCreateEntryElementIsFromWrongType);
                        return;
                    }
                    i++;
                    entry.categories.append(parseCategoryList(item, categoryCount));
                    item = item->next;
                }
            }
            entry.count = categoryCount;
            int failed = callback->onAddressBookCreateEntry(entry, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnAddressBookBookCreateEntryCallbackDoesNotWorkedCorrect);
        }
    }
}

int CtemicBthsApi::respGetCallList(const SApiCall *calls, unsigned count, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    CHBTrace trace(&traceRespGetCallList);
    GCFStruct *gcf = 0;
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventCalllist);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespGetCallListDontGotAGcfStruct);
    else {
        GCFFV *ids = 0;
        GCFFV *states = 0;
        GCFFV *types = 0;
        GCFFV *numbers = 0;
        GCFFV *numberTypes = 0;
        GCFFV *names = 0;
        GCFFV *conferences = 0;
        GCFFV *durations = 0;
        if (GCFStruct_InitListFV(&ids, sCallIdList) || GCFStruct_InitListFV(&states, sCallStateList)
            || GCFStruct_InitListFV(&types, sCallTypeList) || GCFStruct_InitListFV(&numbers, sNumberList)
            || GCFStruct_InitListFV(&numberTypes, sNumberTypeList) || GCFStruct_InitListFV(&names, sNameList)
            || GCFStruct_InitListFV(&conferences, sConferenceList)
            || GCFStruct_InitListFV(&durations, sDurationList)) {
            trace.error(sRespGetCallListErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                if (GCFStruct_AppendIdentListFV(states, bthsEnumName(bthsCallStateNames, calls[i].state)))
                    ok = 0;
                switch (calls[i].type) {
                case 0:
                    if (GCFStruct_AppendIdentListFV(types, sCalltypeUndefined))
                        ok = 0;
                    break;
                case 1:
                    if (GCFStruct_AppendIdentListFV(types, sCalltypeNormal))
                        ok = 0;
                    break;
                case 2:
                    if (GCFStruct_AppendIdentListFV(types, sCalltypeEmergency))
                        ok = 0;
                    break;
                default:
                    ok = 0;
                    break;
                }
                if (GCFStruct_AppendIntListFV(ids, calls[i].id))
                    ok = 0;
                if (!calls[i].number || GCFStruct_AppendStringListFV(numbers, calls[i].number))
                    ok = 0;
                if (GCFStruct_AppendIntListFV(numberTypes, calls[i].numberType))
                    ok = 0;
                if (!calls[i].number || GCFStruct_AppendStringListFV(names, calls[i].name))
                    ok = 0;
                if (GCFStruct_AppendIntListFV(conferences, calls[i].conference))
                    ok = 0;
                if (GCFStruct_AppendIntListFV(durations, calls[i].duration))
                    ok = 0;
                if (!ok) {
                    trace.error(sRespGetCallListErrorAppendingValueToList);
                    break;
                }
            }
            if (ok) {
                if (GCFStruct_AppendFV(gcf, ids) || GCFStruct_AppendFV(gcf, states)
                    || GCFStruct_AppendFV(gcf, types) || GCFStruct_AppendFV(gcf, numbers)
                    || GCFStruct_AppendFV(gcf, numberTypes) || GCFStruct_AppendFV(gcf, names)
                    || GCFStruct_AppendFV(gcf, conferences) || GCFStruct_AppendFV(gcf, durations)) {
                    trace.error(sRespGetCallListErrorAppendingList);
                    ok = 0;
                }
            }
        }
        if (ref) {
            if (ok) {
                if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                    trace.error(sRespGetCallListErrorAppendingResultErrorCode);
                    ok = 0;
                }
            }
        }
        if (ok)
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return ok;
}
