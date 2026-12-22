#ifndef CGSNAVDIALOGUECONNECTIONS_H
#define CGSNAVDIALOGUECONNECTIONS_H

#pragma interface

class CGNavAppProxy;
class CGNavDeviceProxy;
class CGSNavDialogueObject;
typedef void (CGSNavDialogueObject::*CGSNavDialogueCallback)();

class CStringList {
public:
    CStringList();
    ~CStringList();

private:
    int m_0[4];
};

class CGSNavCommand {
private:
    int m_0[4];
};

struct SGSNavDialogueValue {
    int m_value;
};

struct SGSNavDialogueValues {
    int m_values[4];
};

class CGSNavTimerListener {
public:
    virtual void onTimer(int state);
};

class CGSNavTimerTargetData {
public:
    virtual void onMessage();

private:
    int m_4[150];
};

class CGSNavTimerTarget : public CGSNavTimerTargetData, public CGSNavTimerListener {
};

class CGSNavTimerSource {
public:
    void connect(CGSNavTimerListener *listener) __asm__("FUN_08dad3e8");

private:
    int m_0[20];
};

class CGSNavTrigger {
public:
    void connect(CGSNavCommand *command) __asm__("FUN_08dad374");

private:
    CGSNavCommand *m_command;
};

class CGSNavDeviceReference {
public:
    CGNavDeviceProxy **set(CGNavDeviceProxy **proxy) __asm__("FUN_08dad3fa");

private:
    CGNavDeviceProxy **m_proxy;
};

class CGSNavAppReference {
public:
    CGNavAppProxy **set(CGNavAppProxy **proxy) __asm__("FUN_08dad40c");

private:
    CGNavAppProxy **m_proxy;
};

class CGSNavValuesReference {
public:
    SGSNavDialogueValues *set(SGSNavDialogueValues *values) __asm__("FUN_08dad772");

private:
    SGSNavDialogueValues *m_values;
};

class CGSNavRangeReference {
public:
    SGSNavDialogueValues *set(SGSNavDialogueValues *values) __asm__("FUN_08dad784");

private:
    SGSNavDialogueValues *m_values;
};

class CGSNavMuteConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad796");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavStrategyConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad7a8");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavNumberConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad7ba");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavResultConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad7cc");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavFileConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad7de");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavFlagConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad7f0");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavIdsConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad802");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavPairConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad814");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavInfoConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad826");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavSpellFilterConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad838");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavRequestConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad84a");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavBusyConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad85c");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavDestinationConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad86e");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavFileListConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad880");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavFileStatusConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad892");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavFileNameConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad8a4");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavLocationInfoConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad8b6");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavAttributeConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad8c8");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavFormatConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad8da");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavInputResultConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad8ec");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavGuidanceConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad8fe");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavRemainingRouteConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad910");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavCountryConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad922");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavContextConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad934");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavPoiStrategyConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad946");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavModeConnection {
public:
    void connect(CGSNavCommand *command, SGSNavDialogueValue *value) __asm__("FUN_08dad958");

private:
    CGSNavCommand *m_command;
    SGSNavDialogueValue *m_value;
};

class CGSNavFileStart {
public:
    void start() __asm__("FUN_08dad96a");

private:
    void *m_target;
};

class CGSNavLDStart {
public:
    void start() __asm__("FUN_08dad97e");

private:
    void *m_target;
};

class CGSNavLIStart {
public:
    void start() __asm__("FUN_08dad992");

private:
    void *m_target;
};

class CGSNavPOIStart {
public:
    void start() __asm__("FUN_08dad9a6");

private:
    void *m_target;
};

class CGSNavDBIDStart {
public:
    void start() __asm__("FUN_08dad9ba");

private:
    void *m_target;
};

class CGSNavAppAccessStart {
public:
    void start() __asm__("FUN_08dad9ce");

private:
    void *m_target;
};

class CGSNavDialogueBusyCommand : public CGSNavCommand {
private:
    int m_16[5];
};

class CGSNavDialogueCallbackCommand : public CGSNavCommand {
private:
    int m_16[5];
};

class CGSNavDialogueMuteCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad41e");

private:
    int m_20[15];
};

class CGSNavDialogueStrategyCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad43a");

private:
    int m_20[15];
};

class CGSNavDialogueContextCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad4ca");

private:
    int m_20[15];
};

class CGSNavDialogueStatusCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad456");

private:
    int m_20[15];
};

class CGSNavDialogueUpdateCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad492");

private:
    int m_20[4];
};

class CGSNavDialogueInputResultCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad4ae");

private:
    int m_20[21];
};

class CGSNavDialogueRangeCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad4e6");

private:
    int m_20[15];
};

class CGSNavDialogueLocationInfoCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad472");

private:
    int m_20[39];
};

class CGSNavDialogueLocationCommand : public CGSNavCommand, public SGSNavDialogueValue {
private:
    int m_20[15];
};

class CGSNavDialogueDestinationCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad502");

private:
    int m_20[27];
};

class CGSNavDialogueResultCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad522");

private:
    int m_20[15];
};

class CGSNavDialogueNotifyCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad53e");

private:
    int m_20[4];
};

class CGSNavDialogueFileCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad55a");

private:
    int m_20[15];
};

class CGSNavDialogueClearCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad576");

private:
    int m_20[4];
};

class CGSNavDialogueFileListCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad592");

private:
    int m_20[21];
};

class CGSNavDialogueFileStatusCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad5ae");

private:
    int m_20[17];
};

class CGSNavDialogueFileNameCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad5ca");

private:
    int m_20[15];
};

class CGSNavDialogueAttributeCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad5e6");

private:
    int m_20[15];
};

class CGSNavDialogueFormatCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad602");

private:
    int m_20[15];
};

class CGSNavDialogueMetricCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad61e");

private:
    int m_20[15];
};

class CGSNavDialoguePoiStrategyCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad63a");

private:
    int m_20[17];
};

class CGSNavDialogueFlagCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad656");

private:
    int m_20[15];
};

class CGSNavDialogueNameCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad672");

private:
    int m_20[15];
};

class CGSNavDialogueCountryCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad68e");

private:
    int m_20[15];
};

class CGSNavDialogueRouteCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad6aa");

private:
    int m_20[4];
};

class CGSNavDialogueModeCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad6c6");

private:
    int m_20[15];
};

class CGSNavDialogueReferenceCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad71e");

private:
    int m_20[4];
};

class CGSNavDialogueGuidanceCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad73a");

private:
    int m_20[17];
};

class CGSNavDialogueRemainingRouteCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad756");

private:
    int m_20[15];
};

class CGSNavDialogueRequestCommand : public CGSNavCommand, public SGSNavDialogueValue {
private:
    int m_20[4];
};

class CGSNavDialogueStateCommand : public CGSNavCommand, public SGSNavDialogueValue {
private:
    int m_20[15];
};

class CGSNavDialogueTextCommand : public CGSNavCommand, public SGSNavDialogueValue {
private:
    int m_20[15];
};

class CGSNavDialogueSpellFilterCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad6e2");

private:
    int m_20[29];
};

class CGSNavDialogueAttachCommand : public CGSNavCommand, public SGSNavDialogueValue {
public:
    void setCallbacks(void *target, CGSNavDialogueCallback onResult, CGSNavCommand *timer, int timeout) __asm__("FUN_08dad702");

private:
    int m_20[4];
};

class CGSNavCtrlHead {
private:
    int m_0[47];
};

class CGSNavCtrlData {
public:
    CGSNavResultConnection m_result;
    CGSNavTrigger m_notifyTrigger;
    CGSNavFileConnection m_file;
    CGSNavTrigger m_notifyTriggerSecond;
    CGSNavAttributeConnection m_attribute;
    CGSNavTrigger m_referenceTrigger;
    CGSNavFormatConnection m_format;
    CGSNavGuidanceConnection m_guidance;
    CGSNavFileListConnection m_fileList;
    CGSNavRemainingRouteConnection m_remainingRoute;
    CGSNavDestinationConnection m_destination;
    CGSNavTrigger m_clearTrigger;
    CGSNavFileStatusConnection m_fileStatus;
    CGSNavFileNameConnection m_fileName;
    CGSNavFileNameConnection m_status;
    CGSNavLocationInfoConnection m_locationInfo;
    CGSNavTrigger m_attachTrigger;
    CGSNavMuteConnection m_mute;
    CGSNavTrigger m_updateTrigger;
    CGSNavTrigger m_routeTrigger;
    CGSNavFlagConnection m_flag;
    CGSNavRemainingRouteConnection m_name;
    CGSNavCountryConnection m_country;
    CGSNavFlagConnection m_flagSecond;
    CGSNavInputResultConnection m_inputResult;
    CGSNavContextConnection m_context;
    CGSNavRemainingRouteConnection m_range;
    CGSNavValuesReference m_values;
    SGSNavDialogueValue m_value6;
    int m_2020[11];
    SGSNavDialogueValue m_value7;
    int m_2068[3];
    SGSNavDialogueValue m_value8;
    int m_2084[9];
    SGSNavDialogueValue m_value;
    int m_2124[5];
    SGSNavDialogueValue m_valueFourth;
    int m_2148[3];
    SGSNavDialogueValue m_valueSecond;
    int m_2164[3];
    CGSNavRangeReference m_valuesSecond;
    SGSNavDialogueValue m_valueThird;
    int m_2184[3];
    SGSNavDialogueValue m_valueFifth;
    int m_2200[3];
    SGSNavDialogueValue m_value9;
    int m_2216[7];
    int m_firstStrategy;
    int m_textStrategy;
};

class CGSNavCtrlConnections : public CGSNavCtrlHead, public CGSNavCtrlData {
};

class CGSNavDialogueObject {
public:
    CGSNavFlagConnection m_currentLDCallbackState;
    CGSNavFlagConnection m_currentLDCallbackStateSecond;
    CGSNavFlagConnection m_currentLDCallbackStateThird;
    CGSNavFileConnection m_currentLDBusyState;
    CGSNavTrigger m_currentLDCallbackTrigger;
    CGSNavInfoConnection m_currentLDCallbackStateFourth;
    CGSNavSpellFilterConnection m_currentLDSpellFilter;
    CGSNavAppReference m_currentLDApp;
    CGSNavDeviceReference m_currentLDDevice;
    int m_60[30];
    CGSNavLDStart m_currentLDStart;
    int m_184[97];
    CGSNavFileConnection m_positionTarget;
    CGSNavResultConnection m_positionResult;
    CGSNavTrigger m_positionNotifyTrigger;
    CGSNavMuteConnection m_positionMute;
    CGSNavValuesReference m_positionValues;
    CGSNavRangeReference m_positionValuesSecond;
    int m_608[9];
    CGSNavStrategyConnection m_liTarget;
    CGSNavMuteConnection m_liMute;
    CGSNavNumberConnection m_liCallbackState;
    CGSNavValuesReference m_liValuesSecond;
    CGSNavValuesReference m_liValues;
    CGSNavDeviceReference m_liDevice;
    int m_680[4];
    CGSNavLIStart m_liStart;
    int m_700[49];
    int m_poiTarget;
    int m_900[3];
    CGSNavMuteConnection m_poiMute;
    CGSNavFlagConnection m_poiCallbackState;
    CGSNavIdsConnection m_poiCallbackStateSecond;
    CGSNavValuesReference m_poiValues;
    CGSNavDeviceReference m_poiDevice;
    CGSNavPOIStart m_poiStart;
    int m_948[18];
    int m_dbidTarget;
    int m_1024[3];
    CGSNavPairConnection m_dbidCallbackState;
    CGSNavDeviceReference m_dbidDevice;
    CGSNavMuteConnection m_dbidMute;
    CGSNavValuesReference m_dbidValues;
    CGSNavDBIDStart m_dbidStart;
    int m_1064[9];
    CGSNavStrategyConnection m_fileTarget;
    CGSNavMuteConnection m_fileMute;
    CGSNavInfoConnection m_fileCallbackStateSecond;
    CGSNavRequestConnection m_fileCallbackState;
    CGSNavBusyConnection m_fileBusyState;
    CGSNavValuesReference m_fileValues;
    CGSNavValuesReference m_fileValuesSecond;
    CGSNavDeviceReference m_fileDevice;
    CGSNavAppAccessStart m_fileStart;
    int m_1156[67];
    int m_appAccessTarget;
    int m_1428[3];
    CGSNavRequestConnection m_appAccessCallbackState;
    CGSNavInfoConnection m_appAccessCallbackStateSecond;
    CGSNavFileConnection m_appAccessCallbackStateThird;
    CGSNavBusyConnection m_appAccessBusyState;
    CGSNavFlagConnection m_appAccessMetric;
    CGSNavPoiStrategyConnection m_appAccessPoiStrategy;
    CGSNavModeConnection m_appAccessMode;
    CGSNavMuteConnection m_appAccessMute;
    CGSNavValuesReference m_appAccessValues;
    CGSNavAppReference m_appAccessApp;
    CGSNavFileStart m_appAccessStart;
    int m_1516[30];
    CGSNavCtrlConnections m_ctrl;
    int m_2252[374];
    SGSNavDialogueValues m_muteValues;
    SGSNavDialogueValues m_strategyValues;
    SGSNavDialogueValues m_rangeValues;
    CGNavAppProxy *m_appProxy;
    int m_3800[3];
    CGNavDeviceProxy *m_deviceProxy;
    int m_3816[3];
    void *m_contextTarget;
    int m_3832[3];
    void *m_statusTarget;
    int m_3848[3];
    void *m_locationTarget;
    int m_3864[3];
    CGSNavDialogueBusyCommand m_busyCommand;
    CGSNavDialogueCallbackCommand m_callbackCommand;
    CGSNavDialogueMuteCommand m_muteCommand;
    CGSNavDialogueStrategyCommand m_strategyCommand;
    CGSNavDialogueContextCommand m_contextCommand;
    CGSNavDialogueStatusCommand m_statusCommand;
    CGSNavDialogueUpdateCommand m_updateCommand;
    CGSNavDialogueInputResultCommand m_inputResultCommand;
    CGSNavDialogueRangeCommand m_rangeCommand;
    CGSNavDialogueLocationInfoCommand m_locationInfoCommand;
    CGSNavDialogueLocationCommand m_locationCommand;
    CGSNavDialogueLocationCommand m_locationCommandSecond;
    CGSNavDialogueDestinationCommand m_destinationCommand;
    CGSNavDialogueResultCommand m_resultCommand;
    CGSNavDialogueNotifyCommand m_notifyCommand;
    CGSNavDialogueNotifyCommand m_notifyCommandSecond;
    CGSNavDialogueFileCommand m_fileCommand;
    CGSNavDialogueClearCommand m_clearCommand;
    CGSNavDialogueFileListCommand m_fileListCommand;
    CGSNavDialogueFileStatusCommand m_fileStatusCommand;
    CGSNavDialogueFileNameCommand m_fileNameCommand;
    CGSNavDialogueAttributeCommand m_attributeCommand;
    CGSNavDialogueFormatCommand m_formatCommand;
    CGSNavDialogueMetricCommand m_metricCommand;
    CGSNavDialoguePoiStrategyCommand m_poiStrategyCommand;
    CGSNavDialogueFlagCommand m_flagCommand;
    CGSNavDialogueNameCommand m_nameCommand;
    CGSNavDialogueFlagCommand m_flagCommandSecond;
    CGSNavDialogueCountryCommand m_countryCommand;
    CGSNavDialogueRouteCommand m_routeCommand;
    CGSNavDialogueModeCommand m_modeCommand;
    CGSNavDialogueReferenceCommand m_referenceCommand;
    CGSNavDialogueGuidanceCommand m_guidanceCommand;
    CGSNavDialogueRemainingRouteCommand m_remainingRouteCommand;
    CGSNavDialogueRequestCommand m_requestCommand;
    CGSNavDialogueRequestCommand m_requestCommandSecond;
    CGSNavDialogueStateCommand m_stateCommand;
    CGSNavDialogueTextCommand m_textCommand;
    CGSNavDialogueSpellFilterCommand m_spellFilterCommand;
    CGSNavDialogueAttachCommand m_attachCommand;
};

class CGSNavService {
public:
    void connect(CGSNavDialogueObject *dialogue) __asm__("FUN_08dada20");

private:
    int m_0;
    CGSNavTimerSource m_timers;
};

CGNavAppProxy *createAppProxy(const char *name) __asm__("FUN_0817550c");
CGNavDeviceProxy *createDeviceProxy(const char *name) __asm__("FUN_08105b50");
void connectFiles(void *files, int *strategy, const CStringList &filters) __asm__("FUN_08dc0afc");
void connectPosition(void *position, int *strategy) __asm__("FUN_08dc4f80");

#endif
