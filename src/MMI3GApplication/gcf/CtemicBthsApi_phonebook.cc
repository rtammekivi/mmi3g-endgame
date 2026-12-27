/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN12CtemicGcfRefC1EP9GCFStruct=0x08fd14c4 */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceRespAddressBookView __asm__("d_09d78564");
extern const CHBTraceInfo traceOnAddressBookView __asm__("d_09d7857c");
extern const CHBTraceInfo traceOnPbkMoveEntry __asm__("d_09d785c4");
extern const CHBTraceInfo traceRespPbkDelete __asm__("d_09d785d0");
extern const CHBTraceInfo traceOnPbkDeleteEntry __asm__("d_09d785f4");
extern const CHBTraceInfo traceOnPbkCreateEntry __asm__("d_09d7860c");
extern const CHBTraceInfo traceOnPbkEditEntry __asm__("d_09d78624");
extern const CHBTraceInfo traceRespPbkReadEntry __asm__("d_09d78630");
extern const CHBTraceInfo traceOnPbkReadEntry __asm__("d_09d7863c");
extern const CHBTraceInfo traceRespPbkReadProperty __asm__("d_09d78660");
extern const CHBTraceInfo traceOnPbkReadProperty __asm__("d_09d7866c");

extern const char sResult[] __asm__("s_099627d4");
extern const char sMode[] __asm__("s_099637ec");
extern const char sNameList[] __asm__("s_099639f0");
extern const char sNumber[] __asm__("s_09963b60");
extern const char sName[] __asm__("s_09963ba4");
extern const char sNumberList[] __asm__("s_0996436c");
extern const char sNumberTypeList[] __asm__("s_09964378");
extern const char sIndex[] __asm__("s_099646e4");
extern const char sIndexList[] __asm__("s_09964c50");
extern const char sTimestampList[] __asm__("s_09964c78");
extern const char sPhonebook[] __asm__("s_09966428");
extern const char sEditable[] __asm__("s_09966434");
extern const char sIdentifier[] __asm__("s_099665e4");
extern const char sOnPbkReadPropertyGcfStructIsNull[] __asm__("s_09966630");
extern const char sOnPbkReadPropertyNotAbleToParseMessage[] __asm__("s_09966668");
extern const char sOnPbkReadPropertyCallbackDoesNotWorkedCorrect[] __asm__("s_099666a8");
extern const char sEventPhonebookProperty[] __asm__("s_099666f0");
extern const char sRespPbkReadPropertyDontGotAGcfStruct[] __asm__("s_0996670c");
extern const char sUsed[] __asm__("s_0996674c");
extern const char sTotal[] __asm__("s_09966754");
extern const char sRespPbkReadPropertyErrorAppendingData[] __asm__("s_0996675c");
extern const char sNlength[] __asm__("s_09966798");
extern const char sTlength[] __asm__("s_099667a0");
extern const char sOnPbkReadEntryGcfStructIsNull[] __asm__("s_099667a8");
extern const char sFirstIndex[] __asm__("s_099667dc");
extern const char sLastIndex[] __asm__("s_099667e8");
extern const char sOnPbkReadEntryNotAbleToParseMessage[] __asm__("s_099667f4");
extern const char sOnPbkReadEntryCallbackDoesNotWorkedCorrect[] __asm__("s_09966830");
extern const char sRespPbkReadEntryEmptyList[] __asm__("s_09966874");
extern const char sEventPhonebookEntry[] __asm__("s_099668a4");
extern const char sRespPbkReadEntryDontGotAGcfStruct[] __asm__("s_099668bc");
extern const char sCategoryList[] __asm__("s_099668f8");
extern const char sEntryIdList[] __asm__("s_09966908");
extern const char sEntryTypeList[] __asm__("s_09966918");
extern const char sMotherIdList[] __asm__("s_09966928");
extern const char sRespPbkReadEntryErrorCannotCreateList[] __asm__("s_09966938");
extern const char sRespPbkReadEntryErrorAppendingValueToList[] __asm__("s_09966974");
extern const char sRespPbkReadEntryErrorAppendingData[] __asm__("s_099669b8");
extern const char sNumberType[] __asm__("s_099669f0");
extern const char sCategory[] __asm__("s_099669fc");
extern const char sEntryId[] __asm__("s_09966a08");
extern const char sMotherId[] __asm__("s_09966a14");
extern const char sOnPbkEditEntryGcfStructIsNull[] __asm__("s_09966a20");
extern const char sNumberTypeNew[] __asm__("s_09966a54");
extern const char sNumberNew[] __asm__("s_09966a64");
extern const char sNameNew[] __asm__("s_09966a70");
extern const char sCategoryNew[] __asm__("s_09966a7c");
extern const char sEntryIdNew[] __asm__("s_09966a8c");
extern const char sOnPbkEditEntryNotAbleToParseMessage[] __asm__("s_09966a9c");
extern const char sOnPbkEditEntryCallbackDoesNotWorkedCorrect[] __asm__("s_09966ad8");
extern const char sOnPbkCreateEntryGcfStructIsNull[] __asm__("s_09966bbc");
extern const char sOnPbkCreateEntryNotAbleToParseMessage[] __asm__("s_09966bf4");
extern const char sOnPbkCreateEntryCallbackDoesNotWorkedCorrect[] __asm__("s_09966c34");
extern const char sOnPbkDeleteEntryGcfStructIsNull[] __asm__("s_09966d1c");
extern const char sOnPbkDeleteEntryNotAbleToParseMessage[] __asm__("s_09966d54");
extern const char sOnPbkDeleteEntryCallbackDoesNotWorkedCorrect[] __asm__("s_09966d94");
extern const char sEventPhonebookDelete[] __asm__("s_09966f28");
extern const char sRespPbkDeleteDontGotAGcfStruct[] __asm__("s_09966f44");
extern const char sRespPbkDeleteErrorAppendingData[] __asm__("s_09966f7c");
extern const char sOnPbkMoveEntryGcfStructIsNull[] __asm__("s_09966fb4");
extern const char sOnPbkMoveEntryNotAbleToParseMessage[] __asm__("s_09966fe8");
extern const char sOnPbkMoveEntryCallbackDoesNotWorkedCorrect[] __asm__("s_09967024");
extern const char sOnAddressBookViewGcfStructIsNull[] __asm__("s_09967108");
extern const char sViewType[] __asm__("s_09967140");
extern const char sFilter[] __asm__("s_0996714c");
extern const char sSort[] __asm__("s_09967154");
extern const char sWndSize[] __asm__("s_0996715c");
extern const char sOnAddressBookViewNotAbleToGetValues[] __asm__("s_09967168");
extern const char sText[] __asm__("d_099671a8");
extern const char sOnAddressBookViewCallbackDoesNotWorkedCorrect[] __asm__("s_099671ac");
extern const char sEventAbEntry[] __asm__("s_09967230");
extern const char sRespAddressBookViewDontGotAGcfStruct[] __asm__("s_09967244");
extern const char sHash[] __asm__("s_09967284");
extern const char sFirstName[] __asm__("s_0996728c");
extern const char sLastName[] __asm__("s_09967298");
extern const char sRespAddressBookViewErrorAppendingData[] __asm__("s_099672a4");
extern const CHBTraceInfo traceRespPbkIndentification __asm__("d_09d78648");
extern const char sRespPbkIndentificationEventPhonebookIdentification[] __asm__("s_09966580");
extern const char sRespPbkIndentificationNoStruct[] __asm__("s_099665a4");
extern const char sRespPbkIndentificationErrorAppending[] __asm__("s_099665f0");

void CtemicBthsApi::onPbkReadProperty(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnPbkReadProperty);
    if (callback) {
        if (!gcf)
            trace.error(sOnPbkReadPropertyGcfStructIsNull);
        else {
            char *book = 0;
            if (GCFStruct_GetIdentifier(gcf, sPhonebook, &book))
                trace.error(sOnPbkReadPropertyNotAbleToParseMessage);
            else if (callback->onPbkReadProperty(bthsEnumValue(bthsPhonebookNames, book), new CtemicGcfRef(gcf)) != 1)
                trace.error(sOnPbkReadPropertyCallbackDoesNotWorkedCorrect);
        }
    }
}

int CtemicBthsApi::respPbkIndentification(int book, int identifier, int editable, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    int ok = 1;
    CHBTrace trace(&traceRespPbkIndentification);
    if (!ref)
        gcf = createEvent(m_service.c_str(), sRespPbkIndentificationEventPhonebookIdentification);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespPbkIndentificationNoStruct);
    else {
        if (GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
            || GCFStruct_AppendIntFV(gcf, sIdentifier, identifier) || GCFStruct_AppendIntFV(gcf, sEditable, editable)) {
            trace.error(sRespPbkIndentificationErrorAppending);
            ok = 0;
        }
        if (ref) {
            if (ok && GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                trace.error(sRespPbkIndentificationErrorAppending);
                ok = 0;
            }
        }
        if (ok)
            return sendGCF(&gcf);
        freeGCF(&gcf);
    }
    return 0;
}

int CtemicBthsApi::respPbkReadProperty(int book, int identifier, int editable, int used, int total, int result,
                                       CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespPbkReadProperty);
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventPhonebookProperty);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespPbkReadPropertyDontGotAGcfStruct);
    else {
        if (GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
            || GCFStruct_AppendIntFV(gcf, sIdentifier, identifier)
            || GCFStruct_AppendIntFV(gcf, sEditable, editable) || GCFStruct_AppendIntFV(gcf, sUsed, used)
            || GCFStruct_AppendIntFV(gcf, sTotal, total))
            trace.error(sRespPbkReadPropertyErrorAppendingData);
        else if (ref)
            return sendResultResp(result, &gcf);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respPbkReadProperty(int book, int identifier, int editable, int used, int total, int nameLength,
                                       int numberLength, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespPbkReadProperty);
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventPhonebookProperty);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespPbkReadPropertyDontGotAGcfStruct);
    else {
        if (GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
            || GCFStruct_AppendIntFV(gcf, sIdentifier, identifier)
            || GCFStruct_AppendIntFV(gcf, sEditable, editable) || GCFStruct_AppendIntFV(gcf, sUsed, used)
            || GCFStruct_AppendIntFV(gcf, sTotal, total) || GCFStruct_AppendIntFV(gcf, sNlength, nameLength)
            || GCFStruct_AppendIntFV(gcf, sTlength, numberLength))
            trace.error(sRespPbkReadPropertyErrorAppendingData);
        else if (ref)
            return sendResultResp(result, &gcf);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

void CtemicBthsApi::onPbkReadEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnPbkReadEntry);
    if (callback) {
        if (!gcf)
            trace.error(sOnPbkReadEntryGcfStructIsNull);
        else {
            char *book = 0;
            int *first = 0;
            int *last = 0;
            if (GCFStruct_GetIdentifier(gcf, sPhonebook, &book) || GCFStruct_GetInteger(gcf, sFirstIndex, &first)
                || GCFStruct_GetInteger(gcf, sLastIndex, &last))
                trace.error(sOnPbkReadEntryNotAbleToParseMessage);
            else if (callback->onPbkReadEntry(bthsEnumValue(bthsPhonebookNames, book), *first, *last, new CtemicGcfRef(gcf)) != 1)
                trace.error(sOnPbkReadEntryCallbackDoesNotWorkedCorrect);
        }
    }
}

int CtemicBthsApi::respPbkReadEntry(int book, int identifier, const SApiPbkCallEntry *entries, unsigned count,
                                    int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    int ok = 1;
    CHBTrace trace(&traceRespPbkReadEntry);
    if ((!entries && count) != 0) {
        trace.error(sRespPbkReadEntryEmptyList);
        return 0;
    }
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventPhonebookEntry);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespPbkReadEntryDontGotAGcfStruct);
    else {
        GCFFV *indices = 0;
        GCFFV *numbers = 0;
        GCFFV *numberTypes = 0;
        GCFFV *categories = 0;
        GCFFV *names = 0;
        GCFFV *entryIds = 0;
        GCFFV *timestamps = 0;
        GCFFV *entryTypes = 0;
        GCFFV *motherIds = 0;
        if (GCFStruct_InitListFV(&indices, sIndexList) || GCFStruct_InitListFV(&numbers, sNumberList)
            || GCFStruct_InitListFV(&numberTypes, sNumberTypeList)
            || GCFStruct_InitListFV(&categories, sCategoryList) || GCFStruct_InitListFV(&names, sNameList)
            || GCFStruct_InitListFV(&entryIds, sEntryIdList)
            || GCFStruct_InitListFV(&timestamps, sTimestampList)
            || GCFStruct_InitListFV(&entryTypes, sEntryTypeList)
            || GCFStruct_InitListFV(&motherIds, sMotherIdList))
            trace.error(sRespPbkReadEntryErrorCannotCreateList);
        else {
            for (unsigned i = 0; i < count; i++, entries++) {
                if (GCFStruct_AppendIntListFV(indices, entries->index)
                    || GCFStruct_AppendStringListFV(numbers, entries->number.c_str())
                    || GCFStruct_AppendIntListFV(numberTypes, entries->numberType)
                    || GCFStruct_AppendIdentListFV(categories, bthsEnumName(bthsPhoneCategoryNames, entries->category))
                    || GCFStruct_AppendStringListFV(names, entries->name.c_str())
                    || GCFStruct_AppendIntListFV(entryIds, entries->entryId)
                    || GCFStruct_AppendStringListFV(timestamps, entries->timestamp.c_str())
                    || GCFStruct_AppendIdentListFV(entryTypes, bthsEnumName(bthsPhonebookNames, entries->entryType))
                    || GCFStruct_AppendIntListFV(motherIds, entries->motherId)) {
                    trace.error(sRespPbkReadEntryErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                if (count) {
                    if (GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
                        || GCFStruct_AppendIntFV(gcf, sIdentifier, identifier) || GCFStruct_AppendFV(gcf, indices)
                        || GCFStruct_AppendFV(gcf, numbers) || GCFStruct_AppendFV(gcf, numberTypes)
                        || GCFStruct_AppendFV(gcf, categories) || GCFStruct_AppendFV(gcf, names)
                        || GCFStruct_AppendFV(gcf, entryIds) || GCFStruct_AppendFV(gcf, timestamps)
                        || GCFStruct_AppendFV(gcf, entryTypes) || GCFStruct_AppendFV(gcf, motherIds)) {
                        trace.error(sRespPbkReadEntryErrorAppendingData);
                        ok = 0;
                    }
                }
                if (ref) {
                    if (ok) {
                        if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                            trace.error(sRespPbkReadEntryErrorAppendingData);
                            ok = 0;
                        }
                    }
                }
                if (ok)
                    return sendGCF(&gcf);
            }
        }
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respPbkReadEntry(int book, int identifier, const SApiPbkEntry *entries, unsigned count, int result,
                                    CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    int ok = 1;
    CHBTrace trace(&traceRespPbkReadEntry);
    if ((!entries && count) != 0) {
        trace.error(sRespPbkReadEntryEmptyList);
        return 0;
    }
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventPhonebookEntry);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespPbkReadEntryDontGotAGcfStruct);
    else {
        GCFFV *indices = 0;
        GCFFV *numbers = 0;
        GCFFV *numberTypes = 0;
        GCFFV *categories = 0;
        GCFFV *names = 0;
        GCFFV *entryIds = 0;
        GCFFV *timestamps = 0;
        if (GCFStruct_InitListFV(&indices, sIndexList) || GCFStruct_InitListFV(&numbers, sNumberList)
            || GCFStruct_InitListFV(&numberTypes, sNumberTypeList)
            || GCFStruct_InitListFV(&categories, sCategoryList) || GCFStruct_InitListFV(&names, sNameList)
            || GCFStruct_InitListFV(&entryIds, sEntryIdList)
            || GCFStruct_InitListFV(&timestamps, sTimestampList))
            trace.error(sRespPbkReadEntryErrorCannotCreateList);
        else {
            for (unsigned i = 0; i < count; i++, entries++) {
                if (GCFStruct_AppendIntListFV(indices, entries->index)
                    || GCFStruct_AppendStringListFV(numbers, entries->number.c_str())
                    || GCFStruct_AppendIntListFV(numberTypes, entries->numberType)
                    || GCFStruct_AppendIdentListFV(categories, bthsEnumName(bthsPhoneCategoryNames, entries->category))
                    || GCFStruct_AppendStringListFV(names, entries->name.c_str())
                    || GCFStruct_AppendIntListFV(entryIds, entries->entryId)
                    || GCFStruct_AppendStringListFV(timestamps, entries->timestamp.c_str())) {
                    trace.error(sRespPbkReadEntryErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                if (count) {
                    if (GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
                        || GCFStruct_AppendIntFV(gcf, sIdentifier, identifier) || GCFStruct_AppendFV(gcf, indices)
                        || GCFStruct_AppendFV(gcf, numberTypes) || GCFStruct_AppendFV(gcf, numbers)
                        || GCFStruct_AppendFV(gcf, categories) || GCFStruct_AppendFV(gcf, names)
                        || GCFStruct_AppendFV(gcf, entryIds) || GCFStruct_AppendFV(gcf, timestamps)) {
                        trace.error(sRespPbkReadEntryErrorAppendingData);
                        ok = 0;
                    }
                }
                if (ref) {
                    if (ok) {
                        if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                            trace.error(sRespPbkReadEntryErrorAppendingData);
                            ok = 0;
                        }
                    }
                }
                if (ok)
                    return sendGCF(&gcf);
            }
        }
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::appendPbkEntry(GCFStruct *gcf, int book, int identifier, const SApiPbkCallEntry *entry)
{
    if (!entry)
        return 0;
    if (!GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
        && !GCFStruct_AppendIntFV(gcf, sIdentifier, identifier)
        && !GCFStruct_AppendIntFV(gcf, sIndex, entry->index)
        && !GCFStruct_AppendIntFV(gcf, sNumberType, entry->numberType)
        && !GCFStruct_AppendStringFV(gcf, sNumber, entry->number.c_str())
        && !GCFStruct_AppendStringFV(gcf, sName, entry->name.c_str())
        && !GCFStruct_AppendIdentFV(gcf, sCategory, bthsEnumName(bthsPhoneCategoryNames, entry->category))
        && !GCFStruct_AppendIntFV(gcf, sEntryId, entry->entryId)
        && !GCFStruct_AppendIntFV(gcf, sMotherId, entry->motherId))
        return 1;
    return 0;
}

int CtemicBthsApi::appendPbkEntry(GCFStruct *gcf, int book, int identifier, const SApiPbkEntry *entry)
{
    if (!entry)
        return 0;
    if (!GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
        && !GCFStruct_AppendIntFV(gcf, sIdentifier, identifier)
        && !GCFStruct_AppendIntFV(gcf, sIndex, entry->index)
        && !GCFStruct_AppendIntFV(gcf, sNumberType, entry->numberType)
        && !GCFStruct_AppendStringFV(gcf, sNumber, entry->number.c_str())
        && !GCFStruct_AppendStringFV(gcf, sName, entry->name.c_str())
        && !GCFStruct_AppendIdentFV(gcf, sCategory, bthsEnumName(bthsPhoneCategoryNames, entry->category))
        && !GCFStruct_AppendIntFV(gcf, sEntryId, entry->entryId))
        return 1;
    return 0;
}

void CtemicBthsApi::onPbkEditEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnPbkEditEntry);
    if (callback) {
        if (!gcf)
            trace.error(sOnPbkEditEntryGcfStructIsNull);
        else {
            SApiPbkEdit entry;
            char *book = 0;
            char *category = 0;
            char *newCategory = 0;
            hbMemset(&entry, 0, sizeof(entry));
            if (GCFStruct_GetIdentifier(gcf, sPhonebook, &book)
                || getIntValue(gcf, sIdentifier, &entry.identifier) || getIntValue(gcf, sIndex, &entry.index)
                || getIntValue(gcf, sNumberType, &entry.numberType)
                || GCFStruct_GetString(gcf, sNumber, &entry.number)
                || GCFStruct_GetString(gcf, sName, &entry.name)
                || GCFStruct_GetIdentifier(gcf, sCategory, &category)
                || getIntValue(gcf, sEntryId, &entry.entryId)
                || getIntValue(gcf, sNumberTypeNew, &entry.newNumberType)
                || GCFStruct_GetString(gcf, sNumberNew, &entry.newNumber)
                || GCFStruct_GetString(gcf, sNameNew, &entry.newName)
                || GCFStruct_GetIdentifier(gcf, sCategoryNew, &newCategory)
                || getIntValue(gcf, sEntryIdNew, &entry.newEntryId))
                trace.error(sOnPbkEditEntryNotAbleToParseMessage);
            else {
                entry.book = bthsEnumValue(bthsPhonebookNames, book);
                entry.category = bthsEnumValue(bthsPhoneCategoryNames, category);
                entry.newCategory = bthsEnumValue(bthsPhoneCategoryNames, newCategory);
                if (callback->onPbkEditEntry(&entry, new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnPbkEditEntryCallbackDoesNotWorkedCorrect);
            }
        }
    }
}

void CtemicBthsApi::onPbkCreateEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnPbkCreateEntry);
    if (callback) {
        if (!gcf)
            trace.error(sOnPbkCreateEntryGcfStructIsNull);
        else {
            SApiPbkCreate entry;
            char *book = 0;
            char *category = 0;
            hbMemset(&entry, 0, sizeof(entry));
            if (GCFStruct_GetIdentifier(gcf, sPhonebook, &book)
                || getIntValue(gcf, sIdentifier, &entry.identifier)
                || GCFStruct_GetIdentifier(gcf, sCategory, &category)
                || getIntValue(gcf, sNumberType, &entry.numberType)
                || GCFStruct_GetString(gcf, sNumber, &entry.number)
                || GCFStruct_GetString(gcf, sName, &entry.name))
                trace.error(sOnPbkCreateEntryNotAbleToParseMessage);
            else {
                entry.book = bthsEnumValue(bthsPhonebookNames, book);
                entry.category = bthsEnumValue(bthsPhonebookNames, category);
                if (callback->onPbkCreateEntry(&entry, new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnPbkCreateEntryCallbackDoesNotWorkedCorrect);
            }
        }
    }
}

void CtemicBthsApi::onPbkDeleteEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnPbkDeleteEntry);
    if (callback) {
        if (!gcf)
            trace.error(sOnPbkDeleteEntryGcfStructIsNull);
        else {
            char *book = 0;
            int *identifier = 0;
            int *index = 0;
            if (GCFStruct_GetIdentifier(gcf, sPhonebook, &book)
                || GCFStruct_GetInteger(gcf, sIdentifier, &identifier)
                || GCFStruct_GetInteger(gcf, sIndex, &index))
                trace.error(sOnPbkDeleteEntryNotAbleToParseMessage);
            else if (callback->onPbkDeleteEntry(bthsEnumValue(bthsPhonebookNames, book), *identifier, *index, new CtemicGcfRef(gcf)) != 1)
                trace.error(sOnPbkDeleteEntryCallbackDoesNotWorkedCorrect);
        }
    }
}

int CtemicBthsApi::respPbkDelete(int book, int identifier, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespPbkDelete);
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventPhonebookDelete);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespPbkDeleteDontGotAGcfStruct);
    else {
        if ((book == 13 && ref) != 0)
            return sendResultResp(result, &gcf);
        if (GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
            || GCFStruct_AppendIntFV(gcf, sIdentifier, identifier))
            trace.error(sRespPbkDeleteErrorAppendingData);
        else if (ref)
            return sendResultResp(result, &gcf);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

void CtemicBthsApi::onPbkMoveEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnPbkMoveEntry);
    if (callback) {
        if (!gcf)
            trace.error(sOnPbkMoveEntryGcfStructIsNull);
        else {
            SApiPbkCreate entry;
            char *book = 0;
            char *category = 0;
            hbMemset(&entry, 0, sizeof(entry));
            if (GCFStruct_GetIdentifier(gcf, sPhonebook, &book)
                || getIntValue(gcf, sIdentifier, &entry.identifier)
                || GCFStruct_GetIdentifier(gcf, sCategory, &category)
                || getIntValue(gcf, sNumberType, &entry.numberType)
                || GCFStruct_GetString(gcf, sNumber, &entry.number)
                || GCFStruct_GetString(gcf, sName, &entry.name))
                trace.error(sOnPbkMoveEntryNotAbleToParseMessage);
            else {
                entry.book = bthsEnumValue(bthsPhonebookNames, book);
                entry.category = bthsEnumValue(bthsPhonebookNames, category);
                if (callback->onPbkCreateEntry(&entry, new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnPbkMoveEntryCallbackDoesNotWorkedCorrect);
            }
        }
    }
}

void CtemicBthsApi::onAddressBookView(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    int *mode = 0;
    int *viewType = 0;
    int *filter = 0;
    int *sort = 0;
    int *windowSize = 0;
    CHBTrace trace(&traceOnAddressBookView);
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookViewGcfStructIsNull);
        if (GCFStruct_GetInteger(gcf, sMode, &mode) || GCFStruct_GetInteger(gcf, sViewType, &viewType)
            || GCFStruct_GetInteger(gcf, sFilter, &filter) || GCFStruct_GetInteger(gcf, sSort, &sort)
            || GCFStruct_GetInteger(gcf, sWndSize, &windowSize))
            trace.error(sOnAddressBookViewNotAbleToGetValues);
        else {
            int failed = callback->onAddressBookView(*mode, *viewType, sText, *windowSize, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnAddressBookViewCallbackDoesNotWorkedCorrect);
        }
    }
}

int CtemicBthsApi::respAddressBookView(int entryId, int hash, int book, CHBString firstName,
                                       CHBString lastName, int result, CtemicGcfRef *ref)
{
    CHBTrace trace(&traceRespAddressBookView);
    GCFStruct *gcf = 0;
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventAbEntry);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespAddressBookViewDontGotAGcfStruct);
    else {
        if (GCFStruct_AppendIntFV(gcf, sEntryId, entryId) || GCFStruct_AppendIntFV(gcf, sHash, hash)
            || GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
            || GCFStruct_AppendStringFV(gcf, sFirstName, firstName.c_str())
            || GCFStruct_AppendStringFV(gcf, sLastName, lastName.c_str()))
            trace.error(sRespAddressBookViewErrorAppendingData);
        else if (ref)
            return sendResultResp(result, &gcf);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}
