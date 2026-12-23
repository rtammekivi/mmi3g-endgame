/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CStringListC1Ev=0x08099b5c _ZN11CStringListD1Ev=0x080728e0 */
#include "CGSNavDialogueConnections.h"

extern const char appProxyName[] __asm__("s_0984f280");
extern const char deviceProxyName[] __asm__("s_0984f28c");
extern const CGSNavDialogueCallback onMuteCommand __asm__("d_0984f298");
extern const CGSNavDialogueCallback onStrategyCommand __asm__("d_0984f2a0");
extern const CGSNavDialogueCallback onStatusCommand __asm__("d_0984f2a8");
extern const CGSNavDialogueCallback onLocationInfoCommand __asm__("d_0984f2b0");
extern const CGSNavDialogueCallback onUpdateCommand __asm__("d_0984f2b8");
extern const CGSNavDialogueCallback onInputResultCommand __asm__("d_0984f2c0");
extern const CGSNavDialogueCallback onContextCommand __asm__("d_0984f2c8");
extern const CGSNavDialogueCallback onRangeCommand __asm__("d_0984f2d0");
extern const CGSNavDialogueCallback onDestinationCommand __asm__("d_0984f2d8");
extern const CGSNavDialogueCallback onResultCommand __asm__("d_0984f2e0");
extern const CGSNavDialogueCallback onNotifyCommand __asm__("d_0984f2e8");
extern const CGSNavDialogueCallback onFileCommand __asm__("d_0984f2f0");
extern const CGSNavDialogueCallback onNotifyCommandSecond __asm__("d_0984f2f8");
extern const CGSNavDialogueCallback onClearCommand __asm__("d_0984f300");
extern const CGSNavDialogueCallback onFileListCommand __asm__("d_0984f308");
extern const CGSNavDialogueCallback onFileStatusCommand __asm__("d_0984f310");
extern const CGSNavDialogueCallback onFileNameCommand __asm__("d_0984f318");
extern const CGSNavDialogueCallback onAttributeCommand __asm__("d_0984f320");
extern const CGSNavDialogueCallback onFormatCommand __asm__("d_0984f328");
extern const CGSNavDialogueCallback onMetricCommand __asm__("d_0984f330");
extern const CGSNavDialogueCallback onPoiStrategyCommand __asm__("d_0984f338");
extern const CGSNavDialogueCallback onFlagCommand __asm__("d_0984f340");
extern const CGSNavDialogueCallback onNameCommand __asm__("d_0984f348");
extern const CGSNavDialogueCallback onFlagCommandSecond __asm__("d_0984f350");
extern const CGSNavDialogueCallback onCountryCommand __asm__("d_0984f358");
extern const CGSNavDialogueCallback onRouteCommand __asm__("d_0984f360");
extern const CGSNavDialogueCallback onModeCommand __asm__("s_0984f368");
extern const CGSNavDialogueCallback onSpellFilterCommand __asm__("s_0984f370");
extern const CGSNavDialogueCallback onAttachCommand __asm__("d_0984f378");
extern const CGSNavDialogueCallback onReferenceCommand __asm__("d_0984f380");
extern const CGSNavDialogueCallback onGuidanceCommand __asm__("d_0984f388");
extern const CGSNavDialogueCallback onRemainingRouteCommand __asm__("d_0984f390");

static inline void addListener(CGSNavTimerSource &timers, CGSNavTimerTarget *target)
{
    timers.connect(target);
}

template <class Connection, class Command> static inline void link(Connection &connection, Command *command)
{
    connection.connect(command, command);
}

void CGSNavService::connect(CGSNavDialogueObject *dialogue)
{
    if (!dialogue)
        return;
    addListener(m_timers, (CGSNavTimerTarget *)&dialogue->m_ctrl);
    dialogue->m_appProxy = createAppProxy(appProxyName);
    dialogue->m_deviceProxy = createDeviceProxy(deviceProxyName);
    dialogue->m_contextTarget = &dialogue->m_appAccessTarget;
    dialogue->m_statusTarget = &dialogue->m_ctrl;
    dialogue->m_locationTarget = dialogue;
    dialogue->m_currentLDDevice.set(&dialogue->m_deviceProxy);
    dialogue->m_currentLDApp.set(&dialogue->m_appProxy);
    dialogue->m_liDevice.set(&dialogue->m_deviceProxy);
    dialogue->m_poiDevice.set(&dialogue->m_deviceProxy);
    dialogue->m_dbidDevice.set(&dialogue->m_deviceProxy);
    dialogue->m_fileDevice.set(&dialogue->m_deviceProxy);
    dialogue->m_appAccessApp.set(&dialogue->m_appProxy);
    CStringList filters;
    connectFiles(&dialogue->m_fileTarget, &dialogue->m_ctrl.m_firstStrategy, filters);
    connectPosition(&dialogue->m_positionTarget, &dialogue->m_ctrl.m_textStrategy);
    dialogue->m_muteCommand.setCallbacks(dialogue, onMuteCommand, 0, 0);
    dialogue->m_strategyCommand.setCallbacks(&dialogue->m_positionTarget, onStrategyCommand, 0, 0);
    dialogue->m_statusCommand.setCallbacks(&dialogue->m_positionTarget, onStatusCommand, 0, 0);
    dialogue->m_locationInfoCommand.setCallbacks(&dialogue->m_positionTarget, onLocationInfoCommand, 0, 0);
    dialogue->m_updateCommand.setCallbacks(&dialogue->m_fileTarget, onUpdateCommand, 0, 0);
    dialogue->m_inputResultCommand.setCallbacks(&dialogue->m_fileTarget, onInputResultCommand, 0, 0);
    dialogue->m_contextCommand.setCallbacks(&dialogue->m_positionTarget, onContextCommand, 0, 0);
    dialogue->m_rangeCommand.setCallbacks(&dialogue->m_appAccessTarget, onRangeCommand, 0, 0);
    dialogue->m_destinationCommand.setCallbacks(&dialogue->m_dbidTarget, onDestinationCommand, &dialogue->m_callbackCommand, 8000);
    dialogue->m_resultCommand.setCallbacks(dialogue, onResultCommand, &dialogue->m_callbackCommand, 8000);
    dialogue->m_notifyCommand.setCallbacks(dialogue, onNotifyCommand, &dialogue->m_callbackCommand, 6000);
    dialogue->m_fileCommand.setCallbacks(dialogue, onFileCommand, &dialogue->m_callbackCommand, 12000);
    dialogue->m_notifyCommandSecond.setCallbacks(dialogue, onNotifyCommandSecond, &dialogue->m_callbackCommand, 6000);
    dialogue->m_clearCommand.setCallbacks(&dialogue->m_poiTarget, onClearCommand, &dialogue->m_callbackCommand, 8000);
    dialogue->m_fileListCommand.setCallbacks(&dialogue->m_liTarget, onFileListCommand, &dialogue->m_callbackCommand, 10000);
    dialogue->m_fileStatusCommand.setCallbacks(&dialogue->m_poiTarget, onFileStatusCommand, &dialogue->m_callbackCommand, 6000);
    dialogue->m_fileNameCommand.setCallbacks(dialogue, onFileNameCommand, &dialogue->m_callbackCommand, 6000);
    dialogue->m_attributeCommand.setCallbacks(&dialogue->m_fileTarget, onAttributeCommand, &dialogue->m_callbackCommand, 40000);
    dialogue->m_formatCommand.setCallbacks(&dialogue->m_fileTarget, onFormatCommand, &dialogue->m_callbackCommand, 20000);
    dialogue->m_metricCommand.setCallbacks(&dialogue->m_ctrl, onMetricCommand, 0, 0);
    dialogue->m_poiStrategyCommand.setCallbacks(&dialogue->m_ctrl, onPoiStrategyCommand, 0, 0);
    dialogue->m_flagCommand.setCallbacks(&dialogue->m_appAccessTarget, onFlagCommand, 0, 0);
    dialogue->m_nameCommand.setCallbacks(dialogue->m_appProxy, onNameCommand, 0, 0);
    dialogue->m_flagCommandSecond.setCallbacks(&dialogue->m_appAccessTarget, onFlagCommandSecond, 0, 0);
    dialogue->m_countryCommand.setCallbacks(&dialogue->m_appAccessTarget, onCountryCommand, 0, 0);
    dialogue->m_routeCommand.setCallbacks(&dialogue->m_appAccessTarget, onRouteCommand, 0, 0);
    dialogue->m_modeCommand.setCallbacks(&dialogue->m_ctrl, onModeCommand, 0, 0);
    dialogue->m_spellFilterCommand.setCallbacks(&dialogue->m_ctrl, onSpellFilterCommand, 0, 0);
    dialogue->m_attachCommand.setCallbacks(&dialogue->m_poiTarget, onAttachCommand, 0, 0);
    dialogue->m_referenceCommand.setCallbacks(&dialogue->m_appAccessTarget, onReferenceCommand, &dialogue->m_callbackCommand, 8000);
    dialogue->m_guidanceCommand.setCallbacks(&dialogue->m_appAccessTarget, onGuidanceCommand, &dialogue->m_callbackCommand, 0);
    dialogue->m_remainingRouteCommand.setCallbacks(&dialogue->m_appAccessTarget, onRemainingRouteCommand, &dialogue->m_callbackCommand, 10000);
    dialogue->m_poiValues.set(&dialogue->m_muteValues);
    dialogue->m_dbidValues.set(&dialogue->m_muteValues);
    dialogue->m_positionValues.set(&dialogue->m_muteValues);
    dialogue->m_positionValuesSecond.set(&dialogue->m_rangeValues);
    dialogue->m_liValues.set(&dialogue->m_muteValues);
    dialogue->m_liValuesSecond.set(&dialogue->m_strategyValues);
    dialogue->m_ctrl.m_values.set(&dialogue->m_muteValues);
    dialogue->m_ctrl.m_valuesSecond.set(&dialogue->m_rangeValues);
    dialogue->m_fileValues.set(&dialogue->m_strategyValues);
    dialogue->m_fileValuesSecond.set(&dialogue->m_muteValues);
    link(dialogue->m_liMute, &dialogue->m_muteCommand);
    link(dialogue->m_liTarget, &dialogue->m_strategyCommand);
    dialogue->m_liCallbackState.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_value);
    link(dialogue->m_positionResult, &dialogue->m_resultCommand);
    dialogue->m_positionNotifyTrigger.connect(&dialogue->m_notifyCommand);
    link(dialogue->m_positionMute, &dialogue->m_muteCommand);
    dialogue->m_positionTarget.connect(&dialogue->m_busyCommand, (SGSNavDialogueValue *)&dialogue->m_strategyValues);
    link(dialogue->m_poiMute, &dialogue->m_muteCommand);
    dialogue->m_poiCallbackState.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_valueSecond);
    dialogue->m_poiCallbackStateSecond.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_valueThird);
    dialogue->m_poiCallbackState.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_valueSecond);
    dialogue->m_dbidCallbackState.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_valueFourth);
    link(dialogue->m_dbidMute, &dialogue->m_muteCommand);
    dialogue->m_currentLDBusyState.connect(&dialogue->m_busyCommand, (SGSNavDialogueValue *)&dialogue->m_muteValues);
    dialogue->m_currentLDCallbackState.connect(&dialogue->m_callbackCommand, (SGSNavDialogueValue *)&dialogue->m_rangeValues);
    dialogue->m_currentLDCallbackStateSecond.connect(&dialogue->m_callbackCommand, (SGSNavDialogueValue *)&dialogue->m_rangeValues);
    dialogue->m_currentLDCallbackStateThird.connect(&dialogue->m_callbackCommand, (SGSNavDialogueValue *)&dialogue->m_rangeValues);
    dialogue->m_currentLDCallbackTrigger.connect(&dialogue->m_callbackCommand);
    dialogue->m_currentLDCallbackStateFourth.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_valueFifth);
    link(dialogue->m_currentLDSpellFilter, &dialogue->m_spellFilterCommand);
    link(dialogue->m_fileTarget, &dialogue->m_strategyCommand);
    link(dialogue->m_fileMute, &dialogue->m_muteCommand);
    dialogue->m_fileCallbackState.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_value6);
    dialogue->m_fileCallbackStateSecond.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_value7);
    dialogue->m_fileBusyState.connect(&dialogue->m_busyCommand, &dialogue->m_ctrl.m_value8);
    link(dialogue->m_ctrl.m_destination, &dialogue->m_destinationCommand);
    link(dialogue->m_ctrl.m_result, &dialogue->m_resultCommand);
    dialogue->m_ctrl.m_notifyTrigger.connect(&dialogue->m_notifyCommand);
    link(dialogue->m_ctrl.m_file, &dialogue->m_fileCommand);
    dialogue->m_ctrl.m_notifyTriggerSecond.connect(&dialogue->m_notifyCommandSecond);
    dialogue->m_ctrl.m_clearTrigger.connect(&dialogue->m_clearCommand);
    link(dialogue->m_ctrl.m_fileList, &dialogue->m_fileListCommand);
    link(dialogue->m_ctrl.m_fileStatus, &dialogue->m_fileStatusCommand);
    link(dialogue->m_ctrl.m_fileName, &dialogue->m_fileNameCommand);
    link(dialogue->m_ctrl.m_status, &dialogue->m_statusCommand);
    link(dialogue->m_ctrl.m_locationInfo, &dialogue->m_locationInfoCommand);
    link(dialogue->m_ctrl.m_mute, &dialogue->m_muteCommand);
    link(dialogue->m_ctrl.m_attribute, &dialogue->m_attributeCommand);
    link(dialogue->m_ctrl.m_format, &dialogue->m_formatCommand);
    dialogue->m_ctrl.m_updateTrigger.connect(&dialogue->m_updateCommand);
    link(dialogue->m_ctrl.m_inputResult, &dialogue->m_inputResultCommand);
    dialogue->m_ctrl.m_referenceTrigger.connect(&dialogue->m_referenceCommand);
    link(dialogue->m_ctrl.m_guidance, &dialogue->m_guidanceCommand);
    link(dialogue->m_ctrl.m_remainingRoute, &dialogue->m_remainingRouteCommand);
    link(dialogue->m_ctrl.m_flag, &dialogue->m_flagCommand);
    link(dialogue->m_ctrl.m_name, &dialogue->m_nameCommand);
    link(dialogue->m_ctrl.m_country, &dialogue->m_countryCommand);
    link(dialogue->m_ctrl.m_flagSecond, &dialogue->m_flagCommandSecond);
    dialogue->m_ctrl.m_routeTrigger.connect(&dialogue->m_routeCommand);
    link(dialogue->m_ctrl.m_range, &dialogue->m_rangeCommand);
    link(dialogue->m_ctrl.m_context, &dialogue->m_contextCommand);
    dialogue->m_ctrl.m_attachTrigger.connect(&dialogue->m_attachCommand);
    dialogue->m_appAccessCallbackState.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_value6);
    dialogue->m_appAccessCallbackStateSecond.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_value7);
    dialogue->m_appAccessCallbackStateThird.connect(&dialogue->m_callbackCommand, &dialogue->m_ctrl.m_value9);
    dialogue->m_appAccessBusyState.connect(&dialogue->m_busyCommand, &dialogue->m_ctrl.m_value8);
    link(dialogue->m_appAccessMetric, &dialogue->m_metricCommand);
    link(dialogue->m_appAccessPoiStrategy, &dialogue->m_poiStrategyCommand);
    link(dialogue->m_appAccessMode, &dialogue->m_modeCommand);
    link(dialogue->m_appAccessMute, &dialogue->m_muteCommand);
    dialogue->m_appAccessValues.set(&dialogue->m_muteValues);
    dialogue->m_appAccessStart.start();
    dialogue->m_currentLDStart.start();
    dialogue->m_liStart.start();
    dialogue->m_poiStart.start();
    dialogue->m_dbidStart.start();
    dialogue->m_fileStart.start();
}
