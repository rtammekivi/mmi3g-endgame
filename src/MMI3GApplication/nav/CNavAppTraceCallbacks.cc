/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CHBTrace.h"
#include "CNavAppTraceListener.h"

struct SDebugCommand;
struct SDebugArgument;

void readArgument(const SDebugCommand *command, const SDebugArgument *argument, int *value) __asm__("FUN_0807c07c");
void readArgument(const SDebugCommand *command, const SDebugArgument *argument, CHBString *value) __asm__("FUN_0807c09c");

extern const SDebugCommand etcSendACLineCommandCommand __asm__("d_09a6d954");
extern const SDebugArgument etcSendACLineText __asm__("d_09a6d944");
extern const SDebugCommand etcSetMetricSystemCommand __asm__("d_09a6d928");
extern const SDebugArgument etcSetMetricSystemMetricSystem __asm__("d_09a6d918");
extern const SDebugCommand etcSetLanguageCommand __asm__("d_09a6d8fc");
extern const SDebugArgument etcSetLanguageLanguage __asm__("d_09a6d8ec");
extern const SDebugCommand etcSetListOptionsCommand __asm__("d_09a6d8d0");
extern const SDebugArgument etcSetListOptionsListType __asm__("d_09a6d8c0");
extern const SDebugArgument etcSetListOptionsEnable __asm__("d_09a6d8b0");
extern const SDebugArgument etcSetListOptionsMinSegments __asm__("d_09a6d8a0");
extern const SDebugArgument etcSetListOptionsMaxSegments __asm__("d_09a6d890");
extern const SDebugArgument etcSetListOptionsMinDistance __asm__("d_09a6d880");
extern const SDebugArgument etcSetListOptionsMaxDistance __asm__("d_09a6d870");
extern const SDebugArgument etcSetListOptionsShrinkList __asm__("d_09a6d860");
extern const SDebugCommand ricCalculateStopoverCommand __asm__("d_09a6d630");
extern const SDebugArgument ricCalculateStopoverPositionIndex __asm__("d_09a6d620");
extern const SDebugCommand ricStartGuidanceCommand __asm__("d_09a6d5e8");
extern const SDebugArgument ricStartGuidanceIndex __asm__("d_09a6d5d8");
extern const SDebugCommand liStartSpellerCommand __asm__("d_09a6d590");
extern const SDebugArgument liStartSpellerSelectionCriterion __asm__("d_09a6d580");
extern const SDebugArgument liStartSpellerInitialInput __asm__("d_09a6d570");
extern const SDebugArgument liStartSpellerRemoveZipCode __asm__("d_09a6d560");
extern const SDebugArgument liStartSpellerRemoveTown __asm__("d_09a6d550");
extern const SDebugArgument liStartSpellerRemoveStreet __asm__("d_09a6d540");
extern const SDebugCommand liStartMultiCriteriaSpellerCommand __asm__("d_09a6d524");
extern const SDebugArgument liStartMultiCriteriaSpellerSelectionCriterion1 __asm__("d_09a6d514");
extern const SDebugArgument liStartMultiCriteriaSpellerSelectionCriterion2 __asm__("d_09a6d504");
extern const SDebugArgument liStartMultiCriteriaSpellerRemoveZipCode __asm__("d_09a6d4f4");
extern const SDebugArgument liStartMultiCriteriaSpellerRemoveTown __asm__("d_09a6d4e4");
extern const SDebugArgument liStartMultiCriteriaSpellerRemoveStreet __asm__("d_09a6d4d4");
extern const SDebugArgument liStartMultiCriteriaSpellerEnableAmbiguousList __asm__("d_09a6d4c4");
extern const SDebugCommand liSPAddCharacterCommand __asm__("d_09a6d4a8");
extern const SDebugArgument liSPAddCharacterCharacter __asm__("d_09a6d498");
extern const SDebugCommand liSPSelectListItemCommand __asm__("d_09a6d40c");
extern const SDebugArgument liSPSelectListItemItemIndex __asm__("d_09a6d3fc");
extern const SDebugCommand liSPSetInputCommand __asm__("d_09a6d3e0");
extern const SDebugArgument liSPSetInputInput __asm__("d_09a6d3d0");
extern const SDebugArgument liSPSetInputAutoSelectInput __asm__("d_09a6d3c0");
extern const SDebugCommand liSPRequestValueListCommand __asm__("d_09a6d3a4");
extern const SDebugArgument liSPRequestValueListAnchorItem __asm__("d_09a6d394");
extern const SDebugArgument liSPRequestValueListNextPage __asm__("d_09a6d384");
extern const SDebugCommand poiAddCharacterCommand __asm__("d_09a6d15c");
extern const SDebugArgument poiAddCharacterCharacter __asm__("d_09a6d14c");
extern const SDebugCommand poiRequestValueListCommand __asm__("d_09a6d0f8");
extern const SDebugArgument poiRequestValueListAnchor __asm__("d_09a6d0e8");
extern const SDebugArgument poiRequestValueListNextPage __asm__("d_09a6d0d8");
extern const SDebugArgument poiRequestValueListJumpToTopOfList __asm__("d_09a6d0c8");
extern const SDebugCommand poiRequestValueListByIndexCommand __asm__("d_09a6d0ac");
extern const SDebugArgument poiRequestValueListByIndexIndex __asm__("d_09a6d09c");
extern const SDebugArgument poiRequestValueListByIndexNextPage __asm__("d_09a6d08c");
extern const SDebugArgument poiRequestValueListByIndexJumpToTopOfList __asm__("d_09a6d07c");
extern const SDebugCommand poiSelectInputCommand __asm__("d_09a6d060");
extern const SDebugArgument poiSelectInputRefine __asm__("d_09a6d050");
extern const SDebugCommand poiSetInputCommand __asm__("d_09a6d034");
extern const SDebugArgument poiSetInputInput __asm__("d_09a6d024");
extern const SDebugArgument poiSetInputAutoSelectInput __asm__("d_09a6d014");
extern const SDebugArgument poiSetInputRefine __asm__("d_09a6d004");
extern const SDebugCommand poiSelectListItemCommand __asm__("d_09a6cfcc");
extern const SDebugArgument poiSelectListItemIndex __asm__("d_09a6cfbc");
extern const SDebugArgument poiSelectListItemRefine __asm__("d_09a6cfac");
extern const SDebugCommand poiGetDetailsCommand __asm__("d_09a6cf90");
extern const SDebugArgument poiGetDetailsIndex __asm__("d_09a6cf80");
extern const SDebugCommand soUpdateVicinityDescriptionCommand __asm__("d_09a6cf64");
extern const SDebugArgument soUpdateVicinityDescriptionUpdate __asm__("d_09a6cf54");
extern const SDebugArgument soUpdateVicinityDescriptionIntervall __asm__("d_09a6cf44");
extern const SDebugArgument soUpdateVicinityDescriptionRequestSignpost __asm__("d_09a6cf34");
extern CSGNavListener navAppCallbackListener __asm__("d_09a6da88");
extern const char s_separator[] __asm__("s_093ecbf0");
extern const char s_callbackETCSendACLineCommandCommand[] __asm__("s_093ecd14");
extern const char s_navAppCtrl[] __asm__("s_093ecbc8");
extern const char s_callbackETCSetMetricSystemIMetricSystem[] __asm__("s_093ecd40");
extern const char s_callbackETCSetLanguageILanguage[] __asm__("s_093ecd70");
extern const char s_callbackETCSetListOptionsListTypeEnableMinSegmentsMaxSegments[] __asm__("s_093ecd98");
extern const char s_callbackRICAlterRouteOptionsP[] __asm__("s_093ecfa0");
extern const char s_callbackRICCalculateStopoverIndex[] __asm__("s_093ecfe8");
extern const char s_callbackRICStartGuidanceIndex[] __asm__("s_093ed038");
extern const char s_callbackLIStartSpellerCriterionInitialInputRemoveZipRemoveTown[] __asm__("s_093ed060");
extern const char s_callbackLIStartMultiCriteriaSpellerCriterion1Criterion2RemoveZipRemoveTown[] __asm__("s_093ed0c8");
extern const char s_empty[] __asm__("s_093ec9d0");
extern const char s_callbackLISPAddCharacterCharacter[] __asm__("s_093ed154");
extern const char s_callbackLISPSelectListItemItemIndex[] __asm__("s_093ed200");
extern const char s_callbackLISPSetInputInputStrAutoSelectInput[] __asm__("s_093ed22c");
extern const char s_callbackLISPRequestValueListAnchorItemNextPage[] __asm__("s_093ed268");
extern const char s_callbackPOIAddCharacterCharacter[] __asm__("s_093ed2d8");
extern const char s_callbackPOIRequestValueListAnchorNextPageJumpToTopOfList[] __asm__("s_093ed340");
extern const char s_callbackPOIRequestValueListByIndexIndexNextPageJumpToTopOfList[] __asm__("s_093ed38c");
extern const char s_callbackPOISelectInputRefine[] __asm__("s_093ed3dc");
extern const char s_callbackPOISetInputInputStrAutoSelectInputRefine[] __asm__("s_093ed400");
extern const char s_callbackPOISelectListItemIndexRefine[] __asm__("s_093ed468");
extern const char s_callbackPOIGetDetailsIndex[] __asm__("s_093ed49c");
extern const char s_callbackSOUpdateVicinityDescriptionIUpdateIIntervallRequestSignpost[] __asm__("s_093ed4c0");
extern const char s_receivedAnEvent[] __asm__("s_093ecbb4");
extern const char s_receivedLIGetStateResult[] __asm__("s_093ecbd4");
extern const CHBTraceInfo traceBaseTraceCallbacks __asm__("d_09a6dab0");

int callbackEtcSendACLineCommand() __asm__("FUN_081275fc");
int callbackEtcSendACLineCommand()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    CHBString command;
    readArgument(&etcSendACLineCommandCommand, &etcSendACLineText, &command);
    trace.info(s_separator);
    trace.info(s_callbackETCSendACLineCommandCommand, command.c_str());
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestETC_SendACLineCommand(&navAppCallbackListener, command);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackEtcSetMetricSystem() __asm__("FUN_081276b4");
int callbackEtcSetMetricSystem()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int metricSystem;
    readArgument(&etcSetMetricSystemCommand, &etcSetMetricSystemMetricSystem, &metricSystem);
    trace.info(s_separator);
    trace.info(s_callbackETCSetMetricSystemIMetricSystem, metricSystem);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestETC_SetMetricSystem((unsigned)metricSystem);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackEtcSetLanguage() __asm__("FUN_08127754");
int callbackEtcSetLanguage()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int language;
    readArgument(&etcSetLanguageCommand, &etcSetLanguageLanguage, &language);
    trace.info(s_separator);
    trace.info(s_callbackETCSetLanguageILanguage, language);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestETC_SetLanguage((unsigned)language, 0, 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackEtcSetListOptions() __asm__("FUN_081277fc");
int callbackEtcSetListOptions()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int listType;
    int enable;
    int minSegments;
    int maxSegments;
    int minDistance;
    int maxDistance;
    int shrinkList;
    readArgument(&etcSetListOptionsCommand, &etcSetListOptionsListType, &listType);
    readArgument(&etcSetListOptionsCommand, &etcSetListOptionsEnable, &enable);
    readArgument(&etcSetListOptionsCommand, &etcSetListOptionsMinSegments, &minSegments);
    readArgument(&etcSetListOptionsCommand, &etcSetListOptionsMaxSegments, &maxSegments);
    readArgument(&etcSetListOptionsCommand, &etcSetListOptionsMinDistance, &minDistance);
    readArgument(&etcSetListOptionsCommand, &etcSetListOptionsMaxDistance, &maxDistance);
    readArgument(&etcSetListOptionsCommand, &etcSetListOptionsShrinkList, &shrinkList);
    trace.info(s_separator);
    trace.info(s_callbackETCSetListOptionsListTypeEnableMinSegmentsMaxSegments, listType, enable, minSegments, maxSegments, minDistance, maxDistance, shrinkList);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestETC_SetListOptions((unsigned)listType, enable > 0, minSegments, maxSegments, minDistance, maxDistance, shrinkList > 0);
    CSGNavLiPoiProxy::releaseInstance(navApp);
    return 1;
}

int callbackRicAlterRouteOptions(int preference) __asm__("FUN_08127f8c");
int callbackRicAlterRouteOptions(int preference)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    trace.info(s_separator);
    trace.info(s_callbackRICAlterRouteOptionsP, preference);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestRIC_AlterRouteOptions(&navAppCallbackListener, CNavRouteOption(2));
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackRicCalculateStopover() __asm__("FUN_081280c0");
int callbackRicCalculateStopover()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int index;
    readArgument(&ricCalculateStopoverCommand, &ricCalculateStopoverPositionIndex, &index);
    trace.info(s_separator);
    trace.info(s_callbackRICCalculateStopoverIndex, index);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestRIC_CalculateStopover(&navAppCallbackListener, index);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackRicStartGuidance() __asm__("FUN_081281ec");
int callbackRicStartGuidance()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int index;
    readArgument(&ricStartGuidanceCommand, &ricStartGuidanceIndex, &index);
    trace.info(s_separator);
    trace.info(s_callbackRICStartGuidanceIndex, index);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestRIC_StartGuidance(&navAppCallbackListener, index);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackLiStartSpeller() __asm__("FUN_0812828c");
int callbackLiStartSpeller()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int criterion;
    int removeZip;
    int removeTown;
    int removeStreet;
    readArgument(&liStartSpellerCommand, &liStartSpellerSelectionCriterion, &criterion);
    CHBString initialInput;
    readArgument(&liStartSpellerCommand, &liStartSpellerInitialInput, &initialInput);
    readArgument(&liStartSpellerCommand, &liStartSpellerRemoveZipCode, &removeZip);
    readArgument(&liStartSpellerCommand, &liStartSpellerRemoveTown, &removeTown);
    readArgument(&liStartSpellerCommand, &liStartSpellerRemoveStreet, &removeStreet);
    trace.info(s_separator);
    trace.info(s_callbackLIStartSpellerCriterionInitialInputRemoveZipRemoveTown, criterion, initialInput.c_str(), removeZip, removeTown, removeStreet);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestLI_StartSpeller(&navAppCallbackListener, (unsigned)criterion, initialInput, removeZip != 0, removeTown != 0, removeStreet != 0, 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackLiStartMultiCriteriaSpeller() __asm__("FUN_081283c0");
int callbackLiStartMultiCriteriaSpeller()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int criterion1;
    int criterion2;
    int removeZip;
    int removeTown;
    int removeStreet;
    int isAmbiguousListEnabled;
    readArgument(&liStartMultiCriteriaSpellerCommand, &liStartMultiCriteriaSpellerSelectionCriterion1, &criterion1);
    readArgument(&liStartMultiCriteriaSpellerCommand, &liStartMultiCriteriaSpellerSelectionCriterion2, &criterion2);
    readArgument(&liStartMultiCriteriaSpellerCommand, &liStartMultiCriteriaSpellerRemoveZipCode, &removeZip);
    readArgument(&liStartMultiCriteriaSpellerCommand, &liStartMultiCriteriaSpellerRemoveTown, &removeTown);
    readArgument(&liStartMultiCriteriaSpellerCommand, &liStartMultiCriteriaSpellerRemoveStreet, &removeStreet);
    readArgument(&liStartMultiCriteriaSpellerCommand, &liStartMultiCriteriaSpellerEnableAmbiguousList, &isAmbiguousListEnabled);
    trace.info(s_separator);
    trace.info(s_callbackLIStartMultiCriteriaSpellerCriterion1Criterion2RemoveZipRemoveTown, criterion1, criterion2, removeZip, removeTown, removeStreet, isAmbiguousListEnabled);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestLI_StartMultiCriteriaSpeller(&navAppCallbackListener, (unsigned)criterion1, (unsigned)criterion2, CHBString(s_empty), removeZip != 0, removeTown != 0, removeStreet != 0, isAmbiguousListEnabled != 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackLiSpAddCharacter() __asm__("FUN_08128518");
int callbackLiSpAddCharacter()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    CHBString character;
    readArgument(&liSPAddCharacterCommand, &liSPAddCharacterCharacter, &character);
    trace.info(s_separator);
    trace.info(s_callbackLISPAddCharacterCharacter, character.c_str());
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestLI_AddCharacter(&navAppCallbackListener, character);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackLiSpSelectListItem() __asm__("FUN_081287e0");
int callbackLiSpSelectListItem()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int index;
    readArgument(&liSPSelectListItemCommand, &liSPSelectListItemItemIndex, &index);
    trace.info(s_separator);
    trace.info(s_callbackLISPSelectListItemItemIndex, index);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestLI_SelectListItem(&navAppCallbackListener, index);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackLiSpSetInput() __asm__("FUN_08128880");
int callbackLiSpSetInput()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    CHBString input;
    int autoSelectInput;
    readArgument(&liSPSetInputCommand, &liSPSetInputInput, &input);
    readArgument(&liSPSetInputCommand, &liSPSetInputAutoSelectInput, &autoSelectInput);
    trace.info(s_separator);
    trace.info(s_callbackLISPSetInputInputStrAutoSelectInput, input.c_str(), autoSelectInput);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestLI_SetInput(&navAppCallbackListener, input, autoSelectInput > 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackLiSpRequestValueList() __asm__("FUN_08128958");
int callbackLiSpRequestValueList()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    CHBString anchor;
    int nextPage;
    readArgument(&liSPRequestValueListCommand, &liSPRequestValueListAnchorItem, &anchor);
    readArgument(&liSPRequestValueListCommand, &liSPRequestValueListNextPage, &nextPage);
    trace.info(s_separator);
    trace.info(s_callbackLISPRequestValueListAnchorItemNextPage, anchor.c_str(), nextPage);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestLI_RequestValueList(&navAppCallbackListener, anchor, nextPage > 0, 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiAddCharacter() __asm__("FUN_08128b44");
int callbackPoiAddCharacter()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    CHBString character;
    readArgument(&poiAddCharacterCommand, &poiAddCharacterCharacter, &character);
    trace.info(s_separator);
    trace.info(s_callbackPOIAddCharacterCharacter, character.c_str());
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestPOI_AddCharacter(&navAppCallbackListener, character);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiRequestValueList() __asm__("FUN_08128d04");
int callbackPoiRequestValueList()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    CHBString anchor;
    int nextPage;
    int jumpToTopOfList;
    readArgument(&poiRequestValueListCommand, &poiRequestValueListAnchor, &anchor);
    readArgument(&poiRequestValueListCommand, &poiRequestValueListNextPage, &nextPage);
    readArgument(&poiRequestValueListCommand, &poiRequestValueListJumpToTopOfList, &jumpToTopOfList);
    trace.info(s_separator);
    trace.info(s_callbackPOIRequestValueListAnchorNextPageJumpToTopOfList, anchor.c_str(), nextPage, jumpToTopOfList);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestPOI_RequestValueList(&navAppCallbackListener, anchor, nextPage > 0, jumpToTopOfList > 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiRequestValueListByIndex() __asm__("FUN_08128dfc");
int callbackPoiRequestValueListByIndex()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int index;
    int nextPage;
    int jumpToTopOfList;
    readArgument(&poiRequestValueListByIndexCommand, &poiRequestValueListByIndexIndex, &index);
    readArgument(&poiRequestValueListByIndexCommand, &poiRequestValueListByIndexNextPage, &nextPage);
    readArgument(&poiRequestValueListByIndexCommand, &poiRequestValueListByIndexJumpToTopOfList, &jumpToTopOfList);
    trace.info(s_separator);
    trace.info(s_callbackPOIRequestValueListByIndexIndexNextPageJumpToTopOfList, index, nextPage, jumpToTopOfList);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestPOI_RequestValueListByIndex(&navAppCallbackListener, index, nextPage > 0, jumpToTopOfList > 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiSelectInput() __asm__("FUN_08128ed4");
int callbackPoiSelectInput()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int refine;
    readArgument(&poiSelectInputCommand, &poiSelectInputRefine, &refine);
    trace.info(s_separator);
    trace.info(s_callbackPOISelectInputRefine, refine);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestPOI_SelectInput(&navAppCallbackListener, refine > 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiSetInput() __asm__("FUN_08128f78");
int callbackPoiSetInput()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    CHBString input;
    int autoSelectInput;
    int refine;
    readArgument(&poiSetInputCommand, &poiSetInputInput, &input);
    readArgument(&poiSetInputCommand, &poiSetInputAutoSelectInput, &autoSelectInput);
    readArgument(&poiSetInputCommand, &poiSetInputRefine, &refine);
    trace.info(s_separator);
    trace.info(s_callbackPOISetInputInputStrAutoSelectInputRefine, input.c_str(), autoSelectInput, refine);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestPOI_SetInput(&navAppCallbackListener, input, autoSelectInput > 0, refine > 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiSelectListItem() __asm__("FUN_08129100");
int callbackPoiSelectListItem()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int index;
    int refine;
    readArgument(&poiSelectListItemCommand, &poiSelectListItemIndex, &index);
    readArgument(&poiSelectListItemCommand, &poiSelectListItemRefine, &refine);
    trace.info(s_separator);
    trace.info(s_callbackPOISelectListItemIndexRefine, index, refine);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestPOI_SelectListItem(&navAppCallbackListener, index, refine > 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiGetDetails() __asm__("FUN_081291b8");
int callbackPoiGetDetails()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int index;
    readArgument(&poiGetDetailsCommand, &poiGetDetailsIndex, &index);
    trace.info(s_separator);
    trace.info(s_callbackPOIGetDetailsIndex, index);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestPOI_GetDetails(&navAppCallbackListener, index);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackSoUpdateVicinityDescription() __asm__("FUN_08129258");
int callbackSoUpdateVicinityDescription()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int update;
    int interval;
    int requestSignpost;
    readArgument(&soUpdateVicinityDescriptionCommand, &soUpdateVicinityDescriptionUpdate, &update);
    readArgument(&soUpdateVicinityDescriptionCommand, &soUpdateVicinityDescriptionIntervall, &interval);
    readArgument(&soUpdateVicinityDescriptionCommand, &soUpdateVicinityDescriptionRequestSignpost, &requestSignpost);
    trace.info(s_separator);
    trace.info(s_callbackSOUpdateVicinityDescriptionIUpdateIIntervallRequestSignpost, update, interval, requestSignpost);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestSO_UpdateVicinityDescription(update > 0, interval, requestSignpost > 0, 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

void CNavAppTraceListener::processEvent(const CNavAppTraceEvent &event)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    if (trace.isEnabled(64))
        trace.debug(s_receivedAnEvent);
    if (event.m_id == 0x80000002) {
        CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
        if (trace.isEnabled(64))
            trace.debug(s_receivedLIGetStateResult);
        m_inputState = navApp->getLI_State();
        CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    }
}
