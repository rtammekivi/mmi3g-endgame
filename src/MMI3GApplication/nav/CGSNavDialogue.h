#ifndef CGSNAVDIALOGUE_H
#define CGSNAVDIALOGUE_H

#pragma interface

class CGNavAppProxy;
class CGNavDeviceProxy;

void releaseProxy(CGNavAppProxy *proxy) __asm__("FUN_08175550");
void releaseProxy(CGNavDeviceProxy *proxy) __asm__("FUN_08105bf0");

class CGSNavDialogueAttributes {
private:
    int m_0[8];
};

class CGSNavDialogueContext {
private:
    int m_0;
};

class CGSNavDialogueSource : public CGSNavDialogueAttributes, public CGSNavDialogueContext {
};

struct SGSNavDialogueValues {
    int m_values[4];
};

struct SGSNavDialogueAppProxy {
    CGNavAppProxy *m_proxy;
    int m_reserved[3];
};

struct SGSNavDialogueDeviceProxy {
    CGNavDeviceProxy *m_proxy;
    int m_reserved[3];
};

class CGSNavDialogueCurrentLD {
public:
    explicit CGSNavDialogueCurrentLD(CGSNavDialogueContext *context);
    ~CGSNavDialogueCurrentLD();
    CGSNavDialogueSource *source() { return &m_source; }

private:
    int m_0[15];
    CGSNavDialogueSource m_source;
    int m_96[119];
};

class CGSNavDialoguePosition {
public:
    CGSNavDialoguePosition();
    ~CGSNavDialoguePosition();

private:
    int m_0[18];
};

class CGSNavDialogueLI {
public:
    explicit CGSNavDialogueLI(CGSNavDialogueContext *context);
    ~CGSNavDialogueLI();
    int *command() { return m_36; }

private:
    int m_0[9];
    int m_36[54];
};

class CGSNavDialogueTarget {
public:
    void set(int mode, int *command) __asm__("FUN_08dad826");

private:
    int m_mode;
    int *m_command;
};

class CGSNavDialoguePOI {
public:
    explicit CGSNavDialoguePOI(CGSNavDialogueContext *context);
    ~CGSNavDialoguePOI();

private:
    int m_0[31];
};

class CGSNavDialogueDBID {
public:
    explicit CGSNavDialogueDBID(CGSNavDialogueContext *context);
    ~CGSNavDialogueDBID();

private:
    int m_0[20];
};

class CGSNavDialogueFile {
public:
    explicit CGSNavDialogueFile(CGSNavDialogueContext *context);
    ~CGSNavDialogueFile();

private:
    int m_0[81];
};

class CGSNavDialogueAppAccess {
public:
    explicit CGSNavDialogueAppAccess(CGSNavDialogueContext *context);
    ~CGSNavDialogueAppAccess();

private:
    int m_0[53];
};

class CGSNavDialogueCtrl {
public:
    explicit CGSNavDialogueCtrl(CGSNavDialogueContext *context);
    ~CGSNavDialogueCtrl();

private:
    int m_0[149];

public:
    CGSNavDialogueTarget m_target;

private:
    int m_604[305];
};

class CGSNavDialogueHMI {
public:
    explicit CGSNavDialogueHMI(CGSNavDialogueContext *context);
    ~CGSNavDialogueHMI();

private:
    int m_0[72];
};

class CGSNavDialogueBusyCommand {
public:
    CGSNavDialogueBusyCommand();
    ~CGSNavDialogueBusyCommand();

private:
    int m_0[9];
};

class CGSNavDialogueCallbackCommand {
public:
    explicit CGSNavDialogueCallbackCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueCallbackCommand();

private:
    int m_0[9];
};

class CGSNavDialogueMuteCommand {
public:
    CGSNavDialogueMuteCommand();
    ~CGSNavDialogueMuteCommand();

private:
    int m_0[20];
};

class CGSNavDialogueStrategyCommand {
public:
    CGSNavDialogueStrategyCommand();
    ~CGSNavDialogueStrategyCommand();

private:
    int m_0[20];
};

class CGSNavDialogueContextCommand {
public:
    CGSNavDialogueContextCommand();
    ~CGSNavDialogueContextCommand();

private:
    int m_0[20];
};

class CGSNavDialogueStatusCommand {
public:
    explicit CGSNavDialogueStatusCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueStatusCommand();

private:
    int m_0[20];
};

class CGSNavDialogueUpdateCommand {
public:
    CGSNavDialogueUpdateCommand();
    ~CGSNavDialogueUpdateCommand();

private:
    int m_0[9];
};

class CGSNavDialogueInputResultCommand {
public:
    CGSNavDialogueInputResultCommand();
    ~CGSNavDialogueInputResultCommand();

private:
    int m_0[26];
};

class CGSNavDialogueRangeCommand {
public:
    CGSNavDialogueRangeCommand();
    ~CGSNavDialogueRangeCommand();

private:
    int m_0[20];
};

class CGSNavDialogueLocationInfoCommand {
public:
    explicit CGSNavDialogueLocationInfoCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueLocationInfoCommand();

private:
    int m_0[44];
};

class CGSNavDialogueLocationCommand {
public:
    CGSNavDialogueLocationCommand();
    ~CGSNavDialogueLocationCommand();

private:
    int m_0[20];
};

class CGSNavDialogueDestinationCommand {
public:
    explicit CGSNavDialogueDestinationCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueDestinationCommand();

private:
    int m_0[32];
};

class CGSNavDialogueResultCommand {
public:
    explicit CGSNavDialogueResultCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueResultCommand();

private:
    int m_0[20];
};

class CGSNavDialogueNotifyCommand {
public:
    explicit CGSNavDialogueNotifyCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueNotifyCommand();

private:
    int m_0[9];
};

class CGSNavDialogueFileCommand {
public:
    explicit CGSNavDialogueFileCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueFileCommand();

private:
    int m_0[20];
};

class CGSNavDialogueClearCommand {
public:
    explicit CGSNavDialogueClearCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueClearCommand();

private:
    int m_0[9];
};

class CGSNavDialogueFileListCommand {
public:
    explicit CGSNavDialogueFileListCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueFileListCommand();

private:
    int m_0[26];
};

class CGSNavDialogueFileStatusCommand {
public:
    explicit CGSNavDialogueFileStatusCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueFileStatusCommand();

private:
    int m_0[22];
};

class CGSNavDialogueFileNameCommand {
public:
    explicit CGSNavDialogueFileNameCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueFileNameCommand();

private:
    int m_0[20];
};

class CGSNavDialogueAttributeCommand {
public:
    explicit CGSNavDialogueAttributeCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueAttributeCommand();

private:
    int m_0[20];
};

class CGSNavDialogueFormatCommand {
public:
    explicit CGSNavDialogueFormatCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueFormatCommand();

private:
    int m_0[20];
};

class CGSNavDialogueMetricCommand {
public:
    CGSNavDialogueMetricCommand();
    ~CGSNavDialogueMetricCommand();

private:
    int m_0[20];
};

class CGSNavDialoguePoiStrategyCommand {
public:
    CGSNavDialoguePoiStrategyCommand();
    ~CGSNavDialoguePoiStrategyCommand();

private:
    int m_0[22];
};

class CGSNavDialogueFlagCommand {
public:
    CGSNavDialogueFlagCommand();
    ~CGSNavDialogueFlagCommand();

private:
    int m_0[20];
};

class CGSNavDialogueNameCommand {
public:
    CGSNavDialogueNameCommand();
    ~CGSNavDialogueNameCommand();

private:
    int m_0[20];
};

class CGSNavDialogueCountryCommand {
public:
    CGSNavDialogueCountryCommand();
    ~CGSNavDialogueCountryCommand();

private:
    int m_0[20];
};

class CGSNavDialogueRouteCommand {
public:
    CGSNavDialogueRouteCommand();
    ~CGSNavDialogueRouteCommand();

private:
    int m_0[9];
};

class CGSNavDialogueModeCommand {
public:
    CGSNavDialogueModeCommand();
    ~CGSNavDialogueModeCommand();

private:
    int m_0[20];
};

class CGSNavDialogueReferenceCommand {
public:
    explicit CGSNavDialogueReferenceCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueReferenceCommand();

private:
    int m_0[9];
};

class CGSNavDialogueGuidanceCommand {
public:
    explicit CGSNavDialogueGuidanceCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueGuidanceCommand();

private:
    int m_0[22];
};

class CGSNavDialogueRemainingRouteCommand {
public:
    explicit CGSNavDialogueRemainingRouteCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueRemainingRouteCommand();

private:
    int m_0[20];
};

class CGSNavDialogueRequestCommand {
public:
    explicit CGSNavDialogueRequestCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueRequestCommand();
    void setRequest(int request) __asm__("FUN_08daee0c");

private:
    int m_0[9];
};

class CGSNavDialogueSourceCommand {
public:
    explicit CGSNavDialogueSourceCommand(CGSNavDialogueSource *source) : m_command(source) {}
    void setRequest(int request) { m_command.setRequest(request); }

private:
    CGSNavDialogueRequestCommand m_command;
};

class CGSNavDialogueStateCommand {
public:
    CGSNavDialogueStateCommand();
    ~CGSNavDialogueStateCommand();

private:
    int m_0[20];
};

class CGSNavDialogueTextCommand {
public:
    CGSNavDialogueTextCommand();
    ~CGSNavDialogueTextCommand();

private:
    int m_0[20];
};

class CGSNavDialogueSpellFilterCommand {
public:
    CGSNavDialogueSpellFilterCommand();
    ~CGSNavDialogueSpellFilterCommand();

private:
    int m_0[34];
};

class CGSNavDialogueAttachCommand {
public:
    explicit CGSNavDialogueAttachCommand(CGSNavDialogueContext *context);
    ~CGSNavDialogueAttachCommand();

private:
    int m_0[9];
};

class CGSNavDialogue {
public:
    explicit CGSNavDialogue(CGSNavDialogueContext *context);
    ~CGSNavDialogue();
    void reset(const char *name) __asm__("FUN_08dad2a0");

private:
    CGSNavDialogueCurrentLD m_currentLD;
    CGSNavDialoguePosition m_position;
    CGSNavDialogueLI m_li;
    CGSNavDialoguePOI m_poi;
    CGSNavDialogueDBID m_dbid;
    CGSNavDialogueFile m_file;
    CGSNavDialogueAppAccess m_appAccess;
    CGSNavDialogueCtrl m_ctrl;
    CGSNavDialogueHMI m_hmi;
    SGSNavDialogueValues m_muteValues;
    SGSNavDialogueValues m_strategyValues;
    SGSNavDialogueValues m_rangeValues;
    SGSNavDialogueAppProxy m_app;
    SGSNavDialogueDeviceProxy m_device;
    SGSNavDialogueValues m_contextValues;
    SGSNavDialogueValues m_statusValues;
    SGSNavDialogueValues m_locationValues;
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
    CGSNavDialogueSourceCommand m_requestCommand;
    CGSNavDialogueRequestCommand m_requestCommandSecond;
    CGSNavDialogueStateCommand m_stateCommand;
    CGSNavDialogueTextCommand m_textCommand;
    CGSNavDialogueSpellFilterCommand m_spellFilterCommand;
    CGSNavDialogueAttachCommand m_attachCommand;
};

#endif
