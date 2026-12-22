/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo requestTrace __asm__("d_09d7f458");
extern const char sourceFile[] __asm__("s_099b22c8");
extern const char afaAbortRequest[] __asm__("s_099b5d44");
extern const char afaRepeatRequest[] __asm__("s_099b5d68");
extern const char afaSetModeRequest[] __asm__("s_099b5d8c");
extern const char etcSetDemoModeRequest[] __asm__("s_099b5db4");
extern const char etcSetMetricSystemRequest[] __asm__("s_099b5de0");
extern const char etcSetDemoModeSpeedRequest[] __asm__("s_099b5e10");
extern const char dmLastDestinationsAddRequest[] __asm__("s_099b5e40");
extern const char dmLastDestinationsDeleteAllRequest[] __asm__("s_099b5e70");
extern const char dmLastDestinationsDeleteRequest[] __asm__("s_099b5ea8");
extern const char dmLastDestinationsGetRequest[] __asm__("s_099b5edc");
extern const char dmLastDestinationsReplaceRequest[] __asm__("s_099b5f0c");
extern const char dmRecentRoutesAddRequest[] __asm__("s_099b5f40");
extern const char dmRecentRoutesDeleteAllRequest[] __asm__("s_099b5f6c");
extern const char dmRecentRoutesDeleteRequest[] __asm__("s_099b5fa0");
extern const char dmRecentRoutesGetRequest[] __asm__("s_099b5fd0");
extern const char dmRecentRoutesReplaceRequest[] __asm__("s_099b5ffc");
extern const char liGetStateRequest[] __asm__("s_099b602c");
extern const char liRestoreStateRequest[] __asm__("s_099b6054");
extern const char liSetCurrentLDRequest[] __asm__("s_099b6080");
extern const char lispAddCharacterRequest[] __asm__("s_099b60ac");
extern const char lispCancelSpellerRequest[] __asm__("s_099b60d8");
extern const char lispDeleteAllCharactersRequest[] __asm__("s_099b6104");
extern const char lispRequestValueListRequest[] __asm__("s_099b6138");
extern const char lispSelectInputRequest[] __asm__("s_099b6168");
extern const char lispSelectListItemRequest[] __asm__("s_099b6194");
extern const char lispSetInputRequest[] __asm__("s_099b61c4");
extern const char lispUndoCharacterRequest[] __asm__("s_099b61ec");
extern const char liStartMultiCriteriaSpellerRequest[] __asm__("s_099b6218");
extern const char liStartSpellerRequest[] __asm__("s_099b6250");
extern const char rgSetDefaultRouteOptionsRequest[] __asm__("s_099b627c");
extern const char rgSetRouteOptionsRequest[] __asm__("s_099b62b0");
extern const char rgStartGuidanceRouteRequest[] __asm__("s_099b62dc");
extern const char rgStopGuidanceRequest[] __asm__("s_099b630c");
extern const char rgRestartGuidanceRequest[] __asm__("s_099b6338");
extern const char rgSetPositionRequest[] __asm__("s_099b6364");
extern const char liGetCurrentStateRequest[] __asm__("s_099b638c");
extern const char poiSetContextRequest[] __asm__("s_099b63b8");
extern const char poiStartSpellerAlongRouteRequest[] __asm__("s_099b63e0");
extern const char poiGetDetailsRequest[] __asm__("s_099b6414");
extern const char poiSelectSelectionCriteriaRequest[] __asm__("s_099b643c");
extern const char getDetailsForLDRequest[] __asm__("s_099b6474");
extern const char sdsFileFromDBIDGetRequest[] __asm__("s_099b64a0");
extern const char sdsFileGetRequest[] __asm__("s_099b64d0");
extern const char sdsFileInfoRequest[] __asm__("s_099b64f8");
extern const char sdsFileStatusRequest[] __asm__("s_099b6520");
extern const char sdsFileWaitRequest[] __asm__("s_099b6548");
extern const char sdsSetPoiModeRequest[] __asm__("s_099b6570");
extern const char sdsSetDestinationRequest[] __asm__("s_099b6598");
extern const char sdsSetPoiAttributeRequest[] __asm__("s_099b65c4");
extern const char rrdStartCalculationRequest[] __asm__("s_099b65f4");
extern const char rrdStopCalculationRequest[] __asm__("s_099b6624");
extern const char rgDetourSetRequest[] __asm__("s_099b6654");
extern const char rgDetourRemoveRequest[] __asm__("s_099b667c");
extern const char liGetLocationDescriptionTransformRequest[] __asm__("s_099b66a8");
extern const char rmMakeRoutePersistentRequest[] __asm__("s_099b66e4");
extern const char sdsNaviInfoRequest[] __asm__("s_099b6714");
extern const char poiSetSortOrderRequest[] __asm__("s_099b673c");
extern const char rrdStartCalculationForValueListRequest[] __asm__("s_099b6768");
extern const char audioTriggerRequest[] __asm__("s_099b67a4");
extern const char rgCalculateRouteRequest[] __asm__("s_099b67cc");
extern const char rgStartGuidanceCalculatedRouteRequest[] __asm__("s_099b67f8");
extern const char liTryBestMatchRequest[] __asm__("s_099b6834");
extern const char rgSetRouteGuidanceModeRequest[] __asm__("s_099b6860");
extern const char etcGetCountryAbbreviationRequest[] __asm__("s_099b6894");
extern const char sdsPoiShortcutSetRequest[] __asm__("s_099b68c8");
extern const char rrdStartCalculationForPositionRequest[] __asm__("s_099b68f4");
extern const char sdsAbortRequest[] __asm__("s_099b6930");
extern const char trStartTraceRecordingRequest[] __asm__("s_099b6954");
extern const char trStopTraceRecordingRequest[] __asm__("s_099b6984");
extern const char trStoreTraceRequest[] __asm__("s_099b69b4");
extern const char trRenameTraceRequest[] __asm__("s_099b69dc");
extern const char trDeleteTraceRequest[] __asm__("s_099b6a04");
extern const char trDeleteAllTracesRequest[] __asm__("s_099b6a2c");
extern const char trStartGuidanceRequest[] __asm__("s_099b6a58");
extern const char trRestartGuidanceAfterRebootRequest[] __asm__("s_099b6a84");
extern const char rmRouteAddRequest[] __asm__("s_099b6abc");
extern const char rmRouteDeleteRequest[] __asm__("s_099b6ae4");
extern const char rmRouteDeleteAllRequest[] __asm__("s_099b6b0c");
extern const char rmRouteGetRequest[] __asm__("s_099b6b38");
extern const char rmRouteRenameRequest[] __asm__("s_099b6b60");
extern const char sdsNaviDestinationDataTypeGetRequest[] __asm__("s_099b6b88");
extern const char setLanguageRequest[] __asm__("s_099b6bc0");
extern const char createExportFileRequest[] __asm__("s_099b6be8");
extern const char importFileRequest[] __asm__("s_099b6c14");
extern const char poiSetSortOrder2Request[] __asm__("s_099b6c3c");
extern const char languageSpellableCharactersRequest[] __asm__("s_099b6c68");
extern const char enableRgStreetListRequest[] __asm__("s_099b6ca0");
extern const char enableRgDetailedStreetListRequest[] __asm__("s_099b6cd0");
extern const char enableRgPoiInfoRequest[] __asm__("s_099b6d08");
extern const char sdsScriptFileGetRequest[] __asm__("s_099b6d34");
extern const char sdsDestinationGetRequest[] __asm__("s_099b6d60");

struct AfaRepeatValue2 {
    int m_0[1];
};

struct AfaSetModeValue {
    int m_0[1];
};

struct EtcSetMetricSystemValue {
    int m_0[1];
};

struct DmLastDestinationsAddValue {
    int m_0[26];
};

struct DmLastDestinationsAddValue2 {
    int m_0[2];
};

struct DmLastDestinationsReplaceValue2 {
    int m_0[26];
};

struct DmLastDestinationsReplaceValue3 {
    int m_0[1];
};

struct DmRecentRoutesAddValue {
    int m_0[35];
};

struct DmRecentRoutesAddValue2 {
    int m_0[2];
};

struct DmRecentRoutesReplaceValue2 {
    int m_0[35];
};

struct DmRecentRoutesReplaceValue3 {
    int m_0[2];
};

struct LiRestoreStateValue {
    int m_0[4];
};

struct LiSetCurrentLDValue {
    int m_0[26];
};

struct LispAddCharacterValue {
    int m_0[2];
};

struct LispRequestValueListValue {
    int m_0[1];
};

struct LispSetInputValue {
    int m_0[1];
};

struct LiStartMultiCriteriaSpellerValue {
    int m_0[1];
};

struct LiStartMultiCriteriaSpellerValue2 {
    int m_0[1];
};

struct LiStartSpellerValue {
    int m_0[1];
};

struct RgSetDefaultRouteOptionsValue {
    int m_0[2];
};

struct RgSetRouteOptionsValue {
    int m_0[2];
};

struct RgStartGuidanceRouteValue {
    int m_0[36];
};

struct RgSetPositionValue {
    int m_0[27];
};

struct PoiSetContextValue {
    int m_0[26];
};

struct PoiStartSpellerAlongRouteValue {
    int m_0[1];
};

struct GetDetailsForLDValue {
    int m_0[26];
};

struct SdsFileFromDBIDGetValue {
    int m_0[1];
};

struct SdsFileFromDBIDGetValue2 {
    int m_0[4];
};

struct SdsFileFromDBIDGetValue3 {
    int m_0[1];
};

struct SdsFileFromDBIDGetValue4 {
    int m_0[1];
};

struct SdsFileFromDBIDGetValue5 {
    int m_0[1];
};

struct SdsFileGetValue {
    int m_0[1];
};

struct SdsFileGetValue2 {
    int m_0[1];
};

struct SdsFileGetValue3 {
    int m_0[1];
};

struct SdsFileGetValue4 {
    int m_0[1];
};

struct SdsFileGetValue5 {
    int m_0[1];
};

struct SdsFileInfoValue {
    int m_0[1];
};

struct SdsFileInfoValue2 {
    int m_0[2];
};

struct SdsSetPoiModeValue {
    int m_0[1];
};

struct SdsSetDestinationValue {
    int m_0[1];
};

struct SdsSetDestinationValue2 {
    int m_0[1];
};

struct SdsSetDestinationValue4 {
    int m_0[1];
};

struct SdsSetDestinationValue5 {
    int m_0[1];
};

struct SdsSetPoiAttributeValue {
    int m_0[1];
};

struct SdsSetPoiAttributeValue2 {
    int m_0[1];
};

struct RrdStartCalculationValue {
    int m_0[1];
};

struct LiGetLocationDescriptionTransformValue {
    int m_0[26];
};

struct RmMakeRoutePersistentValue {
    int m_0[36];
};

struct RrdStartCalculationForValueListValue {
    int m_0[21];
};

struct RgCalculateRouteValue {
    int m_0[35];
};

struct LiTryBestMatchValue2 {
    int m_0[84];
};

struct RgSetRouteGuidanceModeValue {
    int m_0[1];
};

struct EtcGetCountryAbbreviationValue {
    int m_0[1];
};

struct SdsPoiShortcutSetValue {
    int m_0[1];
};

struct SdsPoiShortcutSetValue2 {
    int m_0[1];
};

struct RrdStartCalculationForPositionValue {
    int m_0[5];
};

struct TrStartTraceRecordingValue {
    int m_0[2];
};

struct TrStoreTraceValue {
    int m_0[1];
};

struct TrRenameTraceValue2 {
    int m_0[1];
};

struct TrStartGuidanceValue2 {
    int m_0[3];
};

struct RmRouteAddValue {
    int m_0[1];
};

struct RmRouteAddValue2 {
    int m_0[35];
};

struct RmRouteAddValue3 {
    int m_0[1];
};

struct RmRouteDeleteValue {
    int m_0[1];
};

struct RmRouteDeleteAllValue {
    int m_0[1];
};

struct RmRouteGetValue {
    int m_0[1];
};

struct RmRouteRenameValue {
    int m_0[1];
};

struct RmRouteRenameValue3 {
    int m_0[2];
};

struct SetLanguageValue {
    int m_0[1];
};

struct CreateExportFileValue {
    int m_0[1];
};

struct ImportFileValue {
    int m_0[1];
};

struct PoiSetSortOrder2Value {
    int m_0[1];
};

struct LanguageSpellableCharactersValue {
    int m_0[1];
};

struct SdsScriptFileGetValue {
    int m_0[1];
};

struct SdsScriptFileGetValue2 {
    int m_0[1];
};

struct SdsDestinationGetValue {
    int m_0[1];
};

class CSPHNavigationSAListener {
    char m_0[32];
};

class CSPHNavigationSAProxy {
public:
    void requestAfaAbort() __asm__("FUN_08711188");
    void requestAfaRepeat(int value, const AfaRepeatValue2 &value2) __asm__("FUN_087111b0");
    void requestAfaSetMode(const AfaSetModeValue &value) __asm__("FUN_087111ec");
    void requestEtcSetDemoMode(int value) __asm__("FUN_08711224");
    void requestEtcSetMetricSystem(const EtcSetMetricSystemValue &value) __asm__("FUN_0871125c");
    void requestEtcSetDemoModeSpeed(int value) __asm__("FUN_08711294");
    int requestDmLastDestinationsAdd(CSPHNavigationSAListener *listener, const DmLastDestinationsAddValue &value, const DmLastDestinationsAddValue2 &value2) __asm__("FUN_08713368");
    int requestDmLastDestinationsDeleteAll(CSPHNavigationSAListener *listener) __asm__("FUN_087112cc");
    int requestDmLastDestinationsDelete(CSPHNavigationSAListener *listener, int value) __asm__("FUN_08711314");
    int requestDmLastDestinationsGet(CSPHNavigationSAListener *listener, int value) __asm__("FUN_08711368");
    int requestDmLastDestinationsReplace(CSPHNavigationSAListener *listener, int value, const DmLastDestinationsReplaceValue2 &value2, const DmLastDestinationsReplaceValue3 &value3) __asm__("FUN_087132dc");
    int requestDmRecentRoutesAdd(CSPHNavigationSAListener *listener, const DmRecentRoutesAddValue &value, const DmRecentRoutesAddValue2 &value2) __asm__("FUN_087135dc");
    int requestDmRecentRoutesDeleteAll(CSPHNavigationSAListener *listener) __asm__("FUN_087113bc");
    int requestDmRecentRoutesDelete(CSPHNavigationSAListener *listener, int value) __asm__("FUN_08711404");
    int requestDmRecentRoutesGet(CSPHNavigationSAListener *listener, int value) __asm__("FUN_08711458");
    int requestDmRecentRoutesReplace(CSPHNavigationSAListener *listener, int value, const DmRecentRoutesReplaceValue2 &value2, const DmRecentRoutesReplaceValue3 &value3) __asm__("FUN_0871354c");
    int requestLiGetState(CSPHNavigationSAListener *listener) __asm__("FUN_087114ac");
    int requestLiRestoreState(CSPHNavigationSAListener *listener, const LiRestoreStateValue &value) __asm__("FUN_087114f4");
    int requestLiSetCurrentLD(CSPHNavigationSAListener *listener, const LiSetCurrentLDValue &value) __asm__("FUN_08713274");
    int requestLispAddCharacter(CSPHNavigationSAListener *listener, const LispAddCharacterValue &value) __asm__("FUN_0871155c");
    int requestLispCancelSpeller(CSPHNavigationSAListener *listener) __asm__("FUN_087115c4");
    int requestLispDeleteAllCharacters(CSPHNavigationSAListener *listener) __asm__("FUN_0871160c");
    int requestLispRequestValueList(CSPHNavigationSAListener *listener, const LispRequestValueListValue &value, int value2) __asm__("FUN_08711654");
    int requestLispSelectInput(CSPHNavigationSAListener *listener) __asm__("FUN_087116d0");
    int requestLispSelectListItem(CSPHNavigationSAListener *listener, int value) __asm__("FUN_08711718");
    int requestLispSetInput(CSPHNavigationSAListener *listener, const LispSetInputValue &value, int value2) __asm__("FUN_0871176c");
    int requestLispUndoCharacter(CSPHNavigationSAListener *listener) __asm__("FUN_087117e8");
    int requestLiStartMultiCriteriaSpeller(CSPHNavigationSAListener *listener, const LiStartMultiCriteriaSpellerValue &value, const LiStartMultiCriteriaSpellerValue2 &value2, int value3, int value4, int value5) __asm__("FUN_08711830");
    int requestLiStartSpeller(CSPHNavigationSAListener *listener, const LiStartSpellerValue &value, int value2, int value3, int value4) __asm__("FUN_087118ac");
    void requestRgSetDefaultRouteOptions(const RgSetDefaultRouteOptionsValue &value) __asm__("FUN_08711920");
    void requestRgSetRouteOptions(const RgSetRouteOptionsValue &value) __asm__("FUN_0871195c");
    void requestRgStartGuidanceRoute(const RgStartGuidanceRouteValue &value) __asm__("FUN_08713504");
    void requestRgStopGuidance() __asm__("FUN_08711998");
    void requestRgRestartGuidance() __asm__("FUN_087119c0");
    void requestRgSetPosition(const RgSetPositionValue &value) __asm__("FUN_0871322c");
    void requestLiGetCurrentState() __asm__("FUN_087119e8");
    void requestPoiSetContext(const PoiSetContextValue &value) __asm__("FUN_087131e4");
    int requestPoiStartSpellerAlongRoute(CSPHNavigationSAListener *listener, const PoiStartSpellerAlongRouteValue &value, int value2, int value3) __asm__("FUN_08711a10");
    int requestPoiGetDetails(CSPHNavigationSAListener *listener, int value) __asm__("FUN_08711a84");
    int requestPoiSelectSelectionCriteria(CSPHNavigationSAListener *listener, int value) __asm__("FUN_08711ad8");
    int requestGetDetailsForLD(CSPHNavigationSAListener *listener, const GetDetailsForLDValue &value) __asm__("FUN_0871317c");
    int requestSdsFileFromDBIDGet(CSPHNavigationSAListener *listener, const SdsFileFromDBIDGetValue &value, const SdsFileFromDBIDGetValue2 &value2, const SdsFileFromDBIDGetValue3 &value3, const SdsFileFromDBIDGetValue4 &value4, const SdsFileFromDBIDGetValue5 &value5) __asm__("FUN_08712834");
    void requestSdsFileGet(const SdsFileGetValue &value, const SdsFileGetValue2 &value2, const SdsFileGetValue3 &value3, const SdsFileGetValue4 &value4, const SdsFileGetValue5 &value5) __asm__("FUN_08711b2c");
    int requestSdsFileInfo(CSPHNavigationSAListener *listener, const SdsFileInfoValue &value, const SdsFileInfoValue2 &value2) __asm__("FUN_08711bb0");
    int requestSdsFileStatus(CSPHNavigationSAListener *listener) __asm__("FUN_08711c1c");
    int requestSdsFileWait(CSPHNavigationSAListener *listener) __asm__("FUN_08711c64");
    int requestSdsSetPoiMode(CSPHNavigationSAListener *listener, const SdsSetPoiModeValue &value) __asm__("FUN_08711cac");
    int requestSdsSetDestination(CSPHNavigationSAListener *listener, const SdsSetDestinationValue &value, const SdsSetDestinationValue2 &value2, unsigned short value3, const SdsSetDestinationValue4 &value4, const SdsSetDestinationValue5 &value5) __asm__("FUN_08711d04");
    int requestSdsSetPoiAttribute(CSPHNavigationSAListener *listener, const SdsSetPoiAttributeValue &value, const SdsSetPoiAttributeValue2 &value2, unsigned char value3) __asm__("FUN_08711da4");
    void requestRrdStartCalculation(const RrdStartCalculationValue &value, int value2) __asm__("FUN_08711e2c");
    void requestRrdStopCalculation() __asm__("FUN_08711e88");
    void requestRgDetourSet(int value) __asm__("FUN_08711eb0");
    void requestRgDetourRemove() __asm__("FUN_08711ee8");
    void requestLiGetLocationDescriptionTransform(const LiGetLocationDescriptionTransformValue &value) __asm__("FUN_08713134");
    void requestRmMakeRoutePersistent(const RmMakeRoutePersistentValue &value) __asm__("FUN_087134bc");
    void requestSdsNaviInfo() __asm__("FUN_08711f10");
    void requestPoiSetSortOrder(int value) __asm__("FUN_08711f38");
    void requestRrdStartCalculationForValueList(const RrdStartCalculationForValueListValue &value) __asm__("FUN_08713664");
    void requestAudioTrigger() __asm__("FUN_08711f70");
    void requestRgCalculateRoute(const RgCalculateRouteValue &value, int value2) __asm__("FUN_08713460");
    void requestRgStartGuidanceCalculatedRoute(int value) __asm__("FUN_08711f98");
    void requestLiTryBestMatch(unsigned char value, const LiTryBestMatchValue2 &value2, unsigned char value3) __asm__("FUN_08711fd0");
    int requestRgSetRouteGuidanceMode(CSPHNavigationSAListener *listener, const RgSetRouteGuidanceModeValue &value) __asm__("FUN_08712040");
    void requestEtcGetCountryAbbreviation(const EtcGetCountryAbbreviationValue &value) __asm__("FUN_08712098");
    void requestSdsPoiShortcutSet(const SdsPoiShortcutSetValue &value, const SdsPoiShortcutSetValue2 &value2) __asm__("FUN_087120e0");
    void requestRrdStartCalculationForPosition(const RrdStartCalculationForPositionValue &value) __asm__("FUN_087127ec");
    void requestSdsAbort() __asm__("FUN_0871212c");
    void requestTrStartTraceRecording(const TrStartTraceRecordingValue &value) __asm__("FUN_08712154");
    void requestTrStopTraceRecording() __asm__("FUN_0871218c");
    void requestTrStoreTrace(const TrStoreTraceValue &value) __asm__("FUN_087121b4");
    void requestTrRenameTrace(int value, const TrRenameTraceValue2 &value2) __asm__("FUN_087121fc");
    void requestTrDeleteTrace(int value) __asm__("FUN_08712254");
    void requestTrDeleteAllTraces() __asm__("FUN_0871228c");
    void requestTrStartGuidance(int value, const TrStartGuidanceValue2 &value2) __asm__("FUN_087122b4");
    void requestTrRestartGuidanceAfterReboot() __asm__("FUN_08712308");
    void requestRmRouteAdd(const RmRouteAddValue &value, const RmRouteAddValue2 &value2, const RmRouteAddValue3 &value3) __asm__("FUN_087133ec");
    void requestRmRouteDelete(const RmRouteDeleteValue &value, int value2) __asm__("FUN_08712330");
    void requestRmRouteDeleteAll(const RmRouteDeleteAllValue &value) __asm__("FUN_08712374");
    void requestRmRouteGet(const RmRouteGetValue &value, int value2) __asm__("FUN_087123ac");
    void requestRmRouteRename(const RmRouteRenameValue &value, int value2, const RmRouteRenameValue3 &value3) __asm__("FUN_087123f0");
    void requestSdsNaviDestinationDataTypeGet() __asm__("FUN_08712454");
    void requestSetLanguage(const SetLanguageValue &value) __asm__("FUN_0871247c");
    void requestCreateExportFile(const CreateExportFileValue &value, int value2) __asm__("FUN_087124c4");
    void requestImportFile(const ImportFileValue &value, int value2) __asm__("FUN_08712520");
    void requestPoiSetSortOrder2(const PoiSetSortOrder2Value &value) __asm__("FUN_0871257c");
    void requestLanguageSpellableCharacters(const LanguageSpellableCharactersValue &value) __asm__("FUN_087125b4");
    void requestEnableRgStreetList(int value) __asm__("FUN_087125fc");
    void requestEnableRgDetailedStreetList(int value) __asm__("FUN_08712634");
    void requestEnableRgPoiInfo(int value) __asm__("FUN_0871266c");
    void requestSdsScriptFileGet(const SdsScriptFileGetValue &value, const SdsScriptFileGetValue2 &value2) __asm__("FUN_087126a4");
    void requestSdsDestinationGet(const SdsDestinationGetValue &value) __asm__("FUN_087126fc");
};

struct CSPHNavigationSARequest {
    short m_client;
    short m_type;
    char m_4[8];
    int m_afaRepeatValue;
    AfaRepeatValue2 m_afaRepeatValue2;
    AfaSetModeValue m_afaSetModeValue;
    int m_etcSetDemoModeValue;
    EtcSetMetricSystemValue m_etcSetMetricSystemValue;
    int m_etcSetDemoModeSpeedValue;
    DmLastDestinationsAddValue m_dmLastDestinationsAddValue;
    DmLastDestinationsAddValue2 m_dmLastDestinationsAddValue2;
    int m_dmLastDestinationsDeleteValue;
    int m_dmLastDestinationsGetValue;
    int m_dmLastDestinationsReplaceValue;
    DmLastDestinationsReplaceValue2 m_dmLastDestinationsReplaceValue2;
    DmLastDestinationsReplaceValue3 m_dmLastDestinationsReplaceValue3;
    DmRecentRoutesAddValue m_dmRecentRoutesAddValue;
    DmRecentRoutesAddValue2 m_dmRecentRoutesAddValue2;
    int m_dmRecentRoutesDeleteValue;
    int m_dmRecentRoutesGetValue;
    int m_dmRecentRoutesReplaceValue;
    DmRecentRoutesReplaceValue2 m_dmRecentRoutesReplaceValue2;
    DmRecentRoutesReplaceValue3 m_dmRecentRoutesReplaceValue3;
    LiRestoreStateValue m_liRestoreStateValue;
    LiSetCurrentLDValue m_liSetCurrentLDValue;
    LispAddCharacterValue m_lispAddCharacterValue;
    LispRequestValueListValue m_lispRequestValueListValue;
    int m_lispRequestValueListValue2;
    char m_712[4];
    int m_lispSelectListItemValue;
    LispSetInputValue m_lispSetInputValue;
    int m_lispSetInputValue2;
    char m_728[4];
    LiStartMultiCriteriaSpellerValue m_liStartMultiCriteriaSpellerValue;
    LiStartMultiCriteriaSpellerValue2 m_liStartMultiCriteriaSpellerValue2;
    int m_liStartMultiCriteriaSpellerValue3;
    int m_liStartMultiCriteriaSpellerValue4;
    int m_liStartMultiCriteriaSpellerValue5;
    LiStartSpellerValue m_liStartSpellerValue;
    int m_liStartSpellerValue2;
    int m_liStartSpellerValue3;
    int m_liStartSpellerValue4;
    RgSetDefaultRouteOptionsValue m_rgSetDefaultRouteOptionsValue;
    RgSetRouteOptionsValue m_rgSetRouteOptionsValue;
    RgStartGuidanceRouteValue m_rgStartGuidanceRouteValue;
    RgSetPositionValue m_rgSetPositionValue;
    PoiSetContextValue m_poiSetContextValue;
    PoiStartSpellerAlongRouteValue m_poiStartSpellerAlongRouteValue;
    int m_poiStartSpellerAlongRouteValue2;
    int m_poiStartSpellerAlongRouteValue3;
    int m_poiGetDetailsValue;
    int m_poiSelectSelectionCriteriaValue;
    GetDetailsForLDValue m_getDetailsForLDValue;
    SdsFileFromDBIDGetValue m_sdsFileFromDBIDGetValue;
    SdsFileFromDBIDGetValue2 m_sdsFileFromDBIDGetValue2;
    SdsFileFromDBIDGetValue3 m_sdsFileFromDBIDGetValue3;
    SdsFileFromDBIDGetValue4 m_sdsFileFromDBIDGetValue4;
    SdsFileFromDBIDGetValue5 m_sdsFileFromDBIDGetValue5;
    SdsFileGetValue m_sdsFileGetValue;
    SdsFileGetValue2 m_sdsFileGetValue2;
    SdsFileGetValue3 m_sdsFileGetValue3;
    SdsFileGetValue4 m_sdsFileGetValue4;
    SdsFileGetValue5 m_sdsFileGetValue5;
    SdsFileInfoValue m_sdsFileInfoValue;
    SdsFileInfoValue2 m_sdsFileInfoValue2;
    SdsSetPoiModeValue m_sdsSetPoiModeValue;
    SdsSetDestinationValue m_sdsSetDestinationValue;
    SdsSetDestinationValue2 m_sdsSetDestinationValue2;
    unsigned short m_sdsSetDestinationValue3;
    SdsSetDestinationValue4 m_sdsSetDestinationValue4;
    SdsSetDestinationValue5 m_sdsSetDestinationValue5;
    SdsSetPoiAttributeValue m_sdsSetPoiAttributeValue;
    SdsSetPoiAttributeValue2 m_sdsSetPoiAttributeValue2;
    unsigned char m_sdsSetPoiAttributeValue3;
    RrdStartCalculationValue m_rrdStartCalculationValue;
    int m_rrdStartCalculationValue2;
    char m_1372[4];
    int m_rgDetourSetValue;
    char m_1380[4];
    LiGetLocationDescriptionTransformValue m_liGetLocationDescriptionTransformValue;
    RmMakeRoutePersistentValue m_rmMakeRoutePersistentValue;
    int m_poiSetSortOrderValue;
    RrdStartCalculationForValueListValue m_rrdStartCalculationForValueListValue;
    RgCalculateRouteValue m_rgCalculateRouteValue;
    int m_rgCalculateRouteValue2;
    int m_rgStartGuidanceCalculatedRouteValue;
    unsigned char m_liTryBestMatchValue;
    LiTryBestMatchValue2 m_liTryBestMatchValue2;
    unsigned char m_liTryBestMatchValue3;
    RgSetRouteGuidanceModeValue m_rgSetRouteGuidanceModeValue;
    EtcGetCountryAbbreviationValue m_etcGetCountryAbbreviationValue;
    SdsPoiShortcutSetValue m_sdsPoiShortcutSetValue;
    SdsPoiShortcutSetValue2 m_sdsPoiShortcutSetValue2;
    RrdStartCalculationForPositionValue m_rrdStartCalculationForPositionValue;
    TrStartTraceRecordingValue m_trStartTraceRecordingValue;
    TrStoreTraceValue m_trStoreTraceValue;
    int m_trRenameTraceValue;
    TrRenameTraceValue2 m_trRenameTraceValue2;
    int m_trDeleteTraceValue;
    char m_2272[4];
    int m_trStartGuidanceValue;
    TrStartGuidanceValue2 m_trStartGuidanceValue2;
    RmRouteAddValue m_rmRouteAddValue;
    RmRouteAddValue2 m_rmRouteAddValue2;
    RmRouteAddValue3 m_rmRouteAddValue3;
    RmRouteDeleteValue m_rmRouteDeleteValue;
    int m_rmRouteDeleteValue2;
    RmRouteDeleteAllValue m_rmRouteDeleteAllValue;
    RmRouteGetValue m_rmRouteGetValue;
    int m_rmRouteGetValue2;
    RmRouteRenameValue m_rmRouteRenameValue;
    int m_rmRouteRenameValue2;
    RmRouteRenameValue3 m_rmRouteRenameValue3;
    SetLanguageValue m_setLanguageValue;
    CreateExportFileValue m_createExportFileValue;
    int m_createExportFileValue2;
    ImportFileValue m_importFileValue;
    int m_importFileValue2;
    PoiSetSortOrder2Value m_poiSetSortOrder2Value;
    LanguageSpellableCharactersValue m_languageSpellableCharactersValue;
    int m_enableRgStreetListValue;
    int m_enableRgDetailedStreetListValue;
    int m_enableRgPoiInfoValue;
    SdsScriptFileGetValue m_sdsScriptFileGetValue;
    SdsScriptFileGetValue2 m_sdsScriptFileGetValue2;
    SdsDestinationGetValue m_sdsDestinationGetValue;
};

struct CSPHNavigationSAMessage {
    char m_0[20];
    CSPHNavigationSARequest m_request;
};

class CSPHNavigationSA {
public:
    void onMessage(CSPHNavigationSAMessage *const message) __asm__("FUN_090ddc10");

private:
    bool isForeign(CSPHNavigationSARequest *request) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");

    char m_0[148];
    CSPHNavigationSAListener m_listener;
    CSPHNavigationSAProxy *m_proxy;
};

void CSPHNavigationSA::onMessage(CSPHNavigationSAMessage *const message)
{
    CHBTrace trace(&requestTrace);
    CSPHNavigationSARequest *request = &message->m_request;
    if (isForeign(request))
        return;
    if (request->m_type == 1000) {
        trace.info(afaAbortRequest, name());
        if (!m_proxy)
            hbAssertFailed(4620, sourceFile);
        m_proxy->requestAfaAbort();
    } else if (request->m_type == 1001) {
        trace.info(afaRepeatRequest, name());
        if (!m_proxy)
            hbAssertFailed(4628, sourceFile);
        m_proxy->requestAfaRepeat(request->m_afaRepeatValue, request->m_afaRepeatValue2);
    } else if (request->m_type == 1003) {
        trace.info(afaSetModeRequest, name());
        if (!m_proxy)
            hbAssertFailed(4636, sourceFile);
        m_proxy->requestAfaSetMode(request->m_afaSetModeValue);
    } else if (request->m_type == 1004) {
        trace.info(etcSetDemoModeRequest, name());
        if (!m_proxy)
            hbAssertFailed(4644, sourceFile);
        m_proxy->requestEtcSetDemoMode(request->m_etcSetDemoModeValue);
    } else if (request->m_type == 1005) {
        trace.info(etcSetMetricSystemRequest, name());
        if (!m_proxy)
            hbAssertFailed(4652, sourceFile);
        m_proxy->requestEtcSetMetricSystem(request->m_etcSetMetricSystemValue);
    } else if (request->m_type == 1006) {
        trace.info(etcSetDemoModeSpeedRequest, name());
        if (!m_proxy)
            hbAssertFailed(4660, sourceFile);
        m_proxy->requestEtcSetDemoModeSpeed(request->m_etcSetDemoModeSpeedValue);
    } else if (request->m_type == 1007) {
        trace.info(dmLastDestinationsAddRequest, name());
        if (!m_proxy)
            hbAssertFailed(4668, sourceFile);
        m_proxy->requestDmLastDestinationsAdd(&m_listener, request->m_dmLastDestinationsAddValue, request->m_dmLastDestinationsAddValue2);
    } else if (request->m_type == 1008) {
        trace.info(dmLastDestinationsDeleteAllRequest, name());
        if (!m_proxy)
            hbAssertFailed(4676, sourceFile);
        m_proxy->requestDmLastDestinationsDeleteAll(&m_listener);
    } else if (request->m_type == 1009) {
        trace.info(dmLastDestinationsDeleteRequest, name());
        if (!m_proxy)
            hbAssertFailed(4684, sourceFile);
        m_proxy->requestDmLastDestinationsDelete(&m_listener, request->m_dmLastDestinationsDeleteValue);
    } else if (request->m_type == 1010) {
        trace.info(dmLastDestinationsGetRequest, name());
        if (!m_proxy)
            hbAssertFailed(4692, sourceFile);
        m_proxy->requestDmLastDestinationsGet(&m_listener, request->m_dmLastDestinationsGetValue);
    } else if (request->m_type == 1011) {
        trace.info(dmLastDestinationsReplaceRequest, name());
        if (!m_proxy)
            hbAssertFailed(4700, sourceFile);
        m_proxy->requestDmLastDestinationsReplace(&m_listener, request->m_dmLastDestinationsReplaceValue, request->m_dmLastDestinationsReplaceValue2, request->m_dmLastDestinationsReplaceValue3);
    } else if (request->m_type == 1012) {
        trace.info(dmRecentRoutesAddRequest, name());
        if (!m_proxy)
            hbAssertFailed(4708, sourceFile);
        m_proxy->requestDmRecentRoutesAdd(&m_listener, request->m_dmRecentRoutesAddValue, request->m_dmRecentRoutesAddValue2);
    } else if (request->m_type == 1013) {
        trace.info(dmRecentRoutesDeleteAllRequest, name());
        if (!m_proxy)
            hbAssertFailed(4716, sourceFile);
        m_proxy->requestDmRecentRoutesDeleteAll(&m_listener);
    } else if (request->m_type == 1014) {
        trace.info(dmRecentRoutesDeleteRequest, name());
        if (!m_proxy)
            hbAssertFailed(4724, sourceFile);
        m_proxy->requestDmRecentRoutesDelete(&m_listener, request->m_dmRecentRoutesDeleteValue);
    } else if (request->m_type == 1015) {
        trace.info(dmRecentRoutesGetRequest, name());
        if (!m_proxy)
            hbAssertFailed(4732, sourceFile);
        m_proxy->requestDmRecentRoutesGet(&m_listener, request->m_dmRecentRoutesGetValue);
    } else if (request->m_type == 1016) {
        trace.info(dmRecentRoutesReplaceRequest, name());
        if (!m_proxy)
            hbAssertFailed(4740, sourceFile);
        m_proxy->requestDmRecentRoutesReplace(&m_listener, request->m_dmRecentRoutesReplaceValue, request->m_dmRecentRoutesReplaceValue2, request->m_dmRecentRoutesReplaceValue3);
    } else if (request->m_type == 1017) {
        trace.info(liGetStateRequest, name());
        if (!m_proxy)
            hbAssertFailed(4748, sourceFile);
        m_proxy->requestLiGetState(&m_listener);
    } else if (request->m_type == 1018) {
        trace.info(liRestoreStateRequest, name());
        if (!m_proxy)
            hbAssertFailed(4756, sourceFile);
        m_proxy->requestLiRestoreState(&m_listener, request->m_liRestoreStateValue);
    } else if (request->m_type == 1019) {
        trace.info(liSetCurrentLDRequest, name());
        if (!m_proxy)
            hbAssertFailed(4764, sourceFile);
        m_proxy->requestLiSetCurrentLD(&m_listener, request->m_liSetCurrentLDValue);
    } else if (request->m_type == 1020) {
        trace.info(lispAddCharacterRequest, name());
        if (!m_proxy)
            hbAssertFailed(4772, sourceFile);
        m_proxy->requestLispAddCharacter(&m_listener, request->m_lispAddCharacterValue);
    } else if (request->m_type == 1021) {
        trace.info(lispCancelSpellerRequest, name());
        if (!m_proxy)
            hbAssertFailed(4780, sourceFile);
        m_proxy->requestLispCancelSpeller(&m_listener);
    } else if (request->m_type == 1022) {
        trace.info(lispDeleteAllCharactersRequest, name());
        if (!m_proxy)
            hbAssertFailed(4788, sourceFile);
        m_proxy->requestLispDeleteAllCharacters(&m_listener);
    } else if (request->m_type == 1023) {
        trace.info(lispRequestValueListRequest, name());
        if (!m_proxy)
            hbAssertFailed(4796, sourceFile);
        m_proxy->requestLispRequestValueList(&m_listener, request->m_lispRequestValueListValue, request->m_lispRequestValueListValue2);
    } else if (request->m_type == 1024) {
        trace.info(lispSelectInputRequest, name());
        if (!m_proxy)
            hbAssertFailed(4804, sourceFile);
        m_proxy->requestLispSelectInput(&m_listener);
    } else if (request->m_type == 1025) {
        trace.info(lispSelectListItemRequest, name());
        if (!m_proxy)
            hbAssertFailed(4812, sourceFile);
        m_proxy->requestLispSelectListItem(&m_listener, request->m_lispSelectListItemValue);
    } else if (request->m_type == 1026) {
        trace.info(lispSetInputRequest, name());
        if (!m_proxy)
            hbAssertFailed(4820, sourceFile);
        m_proxy->requestLispSetInput(&m_listener, request->m_lispSetInputValue, request->m_lispSetInputValue2);
    } else if (request->m_type == 1027) {
        trace.info(lispUndoCharacterRequest, name());
        if (!m_proxy)
            hbAssertFailed(4828, sourceFile);
        m_proxy->requestLispUndoCharacter(&m_listener);
    } else if (request->m_type == 1028) {
        trace.info(liStartMultiCriteriaSpellerRequest, name());
        if (!m_proxy)
            hbAssertFailed(4836, sourceFile);
        m_proxy->requestLiStartMultiCriteriaSpeller(&m_listener, request->m_liStartMultiCriteriaSpellerValue, request->m_liStartMultiCriteriaSpellerValue2, request->m_liStartMultiCriteriaSpellerValue3, request->m_liStartMultiCriteriaSpellerValue4, request->m_liStartMultiCriteriaSpellerValue5);
    } else if (request->m_type == 1029) {
        trace.info(liStartSpellerRequest, name());
        if (!m_proxy)
            hbAssertFailed(4844, sourceFile);
        m_proxy->requestLiStartSpeller(&m_listener, request->m_liStartSpellerValue, request->m_liStartSpellerValue2, request->m_liStartSpellerValue3, request->m_liStartSpellerValue4);
    } else if (request->m_type == 1030) {
        trace.info(rgSetDefaultRouteOptionsRequest, name());
        if (!m_proxy)
            hbAssertFailed(4852, sourceFile);
        m_proxy->requestRgSetDefaultRouteOptions(request->m_rgSetDefaultRouteOptionsValue);
    } else if (request->m_type == 1031) {
        trace.info(rgSetRouteOptionsRequest, name());
        if (!m_proxy)
            hbAssertFailed(4860, sourceFile);
        m_proxy->requestRgSetRouteOptions(request->m_rgSetRouteOptionsValue);
    } else if (request->m_type == 1032) {
        trace.info(rgStartGuidanceRouteRequest, name());
        if (!m_proxy)
            hbAssertFailed(4868, sourceFile);
        m_proxy->requestRgStartGuidanceRoute(request->m_rgStartGuidanceRouteValue);
    } else if (request->m_type == 1033) {
        trace.info(rgStopGuidanceRequest, name());
        if (!m_proxy)
            hbAssertFailed(4876, sourceFile);
        m_proxy->requestRgStopGuidance();
    } else if (request->m_type == 1034) {
        trace.info(rgRestartGuidanceRequest, name());
        if (!m_proxy)
            hbAssertFailed(4884, sourceFile);
        m_proxy->requestRgRestartGuidance();
    } else if (request->m_type == 1035) {
        trace.info(rgSetPositionRequest, name());
        if (!m_proxy)
            hbAssertFailed(4892, sourceFile);
        m_proxy->requestRgSetPosition(request->m_rgSetPositionValue);
    } else if (request->m_type == 1036) {
        trace.info(liGetCurrentStateRequest, name());
        if (!m_proxy)
            hbAssertFailed(4900, sourceFile);
        m_proxy->requestLiGetCurrentState();
    } else if (request->m_type == 1037) {
        trace.info(poiSetContextRequest, name());
        if (!m_proxy)
            hbAssertFailed(4908, sourceFile);
        m_proxy->requestPoiSetContext(request->m_poiSetContextValue);
    } else if (request->m_type == 1038) {
        trace.info(poiStartSpellerAlongRouteRequest, name());
        if (!m_proxy)
            hbAssertFailed(4916, sourceFile);
        m_proxy->requestPoiStartSpellerAlongRoute(&m_listener, request->m_poiStartSpellerAlongRouteValue, request->m_poiStartSpellerAlongRouteValue2, request->m_poiStartSpellerAlongRouteValue3);
    } else if (request->m_type == 1039) {
        trace.info(poiGetDetailsRequest, name());
        if (!m_proxy)
            hbAssertFailed(4924, sourceFile);
        m_proxy->requestPoiGetDetails(&m_listener, request->m_poiGetDetailsValue);
    } else if (request->m_type == 1040) {
        trace.info(poiSelectSelectionCriteriaRequest, name());
        if (!m_proxy)
            hbAssertFailed(4932, sourceFile);
        m_proxy->requestPoiSelectSelectionCriteria(&m_listener, request->m_poiSelectSelectionCriteriaValue);
    } else if (request->m_type == 1041) {
        trace.info(getDetailsForLDRequest, name());
        if (!m_proxy)
            hbAssertFailed(4940, sourceFile);
        m_proxy->requestGetDetailsForLD(&m_listener, request->m_getDetailsForLDValue);
    } else if (request->m_type == 1042) {
        trace.info(sdsFileFromDBIDGetRequest, name());
        if (!m_proxy)
            hbAssertFailed(4948, sourceFile);
        m_proxy->requestSdsFileFromDBIDGet(&m_listener, request->m_sdsFileFromDBIDGetValue, request->m_sdsFileFromDBIDGetValue2, request->m_sdsFileFromDBIDGetValue3, request->m_sdsFileFromDBIDGetValue4, request->m_sdsFileFromDBIDGetValue5);
    } else if (request->m_type == 1043) {
        trace.info(sdsFileGetRequest, name());
        if (!m_proxy)
            hbAssertFailed(4956, sourceFile);
        m_proxy->requestSdsFileGet(request->m_sdsFileGetValue, request->m_sdsFileGetValue2, request->m_sdsFileGetValue3, request->m_sdsFileGetValue4, request->m_sdsFileGetValue5);
    } else if (request->m_type == 1044) {
        trace.info(sdsFileInfoRequest, name());
        if (!m_proxy)
            hbAssertFailed(4964, sourceFile);
        m_proxy->requestSdsFileInfo(&m_listener, request->m_sdsFileInfoValue, request->m_sdsFileInfoValue2);
    } else if (request->m_type == 1045) {
        trace.info(sdsFileStatusRequest, name());
        if (!m_proxy)
            hbAssertFailed(4972, sourceFile);
        m_proxy->requestSdsFileStatus(&m_listener);
    } else if (request->m_type == 1046) {
        trace.info(sdsFileWaitRequest, name());
        if (!m_proxy)
            hbAssertFailed(4980, sourceFile);
        m_proxy->requestSdsFileWait(&m_listener);
    } else if (request->m_type == 1047) {
        trace.info(sdsSetPoiModeRequest, name());
        if (!m_proxy)
            hbAssertFailed(4988, sourceFile);
        m_proxy->requestSdsSetPoiMode(&m_listener, request->m_sdsSetPoiModeValue);
    } else if (request->m_type == 1048) {
        trace.info(sdsSetDestinationRequest, name());
        if (!m_proxy)
            hbAssertFailed(4996, sourceFile);
        m_proxy->requestSdsSetDestination(&m_listener, request->m_sdsSetDestinationValue, request->m_sdsSetDestinationValue2, request->m_sdsSetDestinationValue3, request->m_sdsSetDestinationValue4, request->m_sdsSetDestinationValue5);
    } else if (request->m_type == 1049) {
        trace.info(sdsSetPoiAttributeRequest, name());
        if (!m_proxy)
            hbAssertFailed(5004, sourceFile);
        m_proxy->requestSdsSetPoiAttribute(&m_listener, request->m_sdsSetPoiAttributeValue, request->m_sdsSetPoiAttributeValue2, request->m_sdsSetPoiAttributeValue3);
    } else if (request->m_type == 1050) {
        trace.info(rrdStartCalculationRequest, name());
        if (!m_proxy)
            hbAssertFailed(5012, sourceFile);
        m_proxy->requestRrdStartCalculation(request->m_rrdStartCalculationValue, request->m_rrdStartCalculationValue2);
    } else if (request->m_type == 1051) {
        trace.info(rrdStopCalculationRequest, name());
        if (!m_proxy)
            hbAssertFailed(5020, sourceFile);
        m_proxy->requestRrdStopCalculation();
    } else if (request->m_type == 1052) {
        trace.info(rgDetourSetRequest, name());
        if (!m_proxy)
            hbAssertFailed(5028, sourceFile);
        m_proxy->requestRgDetourSet(request->m_rgDetourSetValue);
    } else if (request->m_type == 1053) {
        trace.info(rgDetourRemoveRequest, name());
        if (!m_proxy)
            hbAssertFailed(5036, sourceFile);
        m_proxy->requestRgDetourRemove();
    } else if (request->m_type == 1054) {
        trace.info(liGetLocationDescriptionTransformRequest, name());
        if (!m_proxy)
            hbAssertFailed(5044, sourceFile);
        m_proxy->requestLiGetLocationDescriptionTransform(request->m_liGetLocationDescriptionTransformValue);
    } else if (request->m_type == 1055) {
        trace.info(rmMakeRoutePersistentRequest, name());
        if (!m_proxy)
            hbAssertFailed(5052, sourceFile);
        m_proxy->requestRmMakeRoutePersistent(request->m_rmMakeRoutePersistentValue);
    } else if (request->m_type == 1056) {
        trace.info(sdsNaviInfoRequest, name());
        if (!m_proxy)
            hbAssertFailed(5060, sourceFile);
        m_proxy->requestSdsNaviInfo();
    } else if (request->m_type == 1057) {
        trace.info(poiSetSortOrderRequest, name());
        if (!m_proxy)
            hbAssertFailed(5068, sourceFile);
        m_proxy->requestPoiSetSortOrder(request->m_poiSetSortOrderValue);
    } else if (request->m_type == 1059) {
        trace.info(rrdStartCalculationForValueListRequest, name());
        if (!m_proxy)
            hbAssertFailed(5076, sourceFile);
        m_proxy->requestRrdStartCalculationForValueList(request->m_rrdStartCalculationForValueListValue);
    } else if (request->m_type == 1060) {
        trace.info(audioTriggerRequest, name());
        if (!m_proxy)
            hbAssertFailed(5084, sourceFile);
        m_proxy->requestAudioTrigger();
    } else if (request->m_type == 1061) {
        trace.info(rgCalculateRouteRequest, name());
        if (!m_proxy)
            hbAssertFailed(5092, sourceFile);
        m_proxy->requestRgCalculateRoute(request->m_rgCalculateRouteValue, request->m_rgCalculateRouteValue2);
    } else if (request->m_type == 1062) {
        trace.info(rgStartGuidanceCalculatedRouteRequest, name());
        if (!m_proxy)
            hbAssertFailed(5100, sourceFile);
        m_proxy->requestRgStartGuidanceCalculatedRoute(request->m_rgStartGuidanceCalculatedRouteValue);
    } else if (request->m_type == 1063) {
        trace.info(liTryBestMatchRequest, name());
        if (!m_proxy)
            hbAssertFailed(5108, sourceFile);
        m_proxy->requestLiTryBestMatch(request->m_liTryBestMatchValue, request->m_liTryBestMatchValue2, request->m_liTryBestMatchValue3);
    } else if (request->m_type == 1002) {
        trace.info(rgSetRouteGuidanceModeRequest, name());
        if (!m_proxy)
            hbAssertFailed(5116, sourceFile);
        m_proxy->requestRgSetRouteGuidanceMode(&m_listener, request->m_rgSetRouteGuidanceModeValue);
    } else if (request->m_type == 1064) {
        trace.info(etcGetCountryAbbreviationRequest, name());
        if (!m_proxy)
            hbAssertFailed(5124, sourceFile);
        m_proxy->requestEtcGetCountryAbbreviation(request->m_etcGetCountryAbbreviationValue);
    } else if (request->m_type == 1065) {
        trace.info(sdsPoiShortcutSetRequest, name());
        if (!m_proxy)
            hbAssertFailed(5132, sourceFile);
        m_proxy->requestSdsPoiShortcutSet(request->m_sdsPoiShortcutSetValue, request->m_sdsPoiShortcutSetValue2);
    } else if (request->m_type == 1066) {
        trace.info(rrdStartCalculationForPositionRequest, name());
        if (!m_proxy)
            hbAssertFailed(5140, sourceFile);
        m_proxy->requestRrdStartCalculationForPosition(request->m_rrdStartCalculationForPositionValue);
    } else if (request->m_type == 1067) {
        trace.info(sdsAbortRequest, name());
        if (!m_proxy)
            hbAssertFailed(5148, sourceFile);
        m_proxy->requestSdsAbort();
    } else if (request->m_type == 1068) {
        trace.info(trStartTraceRecordingRequest, name());
        if (!m_proxy)
            hbAssertFailed(5156, sourceFile);
        m_proxy->requestTrStartTraceRecording(request->m_trStartTraceRecordingValue);
    } else if (request->m_type == 1069) {
        trace.info(trStopTraceRecordingRequest, name());
        if (!m_proxy)
            hbAssertFailed(5164, sourceFile);
        m_proxy->requestTrStopTraceRecording();
    } else if (request->m_type == 1070) {
        trace.info(trStoreTraceRequest, name());
        if (!m_proxy)
            hbAssertFailed(5172, sourceFile);
        m_proxy->requestTrStoreTrace(request->m_trStoreTraceValue);
    } else if (request->m_type == 1071) {
        trace.info(trRenameTraceRequest, name());
        if (!m_proxy)
            hbAssertFailed(5180, sourceFile);
        m_proxy->requestTrRenameTrace(request->m_trRenameTraceValue, request->m_trRenameTraceValue2);
    } else if (request->m_type == 1072) {
        trace.info(trDeleteTraceRequest, name());
        if (!m_proxy)
            hbAssertFailed(5188, sourceFile);
        m_proxy->requestTrDeleteTrace(request->m_trDeleteTraceValue);
    } else if (request->m_type == 1073) {
        trace.info(trDeleteAllTracesRequest, name());
        if (!m_proxy)
            hbAssertFailed(5196, sourceFile);
        m_proxy->requestTrDeleteAllTraces();
    } else if (request->m_type == 1074) {
        trace.info(trStartGuidanceRequest, name());
        if (!m_proxy)
            hbAssertFailed(5204, sourceFile);
        m_proxy->requestTrStartGuidance(request->m_trStartGuidanceValue, request->m_trStartGuidanceValue2);
    } else if (request->m_type == 1075) {
        trace.info(trRestartGuidanceAfterRebootRequest, name());
        if (!m_proxy)
            hbAssertFailed(5212, sourceFile);
        m_proxy->requestTrRestartGuidanceAfterReboot();
    } else if (request->m_type == 1076) {
        trace.info(rmRouteAddRequest, name());
        if (!m_proxy)
            hbAssertFailed(5220, sourceFile);
        m_proxy->requestRmRouteAdd(request->m_rmRouteAddValue, request->m_rmRouteAddValue2, request->m_rmRouteAddValue3);
    } else if (request->m_type == 1077) {
        trace.info(rmRouteDeleteRequest, name());
        if (!m_proxy)
            hbAssertFailed(5228, sourceFile);
        m_proxy->requestRmRouteDelete(request->m_rmRouteDeleteValue, request->m_rmRouteDeleteValue2);
    } else if (request->m_type == 1078) {
        trace.info(rmRouteDeleteAllRequest, name());
        if (!m_proxy)
            hbAssertFailed(5236, sourceFile);
        m_proxy->requestRmRouteDeleteAll(request->m_rmRouteDeleteAllValue);
    } else if (request->m_type == 1079) {
        trace.info(rmRouteGetRequest, name());
        if (!m_proxy)
            hbAssertFailed(5244, sourceFile);
        m_proxy->requestRmRouteGet(request->m_rmRouteGetValue, request->m_rmRouteGetValue2);
    } else if (request->m_type == 1080) {
        trace.info(rmRouteRenameRequest, name());
        if (!m_proxy)
            hbAssertFailed(5252, sourceFile);
        m_proxy->requestRmRouteRename(request->m_rmRouteRenameValue, request->m_rmRouteRenameValue2, request->m_rmRouteRenameValue3);
    } else if (request->m_type == 1081) {
        trace.info(sdsNaviDestinationDataTypeGetRequest, name());
        if (!m_proxy)
            hbAssertFailed(5260, sourceFile);
        m_proxy->requestSdsNaviDestinationDataTypeGet();
    } else if (request->m_type == 1082) {
        trace.info(setLanguageRequest, name());
        if (!m_proxy)
            hbAssertFailed(5268, sourceFile);
        m_proxy->requestSetLanguage(request->m_setLanguageValue);
    } else if (request->m_type == 1083) {
        trace.info(createExportFileRequest, name());
        if (!m_proxy)
            hbAssertFailed(5276, sourceFile);
        m_proxy->requestCreateExportFile(request->m_createExportFileValue, request->m_createExportFileValue2);
    } else if (request->m_type == 1084) {
        trace.info(importFileRequest, name());
        if (!m_proxy)
            hbAssertFailed(5284, sourceFile);
        m_proxy->requestImportFile(request->m_importFileValue, request->m_importFileValue2);
    } else if (request->m_type == 1058) {
        trace.info(poiSetSortOrder2Request, name());
        if (!m_proxy)
            hbAssertFailed(5292, sourceFile);
        m_proxy->requestPoiSetSortOrder2(request->m_poiSetSortOrder2Value);
    } else if (request->m_type == 1085) {
        trace.info(languageSpellableCharactersRequest, name());
        if (!m_proxy)
            hbAssertFailed(5300, sourceFile);
        m_proxy->requestLanguageSpellableCharacters(request->m_languageSpellableCharactersValue);
    } else if (request->m_type == 1086) {
        trace.info(enableRgStreetListRequest, name());
        if (!m_proxy)
            hbAssertFailed(5308, sourceFile);
        m_proxy->requestEnableRgStreetList(request->m_enableRgStreetListValue);
    } else if (request->m_type == 1087) {
        trace.info(enableRgDetailedStreetListRequest, name());
        if (!m_proxy)
            hbAssertFailed(5316, sourceFile);
        m_proxy->requestEnableRgDetailedStreetList(request->m_enableRgDetailedStreetListValue);
    } else if (request->m_type == 1088) {
        trace.info(enableRgPoiInfoRequest, name());
        if (!m_proxy)
            hbAssertFailed(5324, sourceFile);
        m_proxy->requestEnableRgPoiInfo(request->m_enableRgPoiInfoValue);
    } else if (request->m_type == 1089) {
        trace.info(sdsScriptFileGetRequest, name());
        if (!m_proxy)
            hbAssertFailed(5332, sourceFile);
        m_proxy->requestSdsScriptFileGet(request->m_sdsScriptFileGetValue, request->m_sdsScriptFileGetValue2);
    } else if (request->m_type == 1090) {
        trace.info(sdsDestinationGetRequest, name());
        if (!m_proxy)
            hbAssertFailed(5340, sourceFile);
        m_proxy->requestSdsDestinationGet(request->m_sdsDestinationGetValue);
    }
}
