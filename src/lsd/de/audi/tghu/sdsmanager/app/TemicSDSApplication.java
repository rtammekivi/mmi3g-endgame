// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.sdsmanager.app;

import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.sds.GCFList;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.metrics.Distance;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.SDSApplication;
import de.audi.tghu.sdsmanager.app.AppSDSManager;
import de.audi.tghu.sdsmanager.app.SDSAudioHandler;
import de.audi.tghu.sdsmanager.app.SDSDispatcher;
import de.audi.tghu.sdsmanager.app.TemicSDSAdapter;

public class TemicSDSApplication implements SDSApplication
{
    private static final int HELP_TYPE_UNKNOWN = -1;
    private static final int HELP_TYPE_GENERIC = 0;
    private static final int HELP_TYPE_ADB = 1;
    private static final int HELP_TYPE_MEDIA = 2;
    private static final int HELP_TYPE_NAVI = 3;
    private static final int HELP_TYPE_PHONE = 4;
    private static final int HELP_TYPE_TUNER = 5;
    private static final int HELP_TYPE_POSTTRAINING = 6;
    private static final int[] generalSDSCommands;
    private static int postTrainingCaseNumber;
    private static String postTrainingCommand;
    private boolean postTrainingActive;
    private String sdsCallNumber;
    private LogChannel lc;
    private TemicSDSAdapter adapter;
    private HMIService hmiService;
    
    TemicSDSApplication(final HMIService hmiService, final TemicSDSAdapter adapter, final LogChannel lc) {
        this.postTrainingActive = false;
        this.sdsCallNumber = "";
        this.hmiService = hmiService;
        this.adapter = adapter;
        this.lc = lc;
    }
    
    public int[] getCommands() {
        return TemicSDSApplication.generalSDSCommands;
    }
    
    public boolean isPTTBlocked() {
        return false;
    }
    
    public void sessionEnded() {
        this.lc.log(10000000, 1311090);
    }
    
    public void pttTyped() {
        this.lc.log(10000000, 1311091);
    }
    
    public String getStatus(final int n) {
        return null;
    }
    
    public void processCommand(final int n, final String sdsCallNumber, final String s) {
        this.sdsCallNumber = sdsCallNumber;
        if (n == SDSCallContainer.SYSTEM_APPSET.id) {
            this.lc.log(10000000, 1311092);
            this.processAppSet(s);
        }
        else if (n == SDSCallContainer.SYSTEM_AUDIOGET.id) {
            this.lc.log(10000000, 1311093);
            this.processAudioGet();
        }
        else if (n == SDSCallContainer.SYSTEM_DEVICESGET.id) {
            this.lc.log(10000000, 1311094);
            this.adapter.sendResult(n, sdsCallNumber, this.adapter.getDevicesGCFString());
        }
        else if (n == SDSCallContainer.SYSTEM_LANGUAGEGET.id) {
            this.lc.log(10000000, 1311095);
            this.adapter.sendResult(n, sdsCallNumber, this.adapter.getLanguageGCFString());
        }
        else if (n == SDSCallContainer.SYSTEM_LISTHIDE.id) {
            this.lc.log(10000000, 1311096);
            this.processListHide();
        }
        else if (n == SDSCallContainer.SYSTEM_LISTLINEGET.id) {
            this.lc.log(10000000, "processCommand: SYSTEM_LISTLINEGET called!");
            this.processListLineGet();
        }
        else if (n == SDSCallContainer.SYSTEM_LISTLINESET.id) {
            this.lc.log(10000000, 1311097);
            this.processListLineSet(n, s);
        }
        else if (n == SDSCallContainer.SYSTEM_LISTPAGESET.id) {
            this.lc.log(10000000, 1311098);
            this.processListPageSet(n, s);
        }
        else if (n == SDSCallContainer.SYSTEM_SESSIONSTART.id) {
            this.lc.log(10000000, 1311099);
            this.processSessionStart();
        }
        else if (n == SDSCallContainer.SYSTEM_SESSIONSTARTEXTENDED.id) {
            this.lc.log(10000000, 1311100);
            this.processSessionStartExtended();
        }
        else if (n == SDSCallContainer.SYSTEM_SESSIONEND.id) {
            this.lc.log(10000000, 1311101);
            this.processSessionEnd();
        }
        else if (n == SDSCallContainer.SYSTEM_SESSIONWAIT.id) {
            this.lc.log(10000000, 1311102);
            this.processSessionWait();
        }
        else if (n == SDSCallContainer.SYSTEM_SETTINGSGET.id) {
            this.lc.log(10000000, 1311103);
            this.processSettingsGet();
        }
        else if (n == SDSCallContainer.SYSTEM_STATESET.id) {
            this.lc.log(10000000, 1311104);
            this.processStateSet(s);
        }
        else if (n == SDSCallContainer.SYSTEM_TEXTCLEAR.id) {
            this.lc.log(10000000, 1311105);
            this.processTextClear(s);
        }
        else if (n == SDSCallContainer.SYSTEM_TEXTDISPLAY.id) {
            this.lc.log(10000000, 1311106);
            this.processTextDisplay(s);
        }
        else if (n == SDSCallContainer.SYSTEM_TEXTHIGHLIGHT.id) {
            this.lc.log(10000000, 1311107);
            this.processTextHighlight(s);
        }
        else if (n == SDSCallContainer.SYSTEM_VARIANTGET.id) {
            this.lc.log(10000000, 1311108);
            this.processVariantGet();
        }
        else if (n == SDSCallContainer.SYSTEM_VEDATAGET.id) {
            this.lc.log(10000000, 1311109);
            this.processVEDataGet();
        }
        else if (n == SDSCallContainer.SYSTEM_VIDEOGET.id) {
            this.lc.log(10000000, 1311110);
            this.processVideoGet();
        }
        else if (n == SDSCallContainer.SYSTEM_VIDEOSET.id) {
            this.lc.log(10000000, 1311111);
            this.processVideoSet(s);
        }
        else {
            this.lc.log(10000, 1311112, n);
        }
    }
    
    private void processSessionStart() {
        boolean startSession = true;
        if (this.adapter.isSDSVolumeSettingActive()) {
            this.lc.log(10000000, "processSessionStart: VOLUME setting dialog is active or ending, returning OK!");
        }
        else {
            startSession = AppSDSManager.getInstance().startSession();
        }
        this.adapter.sendResult(SDSCallContainer.SYSTEM_SESSIONSTART.id, this.sdsCallNumber, startSession ? GCFContainer.SDS_OK.id : GCFContainer.SDS_ERROR.id);
    }
    
    private void processSessionStartExtended() {
        final SDSDispatcher instance = SDSDispatcher.getInstance();
        final String naviStatus = this.getNaviStatus(instance);
        if (this.adapter.isSDSVolumeSettingActive()) {
            this.lc.log(10000000, "processSessionStart: VOLUME setting dialog is active or ending, returning OK!");
            this.sdsSessionStartExtendedResult(true, naviStatus);
            return;
        }
        if (!AppSDSManager.getInstance().startSession()) {
            this.lc.log(10000, 1311115);
            this.sdsSessionStartExtendedResult(false, naviStatus);
            return;
        }
        this.sdsSessionStartExtendedResult(this.getTunerStatus(instance) != null, naviStatus);
    }
    
    private void sdsSessionStartExtendedResult(final boolean b, final String s) {
        this.lc.log(10000000, 1311116, b, s);
        final StringBuffer sb = new StringBuffer();
        GCFContainer.SYSTEM_SESSION_START_RESULT.appendObject(sb, b ? GCFContainer.SYSTEM_RESULT_OK : GCFContainer.SYSTEM_RESULT_ERROR);
        sb.append(this.buildVideoContextResult()).append(this.buildAudioContextResult()).append(s);
        this.adapter.sendResult(SDSCallContainer.SYSTEM_SESSIONSTARTEXTENDED.id, this.sdsCallNumber, sb.toString());
    }
    
    private String getTunerStatus(final SDSDispatcher sdsDispatcher) {
        return "";
    }
    
    private String getNaviStatus(final SDSDispatcher sdsDispatcher) {
        if (SysConst.getSysConst(23) == 1) {
            this.lc.log(10000000, 1311117);
            final SDSApplication application = sdsDispatcher.getApplication(15);
            if (application != null) {
                final String status = application.getStatus(SDSCallContainer.SYSTEM_SESSIONSTARTEXTENDED.id);
                if (status != null) {
                    return status;
                }
                this.lc.log(10000, "getNaviStatus: No naviStatus found!");
            }
            else {
                this.lc.log(10000, 1311118);
            }
        }
        this.lc.log(10000000, 1311119);
        final StringBuffer sb = new StringBuffer();
        GCFContainer.NAVI_GUIDANCE_STATUS.appendObject(sb, GCFContainer.NAVI_GUIDANCE_STATUS_INACTIVE);
        return sb.toString();
    }
    
    private void processSessionWait() {
        boolean waitForAudio = true;
        if (this.adapter.isSDSVolumeSettingActive()) {
            this.lc.log(10000000, "processSessionWait: Volume setting dialog is active or ending, returning OK without requesting audio connections!");
        }
        else {
            this.lc.log(10000000, 1311121);
            SDSAudioHandler.getInstance().requestSDSAudioConnection();
            waitForAudio = SDSAudioHandler.getInstance().waitForAudio(true);
        }
        this.adapter.sendResult(SDSCallContainer.SYSTEM_SESSIONWAIT.id, this.sdsCallNumber, waitForAudio ? GCFContainer.SDS_OK.id : GCFContainer.SDS_ERROR.id);
    }
    
    private void processSessionEnd() {
        this.lc.log(10000000, 1311122);
        AppSDSManager appSDSManager = AppSDSManager.getInstance();
        boolean bl = true;
        if (this.adapter.isSDSVolumeSettingActive()) {
            this.lc.log(10000000, "processSessionEnd: Volume setting dialog is ending, unsetting volume setting active flag, NOT releasing audio connections!");
            this.adapter.setSDSVolumeSettingActive(false);
            bl = appSDSManager.endSession(false);
        } else {
            if (this.adapter.isSDSAborting()) {
                this.lc.log(10000000, 1311124);
                SDSAudioHandler.getInstance().setKeepDownlink(false);
            }
            this.lc.log(10000000, "processSessionEnd: Releasing audio connections!");
            bl = appSDSManager.endSession(true);
        }
        this.adapter.sendResult(SDSCallContainer.SYSTEM_SESSIONEND.id, this.sdsCallNumber, bl ? GCFContainer.SDS_OK.id : GCFContainer.SDS_ERROR.id);
    }
    
    private void processAppSet(final String s) {
        final GCFConst value = GCFContainer.SYSTEM_APPLICATION_SET.getValue(s);
        final boolean changed = AppSDSManager.getInstance().changeActiveApplication(value);
        this.adapter.sendResult(SDSCallContainer.SYSTEM_APPSET.id, this.sdsCallNumber, changed ? GCFContainer.SDS_OK.id : GCFContainer.SDS_ERROR.id);
    }
    
    private String buildAudioContextResult() {
        final GCFConst retrieveAudioSource = this.retrieveAudioSource();
        final StringBuffer sb = new StringBuffer();
        GCFContainer.SYSTEM_AUDIO_APPLICATION.appendObject(sb, retrieveAudioSource);
        return sb.toString();
    }
    
    private void processAudioGet() {
        final StringBuffer sb = new StringBuffer();
        GCFContainer.SYSTEM_AUDIO_GET_RESULT.appendObject(sb, GCFContainer.SYSTEM_RESULT_OK);
        sb.append(this.buildAudioContextResult());
        this.adapter.sendResult(SDSCallContainer.SYSTEM_AUDIOGET.id, this.sdsCallNumber, sb.toString());
    }
    
    private GCFConst retrieveAudioSource() {
        ChoiceModelApp choiceModelApp;
        int n;
        GCFConst gCFConst;
        choiceModelApp = SysApp.getInstance().getModelBank().activeEntertainmentConnectionChoice;
        n = choiceModelApp.getValue();
        this.lc.log(10000000, 1311125, (long)n);
        switch (n) {
            case 13: 
            case 14: {
                gCFConst = GCFContainer.SYSTEM_AUDIO_TUNER_AM;
                break;
            }
            case 26: {
                gCFConst = GCFContainer.SYSTEM_AUDIO_TUNER_DAB;
                break;
            }
            case 12: {
                gCFConst = GCFContainer.SYSTEM_AUDIO_TUNER_FM;
                break;
            }
            case 28: {
                gCFConst = GCFContainer.SYSTEM_AUDIO_TUNER_SAT;
                break;
            }
            case 22: {
                gCFConst = GCFContainer.SYSTEM_AUDIO_MEDIA_CDC;
                break;
            }
            case 23: {
                gCFConst = GCFContainer.SYSTEM_AUDIO_MEDIA_DVDC;
                break;
            }
            case 18: 
            case 19: 
            case 20: {
                gCFConst = GCFContainer.SYSTEM_AUDIO_MEDIA;
                break;
            }
            case 29: {
                gCFConst = GCFContainer.SYSTEM_AUDIO_MEDIA_TV;
                break;
            }
            default: {
                gCFConst = GCFContainer.SYSTEM_AUDIO_DEFAULT;
                this.lc.log(100000, 1311126, (long)n);
            }
        }
        return gCFConst;
    }
    
    private void processListLineGet() {
        GCFConst gcfConst = GCFContainer.SYSTEM_RESULT_OK;
        final int value = SysApp.getInstance().getModelBank().sdsEnumerationNumberChoice.getValue();
        this.lc.log(10000000, "processListLineGet: lineNumber=%1 (1-indexed)!", value);
        if (value < 1) {
            gcfConst = GCFContainer.SYSTEM_RESULT_ERROR;
        }
        final StringBuffer sb = new StringBuffer();
        GCFContainer.SYSTEM_LIST_LINE_GET_RESULT.appendObject(sb, gcfConst);
        GCFContainer.LINE_NUMBER.appendObject(sb, new Integer(value));
        this.adapter.sendResult(GCFContainer.SYSTEM_LISTLINEGET.id, this.sdsCallNumber, sb.toString());
    }
    
    private void processListLineSet(final int n, final String s) {
        final int line = GCFContainer.SYSTEM_LIST_LINE_NUMBER.getInteger(s);
        this.hmiService.fireSDSEvent(n, 5, line);
    }
    
    private void processListPageSet(int n, String string) {
        int n2 = GCFContainer.SYSTEM_LIST_PAGE.getValue((String)string).id;
        int n3 = this.getPageType(n2);
        this.hmiService.fireSDSEvent(n, n3, 0);
    }
    
    private int getPageType(final int n) {
        if (n == GCFContainer.SYSTEM_LIST_PAGE_DOWN.id) {
            return 4;
        }
        if (n == GCFContainer.SYSTEM_LIST_PAGE_FIRST.id) {
            return 1;
        }
        if (n == GCFContainer.SYSTEM_LIST_PAGE_LAST.id) {
            return 2;
        }
        if (n == GCFContainer.SYSTEM_LIST_PAGE_UP.id) {
            return 3;
        }
        this.lc.log(10000, 1311127, n);
        return -1;
    }
    
    private void processListHide() {
        AppSDSManager.getInstance().removeSDSPopups();
        this.adapter.sendResult(SDSCallContainer.SYSTEM_LISTHIDE.id, this.sdsCallNumber, GCFContainer.SDS_OK.id);
    }
    
    private void processSettingsGet() {
        final StringBuffer sb = new StringBuffer();
        GCFContainer.SYSTEM_SETTINGS_GET_RESULT.appendObject(sb, GCFContainer.SYSTEM_RESULT_OK);
        GCFContainer.SYSTEM_SETTINGS_BEEP.appendObject(sb, this.adapter.getBeepOn() ? GCFContainer.TRUE : GCFContainer.FALSE);
        GCFContainer.SYSTEM_SETTINGS_EXPERT.appendObject(sb, this.adapter.getExpertMode() ? GCFContainer.TRUE : GCFContainer.FALSE);
        GCFContainer.SYSTEM_SETTINGS_QUICKMODE.appendObject(sb, this.adapter.getQuickMode() ? GCFContainer.TRUE : GCFContainer.FALSE);
        GCFContainer.SYSTEM_SETTINGS_MAPSCALE.appendObject(sb, (Distance.getSystemUnit() == 1) ? GCFContainer.SYSTEM_MAPSCALE_METRIC : GCFContainer.SYSTEM_MAPSCALE_IMPERIAL);
        this.adapter.sendResult(SDSCallContainer.SYSTEM_SETTINGSGET.id, this.sdsCallNumber, sb.toString());
    }
    
    private void processStateSet(final String s) {
        boolean b = true;
        boolean waitingforLanguage = false;
        final GCFConst value = GCFContainer.SYSTEM_STATE.getValue(s);
        final boolean checkStarted = this.checkStarted(GCFContainer.SYSTEM_STATE_ACTION.getValue(s));
        final AppSDSManager instance = AppSDSManager.getInstance();
        final ChoiceModelApp adbSDSLoadingChoice = this.adapter.getSettingsModels().adbSDSLoadingChoice;
        if (value == GCFContainer.SYSTEM_STATE_RECOGNITION) {
            this.lc.log(10000000, 1311128, checkStarted ? "started" : "stopped");
            b = true;
        }
        else if (value == GCFContainer.SYSTEM_STATE_DELETE_VE) {
            this.lc.log(10000000, 1311129, checkStarted ? "started" : "stopped");
        }
        else if (value == GCFContainer.SYSTEM_STATE_PAUSE) {
            this.lc.log(10000000, 1311130, checkStarted ? "started" : "stopped");
            instance.triggerSDSPause(checkStarted);
        }
        else if (value == GCFContainer.SYSTEM_STATE_WAITING_FOR_LANGUAGE) {
            waitingforLanguage = true;
            this.lc.log(10000000, 1311131);
        }
        else if (value == GCFContainer.SYSTEM_STATE_LANGUAGE_LOAD) {
            this.lc.log(10000000, 1311132, checkStarted ? "started" : "stopped");
            instance.setLanguageLoading(checkStarted);
        }
        else if (value == GCFContainer.SYSTEM_STATE_ADB_LOAD) {
            this.lc.log(10000000, 1311133, checkStarted ? "started" : "stopped");
            instance.setADBLoading(checkStarted);
            adbSDSLoadingChoice.setValue(checkStarted ? 1 : 0);
            this.lc.log(10000000, 1311134, adbSDSLoadingChoice.getValue());
        }
        else if (value == GCFContainer.SYSTEM_STATE_MP_LOAD) {
            this.lc.log(10000000, 1311135, checkStarted ? "started" : "stopped");
            instance.setMPLoading(checkStarted);
            adbSDSLoadingChoice.setValue(checkStarted ? 1 : 0);
            this.lc.log(10000000, 1311134, adbSDSLoadingChoice.getValue());
        }
        else if (value == GCFContainer.SYSTEM_STATE_CURSOR_MOVING) {
            this.lc.log(10000000, "processStateSet: Cursor moving is %1!", checkStarted ? "started" : "stopped");
        }
        else {
            this.lc.log(100000, 1311136, value.name);
            b = false;
        }
        this.adapter.setWaitingforLanguage(waitingforLanguage);
        this.adapter.sendResult(SDSCallContainer.SYSTEM_STATESET.id, this.sdsCallNumber, b ? GCFContainer.SDS_OK.id : GCFContainer.SDS_ERROR.id);
        if (value == GCFContainer.SYSTEM_STATE_RECOGNITION) {
            this.lc.log(10000000, "Triggering recognition state related actions!");
            instance.setRecognition(checkStarted);
        }
    }
    
    private boolean checkStarted(final GCFConst gcfConst) {
        if (gcfConst == GCFContainer.SYSTEM_STATE_BEGIN) {
            return true;
        }
        if (gcfConst == GCFContainer.SYSTEM_STATE_END) {
            return false;
        }
        this.lc.log(100000, 1311137, gcfConst.name);
        return false;
    }
    
    private void processTextClear(final String s) {
        final GCFConst value = GCFContainer.TEXT_TYPE.getValue(s);
        this.lc.log(10000000, 1311138, value);
        boolean b = true;
        if (value == null) {
            this.lc.log(10000, 1311139);
            b = false;
        }
        else {
            final int id = value.id;
            if (id == GCFContainer.TEXT_TYPE_ALL_HELP.id) {
                if (this.adapter.getHelpActive()) {
                    this.lc.log(10000000, 1311140);
                    this.adapter.setHelpActive(false);
                    this.hmiService.removePopup(5);
                }
                else {
                    this.lc.log(10000000, 1311141);
                }
            }
            else if (id == GCFContainer.TEXT_TYPE_POSTTRAINING.id) {
                this.lc.log(10000000, 1311142);
                this.adapter.getSettingsModels().sdsPosttrainingAbortButton.fireEvent(0);
            }
            else {
                this.lc.log(10000, 1311143, id);
                b = false;
            }
        }
        this.adapter.sendResult(SDSCallContainer.SYSTEM_TEXTCLEAR.id, this.sdsCallNumber, b ? GCFContainer.SDS_OK.id : GCFContainer.SDS_ERROR.id);
    }
    
    private void processTextDisplay(String string) {
        String string2 = GCFContainer.TEXT.getString(string);
        GCFConst gCFConst = GCFContainer.TEXT_TYPE.getValue(string);
        this.lc.log(10000000, 1311144, (Object)string2, (Object)gCFConst);
        String[] stringArray = GCFConst.parseText(string2, "<br>");
        this.lc.log(10000000, 1311145, (Object)GCFList.strArrayToGCFListStr(stringArray));
        if (gCFConst == null || stringArray == null) {
            this.lc.log(10000, 1311146);
            this.adapter.sendResult(SDSCallContainer.SYSTEM_TEXTDISPLAY.id, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            return;
        }
        int n = this.getHelpTitleValue(gCFConst.id);
        if (n == 6) {
            this.displayPosttrainingText(stringArray);
        } else if (n > -1 && n < 6) {
            this.displayHelpText(n, GCFContainer.HEADLINE.getString(string), stringArray);
        } else {
            this.lc.log(10000, 1311147, (long)n);
            this.adapter.sendResult(SDSCallContainer.SYSTEM_TEXTDISPLAY.id, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            return;
        }
        this.adapter.sendResult(SDSCallContainer.SYSTEM_TEXTDISPLAY.id, this.sdsCallNumber, GCFContainer.SDS_OK.id);
    }
    
    private int getHelpTitleValue(final int n) {
        this.lc.log(10000000, 1311148, n);
        if (n == GCFContainer.TEXT_TYPE_POSTTRAINING.id) {
            return 6;
        }
        if (n == GCFContainer.TEXT_TYPE_SDS_HELP.id) {
            return 0;
        }
        if (n == GCFContainer.TEXT_TYPE_ADB_HELP.id) {
            return 1;
        }
        if (n == GCFContainer.TEXT_TYPE_MEDIA_HELP.id) {
            return 2;
        }
        if (n == GCFContainer.TEXT_TYPE_NAVI_HELP.id) {
            return 3;
        }
        if (n == GCFContainer.TEXT_TYPE_PHONE_HELP.id) {
            return 4;
        }
        if (n == GCFContainer.TEXT_TYPE_TUNER_HELP.id) {
            return 5;
        }
        this.lc.log(10000, 1311149, n);
        return -1;
    }
    
    private void setColorScheme(final int n) {
        this.lc.log(10000000, 1311150, n);
        int value = 0;
        switch (n) {
            case 1:
            case 4: {
                this.lc.log(10000000, 1311151);
                value = 0;
                break;
            }
            case 3: {
                this.lc.log(10000000, 1311152);
                value = 1;
                break;
            }
            case 2:
            case 5: {
                this.lc.log(10000000, 1311153);
                value = 2;
                break;
            }
            default: {
                this.lc.log(10000000, "setColorScheme: Unhandled helpType %1, using color scheme from video context!", n);
                return;
            }
        }
        SysApp.getInstance().getModelBank().sdsColorSchemeChoice.setValue(value);
        this.lc.log(10000000, 1311155, value);
    }
    
    private void displayHelpText(final int n, final String text, final String[] array) {
        this.lc.log(10000000, 1311156, text, n);
        final SystemModelBank modelBank = SysApp.getInstance().getModelBank();
        modelBank.sdsHelpTitleChoice.setValue(n);
        modelBank.sdsHelpSubtitleLabel.setText(text);
        final int length = array.length;
        ListModelApp listModelApp = modelBank.sdsHelpList;
        if (text == null || text.equals("")) {
            listModelApp = modelBank.sdsHelpGenericList;
        }
        listModelApp.clear();
        final int maxRows = listModelApp.getMaxRows();
        if (maxRows < length) {
            listModelApp.setMaxRows(length);
        }
        this.lc.log(10000000, 1311157, maxRows, length);
        for (int i = 0; i < length; ++i) {
            listModelApp.addRow(new TextListCell(array[i]));
        }
        this.lc.log(10000000, 1311158);
        listModelApp.setSelected(-1);
        this.setColorScheme(n);
        this.showHelpPopup(text);
    }
    
    private void showHelpPopup(final String s) {
        final SettingsModelBank settingsModels = this.adapter.getSettingsModels();
        final ChoiceModelApp sdsHelpTypeChoice = settingsModels.sdsHelpTypeChoice;
        if (s == null || s.equals("")) {
            sdsHelpTypeChoice.setValue(1);
            this.lc.log(10000000, 1311159);
        }
        else {
            sdsHelpTypeChoice.setValue(0);
            this.lc.log(10000000, 1311160);
        }
        this.lc.log(10000000, 1311161);
        final ChoiceModelApp sdsHelpChangedChoice = settingsModels.sdsHelpChangedChoice;
        sdsHelpChangedChoice.setValue((sdsHelpChangedChoice.getValue() == 0) ? 1 : 0);
        if (this.adapter.getHelpActive()) {
            this.lc.log(10000000, 1311162);
            return;
        }
        this.lc.log(10000000, 1311163);
        this.adapter.setHelpActive(true);
        this.hmiService.showPopup(5);
    }
    
    private void displayPosttrainingText(final String[] array) {
        final String stringWithNewlines = toStringWithNewlines(array);
        if (!TemicSDSApplication.postTrainingCommand.equals(stringWithNewlines)) {
            TemicSDSApplication.postTrainingCommand = stringWithNewlines;
            ++TemicSDSApplication.postTrainingCaseNumber;
        }
        else {
            this.lc.log(10000000, 1311164);
        }
        final String string = " " + TemicSDSApplication.postTrainingCaseNumber + "/40";
        final SettingsModelBank settingsModels = this.adapter.getSettingsModels();
        settingsModels.sdsPosttrainingCommandNumberLabel.setText(string);
        settingsModels.sdsPosttrainingLabel.setText(TemicSDSApplication.postTrainingCommand);
        this.lc.log(10000000, 1311165, string, TemicSDSApplication.postTrainingCommand);
        settingsModels.sdsPosttrainingButton.fireEvent(0);
    }
    
    private static String toStringWithNewlines(final String[] array) {
        if (array == null) {
            return "";
        }
        final StringBuffer sb = new StringBuffer();
        final int n = array.length - 1;
        for (int i = 0; i < n; ++i) {
            sb.append(array[i]).append("\n");
        }
        sb.append(array[n]);
        return sb.toString();
    }
    
    private void processTextHighlight(final String s) {
        final int integer = GCFContainer.LINE_NUMBER.getInteger(s);
        final SystemModelBank modelBank = SysApp.getInstance().getModelBank();
        final String text = modelBank.sdsHelpSubtitleLabel.getText();
        this.lc.log(10000000, 1311166, text, integer);
        ListModelApp listModelApp = SysApp.getInstance().getModelBank().sdsHelpList;
        if (text == null || text.equals("")) {
            listModelApp = modelBank.sdsHelpGenericList;
        }
        final int length = listModelApp.getLength();
        boolean b = true;
        if (integer < 0 || integer > length) {
            this.lc.log(10000, 1311167, integer, length);
            b = false;
        }
        else {
            listModelApp.setSelected(integer - 1);
        }
        this.adapter.sendResult(SDSCallContainer.SYSTEM_TEXTHIGHLIGHT.id, this.sdsCallNumber, b ? GCFContainer.SDS_OK.id : GCFContainer.SDS_ERROR.id);
    }
    
    private void processVariantGet() {
        GCFConst gcfConst = GCFContainer.SYSTEM_VARIANT_HIGH;
        if (SysConst.getSysConst(28) == 2) {
            gcfConst = GCFContainer.SYSTEM_VARIANT_BASIC;
        }
        final StringBuffer sb = new StringBuffer();
        GCFContainer.SYSTEM_VARIANT_GET_RESULT.appendObject(sb, GCFContainer.SYSTEM_RESULT_OK);
        GCFContainer.SYSTEM_VARIANT.appendObject(sb, gcfConst);
        this.adapter.sendResult(SDSCallContainer.SYSTEM_VARIANTGET.id, this.sdsCallNumber, sb.toString());
    }
    
    private void processVEDataGet() {
        final StringBuffer sb = new StringBuffer();
        GCFContainer.SYSTEM_VE_DATA_GET_RESULT.appendObject(sb, GCFContainer.SYSTEM_RESULT_OK);
        GCFContainer.VE_CATEGORY.appendObject(sb, GCFContainer.VE_CATEGORY_TUNER);
        GCFContainer.VE_ID.appendObject(sb, new Integer(-1));
        this.adapter.sendResult(SDSCallContainer.SYSTEM_VEDATAGET.id, this.sdsCallNumber, sb.toString());
    }
    
    private String buildVideoContextResult() {
        final int currentPopupID = this.getCurrentPopupID();
        final StringBuffer sb = new StringBuffer();
        if (currentPopupID == -1) {
            this.lc.log(10000000, 1311168);
            GCFContainer.SYSTEM_VIDEO_APPLICATION.appendObject(sb, GCFConst.getGCFConst(SDSDispatcher.getInstance().retrieveVideoContext().id));
        }
        else {
            this.lc.log(10000000, 1311169, currentPopupID);
            GCFContainer.SYSTEM_VIDEO_APPLICATION.appendObject(sb, GCFConst.getGCFConst(GCFContainer.SYSTEM_VIDEO_DEFAULT.id));
        }
        return sb.toString();
    }
    
    private void processVideoGet() {
        final StringBuffer sb = new StringBuffer();
        GCFContainer.SYSTEM_VIDEO_GET_RESULT.appendObject(sb, GCFContainer.SYSTEM_RESULT_OK);
        sb.append(this.buildVideoContextResult());
        this.adapter.sendResult(SDSCallContainer.SYSTEM_VIDEOGET.id, this.sdsCallNumber, sb.toString());
    }
    
    private void processVideoSet(final String s) {
        GCFConst gcfConst = GCFContainer.SYSTEM_RESULT_OK;
        final GCFConst value = GCFContainer.SYSTEM_VIDEO_APPLICATION.getValue(s);
        this.lc.log(10000000, 1311170, value);
        final int id = value.id;
        final SettingsModelBank settingsModels = this.adapter.getSettingsModels();
        final ChoiceModelApp sdsPosttrainingSuccessfulChoice = settingsModels.sdsPosttrainingSuccessfulChoice;
        if (id == GCFContainer.SYSTEM_VIDEO_POSTTRAINING_ACTION.id) {
            this.postTrainingActive = true;
            this.lc.log(10000000, 1311171);
        }
        else if (id == GCFContainer.SYSTEM_VIDEO_POSTTRAINING_FAILED.id) {
            if (!this.postTrainingActive) {
                this.lc.log(100000, 1311172);
                gcfConst = GCFContainer.SYSTEM_RESULT_ERROR;
            }
            else {
                this.postTrainingActive = false;
                sdsPosttrainingSuccessfulChoice.setValue(1);
                sdsPosttrainingSuccessfulChoice.setStatus(1);
                settingsModels.sdsPosttrainingRecordedChoice.setValue(0);
                this.lc.log(10000000, 1311173);
            }
        }
        else if (id == GCFContainer.SYSTEM_VIDEO_POSTTRAINING_SUCCESSFUL.id) {
            this.postTrainingActive = false;
            sdsPosttrainingSuccessfulChoice.setValue(0);
            sdsPosttrainingSuccessfulChoice.setStatus(1);
            settingsModels.sdsPosttrainingRecordedChoice.setValue(1);
            this.lc.log(10000000, 1311174);
        }
        else {
            gcfConst = GCFContainer.SYSTEM_RESULT_ERROR;
            this.lc.log(10000, 1311175, id);
        }
        this.adapter.sendResult(SDSCallContainer.SYSTEM_VIDEOSET.id, this.sdsCallNumber, this.sdsVideoSetResult(gcfConst));
    }
    
    private String sdsVideoSetResult(final GCFConst gcfConst) {
        final StringBuffer sb = new StringBuffer();
        GCFContainer.SYSTEM_VIDEO_SET_RESULT.appendObject(sb, gcfConst);
        this.lc.log(10000000, 1311176);
        return sb.toString();
    }
    
    static void resetPostTrainingData() {
        TemicSDSApplication.postTrainingCaseNumber = 0;
        TemicSDSApplication.postTrainingCommand = "";
    }
    
    private int getCurrentPopupID() {
        int currentPopup = this.hmiService.getCurrentPopup();
        if (currentPopup == 40006 || currentPopup == 40004 || currentPopup == 5 || currentPopup == 4 || currentPopup == 70001 || currentPopup == 70003) {
            this.lc.log(10000000, 1311177, currentPopup);
            currentPopup = -1;
        }
        return currentPopup;
    }
    
    static {
        generalSDSCommands = new int[] { SDSCallContainer.SYSTEM_APPSET.id, SDSCallContainer.SYSTEM_AUDIOGET.id, SDSCallContainer.SYSTEM_DEVICESGET.id, SDSCallContainer.SYSTEM_LANGUAGEGET.id, SDSCallContainer.SYSTEM_LISTHIDE.id, SDSCallContainer.SYSTEM_LISTLINEGET.id, SDSCallContainer.SYSTEM_LISTLINESET.id, SDSCallContainer.SYSTEM_LISTPAGESET.id, SDSCallContainer.SYSTEM_SESSIONEND.id, SDSCallContainer.SYSTEM_SESSIONSTART.id, SDSCallContainer.SYSTEM_SESSIONSTARTEXTENDED.id, SDSCallContainer.SYSTEM_SESSIONWAIT.id, SDSCallContainer.SYSTEM_SETTINGSGET.id, SDSCallContainer.SYSTEM_STATESET.id, SDSCallContainer.SYSTEM_TEXTCLEAR.id, SDSCallContainer.SYSTEM_TEXTDISPLAY.id, SDSCallContainer.SYSTEM_TEXTHIGHLIGHT.id, SDSCallContainer.SYSTEM_VARIANTGET.id, SDSCallContainer.SYSTEM_VEDATAGET.id, SDSCallContainer.SYSTEM_VIDEOGET.id, SDSCallContainer.SYSTEM_VIDEOSET.id };
        TemicSDSApplication.postTrainingCaseNumber = 0;
        TemicSDSApplication.postTrainingCommand = "";
    }
}
