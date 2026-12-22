/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCtor __asm__("d_09cfd724");
extern const char nameCtor[] __asm__("s_09664fec");
extern const CHBTraceInfo traceDtor __asm__("d_09cfd718");
extern const char nameDtor[] __asm__("s_09665020");
extern const CHBTraceInfo traceBthsPBGetStates __asm__("d_09cfd70c");
extern const char nameBthsPBGetStates[] __asm__("s_09665054");
extern const CHBTraceInfo traceSendABEntries __asm__("d_09cfd700");
extern const char nameSendABEntries[] __asm__("s_09665090");
extern const CHBTraceInfo traceSendABList __asm__("d_09cfd6f4");
extern const char nameSendABList[] __asm__("s_096650cc");
extern const CHBTraceInfo traceOnPbkGetBooks __asm__("d_09cfd6e8");
extern const char nameOnPbkGetBooks[] __asm__("s_09665104");
extern const CHBTraceInfo traceOnPbkReadProperty __asm__("d_09cfd6dc");
extern const char nameOnPbkReadProperty[] __asm__("s_09665140");
extern const CHBTraceInfo traceOnPbkReadEntry __asm__("d_09cfd6d0");
extern const char nameOnPbkReadEntry[] __asm__("s_09665180");
extern const CHBTraceInfo traceOnPbkDeleteEntry __asm__("d_09cfd6c4");
extern const char nameOnPbkDeleteEntry[] __asm__("s_096651bc");
extern const CHBTraceInfo traceOnPbkDelete __asm__("d_09cfd6b8");
extern const char nameOnPbkDelete[] __asm__("s_096651fc");
extern const CHBTraceInfo traceOnPbkCreateEntry __asm__("d_09cfd6ac");
extern const char nameOnPbkCreateEntry[] __asm__("s_09665234");
extern const CHBTraceInfo traceOnAddressBookView __asm__("d_09cfd6a0");
extern const char nameOnAddressBookView[] __asm__("s_09665274");
extern const CHBTraceInfo traceOnAddressBookWindow __asm__("d_09cfd694");
extern const char nameOnAddressBookWindow[] __asm__("s_096652b4");
extern const CHBTraceInfo traceOnAddressBookReadDetails __asm__("d_09cfd688");
extern const char nameOnAddressBookReadDetails[] __asm__("s_096652f4");
extern const CHBTraceInfo traceOnAddressBookSearchSpeller __asm__("d_09cfd67c");
extern const char nameOnAddressBookSearchSpeller[] __asm__("s_0966533c");
extern const CHBTraceInfo traceOnAddressBookResolveNumbers __asm__("d_09cfd670");
extern const char nameOnAddressBookResolveNumbers[] __asm__("s_09665384");
extern const CHBTraceInfo traceOnAddressBookCreateEntry __asm__("d_09cfd664");
extern const char nameOnAddressBookCreateEntry[] __asm__("s_096653cc");
extern const CHBTraceInfo traceOnAddressBookUpdateEntry __asm__("d_09cfd658");
extern const char nameOnAddressBookUpdateEntry[] __asm__("s_09665414");
extern const CHBTraceInfo traceOnAddressBookDeleteEntry __asm__("d_09cfd64c");
extern const char nameOnAddressBookDeleteEntry[] __asm__("s_0966545c");
extern const CHBTraceInfo traceOnMEDataValidityUpdate __asm__("d_09cfd640");
extern const char nameOnMEDataValidityUpdate[] __asm__("s_096654a4");
extern const CHBTraceInfo traceOnLastDialedNumbersHUUpdate __asm__("d_09cfd634");
extern const char nameOnLastDialedNumbersHUUpdate[] __asm__("s_096654e8");
extern const CHBTraceInfo traceOnLastDialedNumbersMEUpdate __asm__("d_09cfd628");
extern const char nameOnLastDialedNumbersMEUpdate[] __asm__("s_09665530");
extern const CHBTraceInfo traceOnLastAnsweredNumbersHUUpdate __asm__("d_09cfd61c");
extern const char nameOnLastAnsweredNumbersHUUpdate[] __asm__("s_09665578");
extern const CHBTraceInfo traceOnLastAnsweredNumbersMEUpdate __asm__("d_09cfd610");
extern const char nameOnLastAnsweredNumbersMEUpdate[] __asm__("s_096655c4");
extern const CHBTraceInfo traceOnMissedNumbersHUUpdate __asm__("d_09cfd604");
extern const char nameOnMissedNumbersHUUpdate[] __asm__("s_09665610");
extern const CHBTraceInfo traceOnMissedNumbersMEUpdate __asm__("d_09cfd5f8");
extern const char nameOnMissedNumbersMEUpdate[] __asm__("s_09665654");
extern const CHBTraceInfo traceOnMissedCallIndicatorUpdate __asm__("d_09cfd5ec");
extern const char nameOnMissedCallIndicatorUpdate[] __asm__("s_09665698");
extern const CHBTraceInfo traceOnGetMissedCalls __asm__("d_09cfd5e0");
extern const char nameOnGetMissedCalls[] __asm__("s_096656e0");
extern const CHBTraceInfo traceReadLDHU __asm__("d_09cfd5d4");
extern const char nameReadLDHU[] __asm__("s_09665720");
extern const CHBTraceInfo traceReadLDME __asm__("d_09cfd5c8");
extern const char nameReadLDME[] __asm__("s_09665758");
extern const CHBTraceInfo traceReadRCHU __asm__("d_09cfd5bc");
extern const char nameReadRCHU[] __asm__("s_09665790");
extern const CHBTraceInfo traceReadRCME __asm__("d_09cfd5b0");
extern const char nameReadRCME[] __asm__("s_096657c8");
extern const CHBTraceInfo traceReadMCHU __asm__("d_09cfd5a4");
extern const char nameReadMCHU[] __asm__("s_09665800");
extern const CHBTraceInfo traceReadMCME __asm__("d_09cfd598");
extern const char nameReadMCME[] __asm__("s_09665838");
extern const CHBTraceInfo traceReadMT __asm__("d_09cfd58c");
extern const char nameReadMT[] __asm__("s_09665870");
extern const CHBTraceInfo traceExploreADB __asm__("d_09cfd580");
extern const char nameExploreADB[] __asm__("s_096658a4");
extern const CHBTraceInfo traceOnAdbStateUpdate __asm__("d_09cfd574");
extern const char nameOnAdbStateUpdate[] __asm__("s_096658dc");
extern const CHBTraceInfo traceOnNewEntryAvailableUpdate __asm__("d_09cfd568");
extern const char nameOnNewEntryAvailableUpdate[] __asm__("s_0966591c");
extern const CHBTraceInfo traceResponseViewResult __asm__("d_09cfd55c");
extern const char nameResponseViewResult[] __asm__("s_09665964");
extern const CHBTraceInfo traceResponseGetEntryResult __asm__("d_09cfd550");
extern const char nameResponseGetEntryResult[] __asm__("s_096659a4");
extern const CHBTraceInfo traceResponseInsertEntryResult __asm__("d_09cfd544");
extern const char nameResponseInsertEntryResult[] __asm__("s_096659e8");
extern const CHBTraceInfo traceResponseUpdateEntryResult __asm__("d_09cfd538");
extern const char nameResponseUpdateEntryResult[] __asm__("s_09665a30");
extern const CHBTraceInfo traceRequestUpdateEntryFailed __asm__("d_09cfd52c");
extern const char nameRequestUpdateEntryFailed[] __asm__("s_09665a78");
extern const CHBTraceInfo traceResponseSpellerResult __asm__("d_09cfd520");
extern const char nameResponseSpellerResult[] __asm__("s_09665ac0");
extern const CHBTraceInfo traceResponseResolvePhoneNumbersResult __asm__("d_09cfd514");
extern const char nameResponseResolvePhoneNumbersResult[] __asm__("s_09665b04");
extern const CHBTraceInfo traceResponseDeleteEntryResult __asm__("d_09cfd508");
extern const char nameResponseDeleteEntryResult[] __asm__("s_09665b54");
extern const CHBTraceInfo traceOnProfileInfoUpdate __asm__("d_09cfd4fc");
extern const char nameOnProfileInfoUpdate[] __asm__("s_09665b9c");
extern const CHBTraceInfo traceOnActiveProfileUpdate __asm__("d_09cfd4f0");
extern const char nameOnActiveProfileUpdate[] __asm__("s_09665bdc");
extern const CHBTraceInfo traceOnHomeProfileUpdate __asm__("d_09cfd4e4");
extern const char nameOnHomeProfileUpdate[] __asm__("s_09665c20");
extern const CHBTraceInfo traceResponseProfileSizeResult __asm__("d_09cfd4d8");
extern const char nameResponseProfileSizeResult[] __asm__("s_09665c60");
extern const CHBTraceInfo traceCollectProfileInfo __asm__("d_09cfd4cc");
extern const char nameCollectProfileInfo[] __asm__("s_09665ca8");
extern const CHBTraceInfo traceOnAddressBookSetProfile __asm__("d_09cfd4c0");
extern const char nameOnAddressBookSetProfile[] __asm__("s_09665ce8");
extern const CHBTraceInfo traceResponseSelectActiveProfileResult __asm__("d_09cfd4b4");
extern const char nameResponseSelectActiveProfileResult[] __asm__("s_09665d2c");
extern const CHBTraceInfo traceOnAddressBookTrustProfile __asm__("d_09cfd4a8");
extern const char nameOnAddressBookTrustProfile[] __asm__("s_09665d7c");
extern const CHBTraceInfo traceInitPBStruct __asm__("d_09cfd49c");
extern const char nameInitPBStruct[] __asm__("s_09665dc4");
extern const CHBTraceInfo traceUpdateABEntry __asm__("d_09cfd490");
extern const char nameUpdateABEntry[] __asm__("s_09665e00");
extern const CHBTraceInfo traceCalcCRC __asm__("d_09cfd484");
extern const char nameCalcCRC[] __asm__("s_09665e3c");
extern const CHBTraceInfo traceCategoriesFromBitfield __asm__("d_09cfd478");
extern const char nameCategoriesFromBitfield[] __asm__("s_09665e70");
extern const CHBTraceInfo traceBitfieldFromCategories __asm__("d_09cfd46c");
extern const char nameBitfieldFromCategories[] __asm__("s_09665eb4");
extern const CHBTraceInfo traceRequestResolvePhoneNumbersFailed __asm__("d_09cfd460");
extern const char nameRequestResolvePhoneNumbersFailed[] __asm__("s_09665ef8");
extern const CHBTraceInfo traceRequestStartViewFailed __asm__("d_09cfd454");
extern const char nameRequestStartViewFailed[] __asm__("s_09665f48");
extern const CHBTraceInfo traceRequestViewWindowFailed __asm__("d_09cfd448");
extern const char nameRequestViewWindowFailed[] __asm__("s_09665f8c");
extern const CHBTraceInfo traceRequestStartSpellerFailed __asm__("d_09cfd43c");
extern const char nameRequestStartSpellerFailed[] __asm__("s_09665fd0");
extern const CHBTraceInfo traceRequestSpellerAddCharsFailed __asm__("d_09cfd430");
extern const char nameRequestSpellerAddCharsFailed[] __asm__("s_09666018");
extern const CHBTraceInfo traceRequestSpellerRemoveCharFailed __asm__("d_09cfd424");
extern const char nameRequestSpellerRemoveCharFailed[] __asm__("s_09666064");
extern const CHBTraceInfo traceRequestSelectActiveProfileFailed __asm__("d_09cfd418");
extern const char nameRequestSelectActiveProfileFailed[] __asm__("s_096660b0");
extern const CHBTraceInfo traceRequestSetPINFailed __asm__("d_09cfd40c");
extern const char nameRequestSetPINFailed[] __asm__("s_09666100");
extern const CHBTraceInfo traceRequestProfileSizeFailed __asm__("d_09cfd400");
extern const char nameRequestProfileSizeFailed[] __asm__("s_09666140");
extern const CHBTraceInfo traceResponseSavePINresult __asm__("d_09cfd3f4");
extern const char nameResponseSavePINresult[] __asm__("s_09666188");
extern const CHBTraceInfo traceRequestSavePINFailed __asm__("d_09cfd3e8");
extern const char nameRequestSavePINFailed[] __asm__("s_096661cc");
extern const CHBTraceInfo traceResponseInvalidData __asm__("d_09cfd3dc");
extern const char nameResponseInvalidData[] __asm__("s_09666210");
extern const CHBTraceInfo traceResponseProfileIdentResult __asm__("d_09cfd3d0");
extern const char nameResponseProfileIdentResult[] __asm__("s_09666250");
extern const CHBTraceInfo traceRequestProfileIdentFailed __asm__("d_09cfd3c4");
extern const char nameRequestProfileIdentFailed[] __asm__("s_09666298");
extern const CHBTraceInfo traceOnNewMissedCallsUpdate __asm__("d_09cfd3b8");
extern const char nameOnNewMissedCallsUpdate[] __asm__("s_096662e0");
extern const CHBTraceInfo traceOnNewMissedCallsCounterUpdate __asm__("d_09cfd3ac");
extern const char nameOnNewMissedCallsCounterUpdate[] __asm__("s_09666324");
extern const CHBTraceInfo traceBthsPBGetLastDialedNumbersHU __asm__("d_09cfd3a0");
extern const char nameBthsPBGetLastDialedNumbersHU[] __asm__("s_09666370");
extern const CHBTraceInfo traceBthsPBGetLastDialedNumbersME __asm__("d_09cfd394");
extern const char nameBthsPBGetLastDialedNumbersME[] __asm__("s_096663bc");
extern const CHBTraceInfo traceBthsPBGetLastAnsweredNumbersHU __asm__("d_09cfd388");
extern const char nameBthsPBGetLastAnsweredNumbersHU[] __asm__("s_09666408");
extern const CHBTraceInfo traceBthsPBGetLastAnsweredNumbersME __asm__("d_09cfd37c");
extern const char nameBthsPBGetLastAnsweredNumbersME[] __asm__("s_09666454");
extern const CHBTraceInfo traceBthsPBGetMissedNumbersHU __asm__("d_09cfd370");
extern const char nameBthsPBGetMissedNumbersHU[] __asm__("s_096664a0");
extern const CHBTraceInfo traceBthsPBGetMissedNumbersME __asm__("d_09cfd364");
extern const char nameBthsPBGetMissedNumbersME[] __asm__("s_096664e8");
extern const CHBTraceInfo traceOnAddressBookGetProfile __asm__("d_09cfd358");
extern const char nameOnAddressBookGetProfile[] __asm__("s_09666530");
extern const CHBTraceInfo traceResetSpeller __asm__("d_09cfd34c");
extern const char nameResetSpeller[] __asm__("s_09666574");

void staticInitBthsPhoneBookTraces(int initialize, int priority) __asm__("FUN_0883f550");

void staticInitBthsPhoneBookTraces(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceCtor, nameCtor);
    if (int c = g)
        traceInfoInit(&traceDtor, nameDtor);
    if (int c = g)
        traceInfoInit(&traceBthsPBGetStates, nameBthsPBGetStates);
    if (int c = g)
        traceInfoInit(&traceSendABEntries, nameSendABEntries);
    if (int c = g)
        traceInfoInit(&traceSendABList, nameSendABList);
    if (int c = g)
        traceInfoInit(&traceOnPbkGetBooks, nameOnPbkGetBooks);
    if (int c = g)
        traceInfoInit(&traceOnPbkReadProperty, nameOnPbkReadProperty);
    if (int c = g)
        traceInfoInit(&traceOnPbkReadEntry, nameOnPbkReadEntry);
    if (int c = g)
        traceInfoInit(&traceOnPbkDeleteEntry, nameOnPbkDeleteEntry);
    if (int c = g)
        traceInfoInit(&traceOnPbkDelete, nameOnPbkDelete);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnPbkCreateEntry, nameOnPbkCreateEntry);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookView, nameOnAddressBookView);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookWindow, nameOnAddressBookWindow);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookReadDetails, nameOnAddressBookReadDetails);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookSearchSpeller, nameOnAddressBookSearchSpeller);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookResolveNumbers, nameOnAddressBookResolveNumbers);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookCreateEntry, nameOnAddressBookCreateEntry);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookUpdateEntry, nameOnAddressBookUpdateEntry);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookDeleteEntry, nameOnAddressBookDeleteEntry);
    if (int c = g)
        traceInfoInit(&traceOnMEDataValidityUpdate, nameOnMEDataValidityUpdate);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnLastDialedNumbersHUUpdate, nameOnLastDialedNumbersHUUpdate);
    if (int c = g)
        traceInfoInit(&traceOnLastDialedNumbersMEUpdate, nameOnLastDialedNumbersMEUpdate);
    if (int c = g)
        traceInfoInit(&traceOnLastAnsweredNumbersHUUpdate, nameOnLastAnsweredNumbersHUUpdate);
    if (int c = g)
        traceInfoInit(&traceOnLastAnsweredNumbersMEUpdate, nameOnLastAnsweredNumbersMEUpdate);
    if (int c = g)
        traceInfoInit(&traceOnMissedNumbersHUUpdate, nameOnMissedNumbersHUUpdate);
    if (int c = g)
        traceInfoInit(&traceOnMissedNumbersMEUpdate, nameOnMissedNumbersMEUpdate);
    if (int c = g)
        traceInfoInit(&traceOnMissedCallIndicatorUpdate, nameOnMissedCallIndicatorUpdate);
    if (int c = g)
        traceInfoInit(&traceOnGetMissedCalls, nameOnGetMissedCalls);
    if (int c = g)
        traceInfoInit(&traceReadLDHU, nameReadLDHU);
    if (int c = g)
        traceInfoInit(&traceReadLDME, nameReadLDME);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceReadRCHU, nameReadRCHU);
    if (int c = g)
        traceInfoInit(&traceReadRCME, nameReadRCME);
    if (int c = g)
        traceInfoInit(&traceReadMCHU, nameReadMCHU);
    if (int c = g)
        traceInfoInit(&traceReadMCME, nameReadMCME);
    if (int c = g)
        traceInfoInit(&traceReadMT, nameReadMT);
    if (int c = g)
        traceInfoInit(&traceExploreADB, nameExploreADB);
    if (int c = g)
        traceInfoInit(&traceOnAdbStateUpdate, nameOnAdbStateUpdate);
    if (int c = g)
        traceInfoInit(&traceOnNewEntryAvailableUpdate, nameOnNewEntryAvailableUpdate);
    if (int c = g)
        traceInfoInit(&traceResponseViewResult, nameResponseViewResult);
    if (int c = g)
        traceInfoInit(&traceResponseGetEntryResult, nameResponseGetEntryResult);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceResponseInsertEntryResult, nameResponseInsertEntryResult);
    if (int c = g)
        traceInfoInit(&traceResponseUpdateEntryResult, nameResponseUpdateEntryResult);
    if (int c = g)
        traceInfoInit(&traceRequestUpdateEntryFailed, nameRequestUpdateEntryFailed);
    if (int c = g)
        traceInfoInit(&traceResponseSpellerResult, nameResponseSpellerResult);
    if (int c = g)
        traceInfoInit(&traceResponseResolvePhoneNumbersResult, nameResponseResolvePhoneNumbersResult);
    if (int c = g)
        traceInfoInit(&traceResponseDeleteEntryResult, nameResponseDeleteEntryResult);
    if (int c = g)
        traceInfoInit(&traceOnProfileInfoUpdate, nameOnProfileInfoUpdate);
    if (int c = g)
        traceInfoInit(&traceOnActiveProfileUpdate, nameOnActiveProfileUpdate);
    if (int c = g)
        traceInfoInit(&traceOnHomeProfileUpdate, nameOnHomeProfileUpdate);
    if (int c = g)
        traceInfoInit(&traceResponseProfileSizeResult, nameResponseProfileSizeResult);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceCollectProfileInfo, nameCollectProfileInfo);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookSetProfile, nameOnAddressBookSetProfile);
    if (int c = g)
        traceInfoInit(&traceResponseSelectActiveProfileResult, nameResponseSelectActiveProfileResult);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookTrustProfile, nameOnAddressBookTrustProfile);
    if (int c = g)
        traceInfoInit(&traceInitPBStruct, nameInitPBStruct);
    if (int c = g)
        traceInfoInit(&traceUpdateABEntry, nameUpdateABEntry);
    if (int c = g)
        traceInfoInit(&traceCalcCRC, nameCalcCRC);
    if (int c = g)
        traceInfoInit(&traceCategoriesFromBitfield, nameCategoriesFromBitfield);
    if (int c = g)
        traceInfoInit(&traceBitfieldFromCategories, nameBitfieldFromCategories);
    if (int c = g)
        traceInfoInit(&traceRequestResolvePhoneNumbersFailed, nameRequestResolvePhoneNumbersFailed);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceRequestStartViewFailed, nameRequestStartViewFailed);
    if (int c = g)
        traceInfoInit(&traceRequestViewWindowFailed, nameRequestViewWindowFailed);
    if (int c = g)
        traceInfoInit(&traceRequestStartSpellerFailed, nameRequestStartSpellerFailed);
    if (int c = g)
        traceInfoInit(&traceRequestSpellerAddCharsFailed, nameRequestSpellerAddCharsFailed);
    if (int c = g)
        traceInfoInit(&traceRequestSpellerRemoveCharFailed, nameRequestSpellerRemoveCharFailed);
    if (int c = g)
        traceInfoInit(&traceRequestSelectActiveProfileFailed, nameRequestSelectActiveProfileFailed);
    if (int c = g)
        traceInfoInit(&traceRequestSetPINFailed, nameRequestSetPINFailed);
    if (int c = g)
        traceInfoInit(&traceRequestProfileSizeFailed, nameRequestProfileSizeFailed);
    if (int c = g)
        traceInfoInit(&traceResponseSavePINresult, nameResponseSavePINresult);
    if (int c = g)
        traceInfoInit(&traceRequestSavePINFailed, nameRequestSavePINFailed);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceResponseInvalidData, nameResponseInvalidData);
    if (int c = g)
        traceInfoInit(&traceResponseProfileIdentResult, nameResponseProfileIdentResult);
    if (int c = g)
        traceInfoInit(&traceRequestProfileIdentFailed, nameRequestProfileIdentFailed);
    if (int c = g)
        traceInfoInit(&traceOnNewMissedCallsUpdate, nameOnNewMissedCallsUpdate);
    if (int c = g)
        traceInfoInit(&traceOnNewMissedCallsCounterUpdate, nameOnNewMissedCallsCounterUpdate);
    if (int c = g)
        traceInfoInit(&traceBthsPBGetLastDialedNumbersHU, nameBthsPBGetLastDialedNumbersHU);
    if (int c = g)
        traceInfoInit(&traceBthsPBGetLastDialedNumbersME, nameBthsPBGetLastDialedNumbersME);
    if (int c = g)
        traceInfoInit(&traceBthsPBGetLastAnsweredNumbersHU, nameBthsPBGetLastAnsweredNumbersHU);
    if (int c = g)
        traceInfoInit(&traceBthsPBGetLastAnsweredNumbersME, nameBthsPBGetLastAnsweredNumbersME);
    if (int c = g)
        traceInfoInit(&traceBthsPBGetMissedNumbersHU, nameBthsPBGetMissedNumbersHU);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceBthsPBGetMissedNumbersME, nameBthsPBGetMissedNumbersME);
    if (int c = g)
        traceInfoInit(&traceOnAddressBookGetProfile, nameOnAddressBookGetProfile);
    if (int c = g)
        traceInfoInit(&traceResetSpeller, nameResetSpeller);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceResetSpeller);
    if (int c = g)
        traceInfoFini(&traceOnAddressBookGetProfile);
    if (int c = g)
        traceInfoFini(&traceBthsPBGetMissedNumbersME);
    if (int c = g)
        traceInfoFini(&traceBthsPBGetMissedNumbersHU);
    if (int c = g)
        traceInfoFini(&traceBthsPBGetLastAnsweredNumbersME);
    if (int c = g)
        traceInfoFini(&traceBthsPBGetLastAnsweredNumbersHU);
    if (int c = g)
        traceInfoFini(&traceBthsPBGetLastDialedNumbersME);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceBthsPBGetLastDialedNumbersHU);
    if (int c = g)
        traceInfoFini(&traceOnNewMissedCallsCounterUpdate);
    if (int c = g)
        traceInfoFini(&traceOnNewMissedCallsUpdate);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceRequestProfileIdentFailed);
    if (int c = g)
        traceInfoFini(&traceResponseProfileIdentResult);
    if (int c = g)
        traceInfoFini(&traceResponseInvalidData);
    if (int c = g)
        traceInfoFini(&traceRequestSavePINFailed);
    if (int c = g)
        traceInfoFini(&traceResponseSavePINresult);
    if (int c = g)
        traceInfoFini(&traceRequestProfileSizeFailed);
    if (int c = g)
        traceInfoFini(&traceRequestSetPINFailed);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceRequestSelectActiveProfileFailed);
    if (int c = g)
        traceInfoFini(&traceRequestSpellerRemoveCharFailed);
    if (int c = g)
        traceInfoFini(&traceRequestSpellerAddCharsFailed);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceRequestStartSpellerFailed);
    if (int c = g)
        traceInfoFini(&traceRequestViewWindowFailed);
    if (int c = g)
        traceInfoFini(&traceRequestStartViewFailed);
    if (int c = g)
        traceInfoFini(&traceRequestResolvePhoneNumbersFailed);
    if (int c = g)
        traceInfoFini(&traceBitfieldFromCategories);
    if (int c = g)
        traceInfoFini(&traceCategoriesFromBitfield);
    if (int c = g)
        traceInfoFini(&traceCalcCRC);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceUpdateABEntry);
    if (int c = g)
        traceInfoFini(&traceInitPBStruct);
    if (int c = g)
        traceInfoFini(&traceOnAddressBookTrustProfile);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceResponseSelectActiveProfileResult);
    if (int c = g)
        traceInfoFini(&traceOnAddressBookSetProfile);
    if (int c = g)
        traceInfoFini(&traceCollectProfileInfo);
    if (int c = g)
        traceInfoFini(&traceResponseProfileSizeResult);
    if (int c = g)
        traceInfoFini(&traceOnHomeProfileUpdate);
    if (int c = g)
        traceInfoFini(&traceOnActiveProfileUpdate);
    if (int c = g)
        traceInfoFini(&traceOnProfileInfoUpdate);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceResponseDeleteEntryResult);
    if (int c = g)
        traceInfoFini(&traceResponseResolvePhoneNumbersResult);
    if (int c = g)
        traceInfoFini(&traceResponseSpellerResult);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceRequestUpdateEntryFailed);
    if (int c = g)
        traceInfoFini(&traceResponseUpdateEntryResult);
    if (int c = g)
        traceInfoFini(&traceResponseInsertEntryResult);
    if (int c = g)
        traceInfoFini(&traceResponseGetEntryResult);
    if (int c = g)
        traceInfoFini(&traceResponseViewResult);
    if (int c = g)
        traceInfoFini(&traceOnNewEntryAvailableUpdate);
    if (int c = g)
        traceInfoFini(&traceOnAdbStateUpdate);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceExploreADB);
    if (int c = g)
        traceInfoFini(&traceReadMT);
    if (int c = g)
        traceInfoFini(&traceReadMCME);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceReadMCHU);
    if (int c = g)
        traceInfoFini(&traceReadRCME);
    if (int c = g)
        traceInfoFini(&traceReadRCHU);
    if (int c = g)
        traceInfoFini(&traceReadLDME);
    if (int c = g)
        traceInfoFini(&traceReadLDHU);
    if (int c = g)
        traceInfoFini(&traceOnGetMissedCalls);
    if (int c = g)
        traceInfoFini(&traceOnMissedCallIndicatorUpdate);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnMissedNumbersMEUpdate);
    if (int c = g)
        traceInfoFini(&traceOnMissedNumbersHUUpdate);
    if (int c = g)
        traceInfoFini(&traceOnLastAnsweredNumbersMEUpdate);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnLastAnsweredNumbersHUUpdate);
    if (int c = g)
        traceInfoFini(&traceOnLastDialedNumbersMEUpdate);
    if (int c = g)
        traceInfoFini(&traceOnLastDialedNumbersHUUpdate);
    if (int c = g)
        traceInfoFini(&traceOnMEDataValidityUpdate);
    if (int c = g)
        traceInfoFini(&traceOnAddressBookDeleteEntry);
    if (int c = g)
        traceInfoFini(&traceOnAddressBookUpdateEntry);
    if (int c = g)
        traceInfoFini(&traceOnAddressBookCreateEntry);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnAddressBookResolveNumbers);
    if (int c = g)
        traceInfoFini(&traceOnAddressBookSearchSpeller);
    if (int c = g)
        traceInfoFini(&traceOnAddressBookReadDetails);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnAddressBookWindow);
    if (int c = g)
        traceInfoFini(&traceOnAddressBookView);
    if (int c = g)
        traceInfoFini(&traceOnPbkCreateEntry);
    if (int c = g)
        traceInfoFini(&traceOnPbkDelete);
    if (int c = g)
        traceInfoFini(&traceOnPbkDeleteEntry);
    if (int c = g)
        traceInfoFini(&traceOnPbkReadEntry);
    if (int c = g)
        traceInfoFini(&traceOnPbkReadProperty);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnPbkGetBooks);
    if (int c = g)
        traceInfoFini(&traceSendABList);
    if (int c = g)
        traceInfoFini(&traceSendABEntries);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceBthsPBGetStates);
    if (int c = g)
        traceInfoFini(&traceDtor);
    if (int c = g)
        traceInfoFini(&traceCtor);
}
