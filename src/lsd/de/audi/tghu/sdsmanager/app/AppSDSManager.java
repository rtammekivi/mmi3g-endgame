// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.sdsmanager.app;

import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.model.AbstractModelBank;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.sds.SDSApplication;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.timer.Timer;
import de.audi.tghu.lang.LanguageManager;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.timer.TimerListener;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.HMIApplication;

final class AppSDSManager implements HMIApplication, ButtonListener, TimerListener, I18NTarget
{
    private static SystemModelBank sysModels;
    static final int STATUS_NONE = 0;
    static final int STATUS_WAITING = 1;
    static final int STATUS_RECOG = 2;
    static final int STATUS_PAUSED = 3;
    static final int STATUS_PROMPTING = 4;
    static final int STATUS_NOT_AVAILABLE = 5;
    static final int STATUS_HELP_POPUP = 6;
    static final int STATUS_HELP_POPUP_FULLWORD = 7;
    private static final int LANGUAGE_ENABLED = 0;
    private static final int LANGUAGE_DISABLED = 1;
    private static AppSDSManager instance;
    private LogChannel lc;
    private SDSModelBank sdsModelBank;
    private HMIService hmiService;
    private boolean dialogActiveState;
    private boolean waitForActiveState;
    private boolean sssPaused;
    private LanguageManager languageManager;
    private String language;
    private String languageName;
    private String[] languages;
    private boolean languageLoading;
    private Timer pttTimer;
    static final int PTT_TIMEOUT = 1000;
    private Timer helpPopupTimer;
    static final int HELP_POPUP_TIMEOUT = 3000;
    private Timer helpPopupFullwordTimer;
    static final int HELP_POPUP_FULLWORD_TIMEOUT = 3000;
    private boolean fullwordActive;
    private Timer statusBarTimer;
    static final int STATUS_BAR_TIMEOUT = 3000;
    private boolean adbLoading;
    private boolean mpLoading;
    
    static AppSDSManager getInstance() {
        return AppSDSManager.instance;
    }
    
    AppSDSManager(final HMIService hmiService, final LanguageManager languageManager, final LogChannel lc) {
        this.sssPaused = false;
        this.languageLoading = false;
        this.fullwordActive = false;
        this.adbLoading = false;
        this.mpLoading = false;
        this.lc = lc;
        this.lc.log(10000000, 1310734);
        this.hmiService = hmiService;
        AppSDSManager.instance = this;
        this.sdsModelBank = new SDSModelBank();
        this.resetSessionFlags();
        this.language = languageManager.getSDSLanguage();
        this.languageManager = languageManager;
        this.lc.log(10000000, "AppSDSManager#AppSDSManager: language=%1!", this.language);
        this.pttTimer = new Timer("AppSDSManagerPTTTimer", 5, this.lc, this, 1000L, true);
        this.helpPopupTimer = new Timer("AppSDSManagerHelpPopupTimer", 5, this.lc, this, 3000L, true);
        this.helpPopupFullwordTimer = new Timer("AppSDSManagerHelpPopupFullwordTimer", 5, this.lc, this, 3000L, true);
        this.statusBarTimer = new Timer("AppSDSManagerStatusBarTimer", 5, this.lc, this, 3000L, true);
        this.lc.log(10000000, 1310735);
    }
    
    void stop() {
        AppSDSManager.instance = null;
        this.hmiService = null;
        this.lc = null;
        this.sdsModelBank = null;
    }
    
    void resetSessionFlags() {
        this.lc.log(10000000, 1310736);
        this.setDialogActiveState(false);
        this.setWaitForActiveState(false);
    }
    
    boolean changeActiveApplication(final GCFConst gcfConst) {
        final int id = gcfConst.id;
        this.lc.log(10000000, 1310738, gcfConst);
        if (id == GCFContainer.SYSTEM_VIDEO_ADDB.id) {
            if (SysConst.getSysConst(34) == 1) {
                this.hmiService.fireSMEvent(0, 207);
            } else {
                this.lc.log(10000000, 1310739);
                return false;
            }
        }
        else if (id == GCFContainer.SYSTEM_VIDEO_MEDIA.id) {
            if (SysConst.getSysConst(22) != 0) {
                this.hmiService.fireSMEvent(0, 202);
            } else {
                this.lc.log(10000000, 1310740);
                return false;
            }
        }
        else if (id == GCFContainer.SYSTEM_VIDEO_NAVI.id) {
            if (SysConst.getSysConst(23) == 1) {
                this.hmiService.fireSMEvent(0, 204);
            } else {
                this.lc.log(10000000, 1310741);
                return false;
            }
        }
        else if (id == GCFContainer.SYSTEM_VIDEO_PHONE.id) {
            if (SysConst.getSysConst(24) == 1) {
                this.hmiService.fireSMEvent(0, 203);
            } else {
                this.lc.log(10000000, 1310742);
                return false;
            }
        }
        else if (id == GCFContainer.SYSTEM_VIDEO_TUNER.id) {
            if (SysConst.getSysConst(25) != 0) {
                this.hmiService.fireSMEvent(0, 201);
            } else {
                this.lc.log(10000000, 1310743);
                return false;
            }
        }
        else {
            this.lc.log(10000, 1310744, gcfConst);
            return false;
        }
        return true;
    }
    
    void abortSDSSession(final boolean b) {
        this.lc.log(10000000, 1310745, b);
        if (!this.dialogActiveState && !this.sssPaused) {
            this.lc.log(100000, 1310746);
            return;
        }
        if (this.sssPaused) {
            this.notifySessionEnded();
        }
        SDSAdapter.getInstance().abortSession(b);
    }
    
    void abortSDSSession() {
        this.abortSDSSession(false);
    }
    
    synchronized boolean startSession() {
        this.lc.log(10000000, 1310747);
        this.broadcastSessionStarted();
        if (!this.waitForActiveState) {
            this.lc.log(100000, 1310748, this.dialogActiveState ? "but" : "no");
            return this.dialogActiveState;
        }
        this.setDialogActiveState(true);
        this.setWaitForActiveState(false);
        this.lc.log(10000000, 1310749);
        this.hmiService.fireSMEvent(0, 1013);
        this.lc.log(10000000, 1310750);
        return true;
    }
    
    private void broadcastSessionStarted() {
        this.lc.log(10000000, "broadcastSessionStarted: called");
        final SDSApplication[] registeredApplications = SDSDispatcher.getInstance().getRegisteredApplications();
        if (registeredApplications == null) {
            this.lc.log(10000, "broadcastSessionStarted: No applications found!");
            return;
        }
        for (int length = registeredApplications.length, i = 0; i < length; ++i) {
            this.lc.log(10000000, "broadcastSessionStarted: Notifying application %1!", registeredApplications[i]);
            registeredApplications[i].pttTyped();
        }
    }
    
    synchronized boolean endSession(final boolean b) {
        this.lc.log(10000000, 1310751, b);
        this.resetSessionFlags();
        if (!this.sssPaused) {
            final ChoiceModelApp sdsStatusChoice = AppSDSManager.sysModels.sdsStatusChoice;
            final int value = sdsStatusChoice.getValue();
            if (value != 0) {
                this.lc.log(10000000, 1310752, value, 0L);
                sdsStatusChoice.setValue(0);
                this.lc.log(10000000, 1310753, sdsStatusChoice.getValue());
            }
            this.lc.log(10000000, 1310754);
            this.hmiService.fireSMEvent(0, 1014);
            this.notifySessionEnded();
        }
        if (!b) {
            this.lc.log(10000000, 1310755);
            return true;
        }
        this.lc.log(10000000, 1310756);
        final SDSAudioHandler instance = SDSAudioHandler.getInstance();
        instance.releaseSDSAudioConnection();
        return instance.waitForAudio(false);
    }
    
    private void notifySessionEnded() {
        final SDSApplication[] registeredApplications = SDSDispatcher.getInstance().getRegisteredApplications();
        if (registeredApplications != null) {
            for (int length = registeredApplications.length, i = 0; i < length; ++i) {
                this.lc.log(10000000, 1310757, registeredApplications[i]);
                registeredApplications[i].sessionEnded();
            }
        }
    }
    
    public int getId() {
        return 14;
    }
    
    public HMIModel getModel(final int n) {
        this.lc.log(10000000, 1310758, n);
        return this.sdsModelBank.getModel(n);
    }
    
    public HMIModel[] getModels() {
        this.lc.log(10000000, 1310759);
        return this.sdsModelBank.getModels();
    }
    
    public ButtonModelGUI getVirtualButton(final int n) {
        this.lc.log(10000000, 1310760, n);
        return null;
    }
    
    public ButtonModelGUI[] getVirtualButtons() {
        this.lc.log(10000000, 1310761);
        return null;
    }
    
    public void popupVisible(final int n) {
        this.lc.log(10000000, 1310762, n);
    }
    
    public void popupHidden(final int n) {
        this.lc.log(10000000, 1310763, n);
    }
    
    public void popupRemoved(final int n) {
        this.lc.log(10000000, 1310764, n);
    }
    
    public void screenVisible(final int n) {
        this.lc.log(10000000, 1310765, n);
    }
    
    public void screenHidden(final int n) {
        this.lc.log(10000000, 1310766, n);
    }
    
    public void keyTyped(final int n) {
        this.lc.log(10000000, 1310767, n);
    }
    
    public void keyPressed(final int n) {
        this.lc.log(10000000, 1310768, n);
        if (this.pttTimer.isRunning()) {
            this.lc.log(10000000, 1310769);
            return;
        }
        if (this.showTempPTTPopup()) {
            this.lc.log(100000, "AppSDSManager#keyPressed: TEMP_PTT popup shown!");
            return;
        }
        if (!this.checkPTTConditions()) {
            this.lc.log(100000, "AppSDSManager#keyPressed: PTT conditions not OK!");
            return;
        }
        switch (n) {
            case 140001: {
                this.lc.log(10000000, 1310770);
                this.pttTimer.start();
                break;
            }
            case 140002: {
                this.lc.log(10000000, 1310771);
                this.abortSDSSession();
                break;
            }
            case 140003: {
                this.lc.log(10000000, 1310772);
                this.abortSDSSession();
                break;
            }
            default: {
                this.lc.log(10000, 1310773, n);
                break;
            }
        }
    }
    
    private boolean showTempPTTPopup() {
        if (!SDSAdapter.getInstance().isSDSWaitingForLanguage()) {
            this.lc.log(10000000, "showTempPTTPopup: SDS NOT waiting for language, NOT showing TEMP_PTT popup!");
            return false;
        }
        this.setStatusBar(1, "SDS waiting for language");
        this.lc.log(10000000, "showTempPTTPopup: Showing TEMP_PTT popup and initializing jump mediator!");
        AppSDSManager.sysModels.settingsLangInfoDirectJumpChoice.setValue(0);
        this.hmiService.showPopup(18);
        return true;
    }
    
    public void keyReleased(final int n) {
        this.lc.log(10000000, 1310774, n);
        switch (n) {
            case 140001:
            case 140002: {
                if (this.pttTimer.isRunning()) {
                    this.lc.log(10000000, 1310775, 1000L);
                    this.pttTimer.cancel();
                    this.handleSinglePTT();
                    break;
                }
                break;
            }
            case 140003: {
                this.lc.log(10000000, 1310776);
                break;
            }
            default: {
                this.lc.log(10000, 1310777, n);
                break;
            }
        }
    }
    
    private boolean checkPTTConditions() {
        this.lc.log(10000000, 1310778);
        final SDSAdapter instance = SDSAdapter.getInstance();
        if (!this.isSDSAvailable()) {
            this.setStatusBar(5, "SDS not available");
            return false;
        }
        if (this.isPTTBlocked()) {
            this.lc.log(10000000, 1310780);
            return false;
        }
        if (this.isADBLoading() || this.isMPLoading()) {
            this.setStatusBar(1, "ADB or MP loading");
            return false;
        }
        if (this.isLanguageLoading()) {
            this.setStatusBar(1, "SDS language loading");
            return false;
        }
        if (instance.isRegisteringSDSCalls()) {
            this.setStatusBar(1, "Registering SDS calls");
            return false;
        }
        if (!instance.isSDSReady()) {
            this.setStatusBar(1, "SDS not ready");
            return false;
        }
        if (instance.isSDSEnding()) {
            this.lc.log(10000000, 1310782);
            return false;
        }
        this.lc.log(10000000, 1310783);
        return true;
    }
    
    private void setStatusBar(final int value, final String s) {
        final ChoiceModelApp sdsStatusChoice = AppSDSManager.sysModels.sdsStatusChoice;
        sdsStatusChoice.setValue(value);
        this.lc.log(10000000, "setStatusBar: %1, sdsStatusChoice.value=%2, SDS status bar set!", s, sdsStatusChoice.getValue());
        if (!this.statusBarTimer.isRunning()) {
            this.statusBarTimer.start();
        }
    }
    
    boolean isPTTBlocked() {
        final SDSApplication[] registeredApplications = SDSDispatcher.getInstance().getRegisteredApplications();
        if (registeredApplications == null) {
            this.lc.log(10000000, 1310785);
            return false;
        }
        for (int length = registeredApplications.length, i = 0; i < length; ++i) {
            final SDSApplication sdsApplication = registeredApplications[i];
            this.lc.log(10000000, 1310786, sdsApplication);
            if (sdsApplication.isPTTBlocked()) {
                this.lc.log(10000000, 1310787, sdsApplication);
                return true;
            }
        }
        return false;
    }
    
    private void handleSinglePTT() {
        final SDSAdapter instance = SDSAdapter.getInstance();
        if (this.dialogActiveState) {
            this.lc.log(10000000, 1310790);
            instance.sendPTTChoice();
        }
        else if (this.sssPaused) {
            this.lc.log(10000000, 1310791);
            instance.sendPTTChoice();
        }
        else if (this.waitForActiveState) {
            this.removeCurrentPopup();
            this.lc.log(100000, 1310792);
            instance.startSession();
        }
        else if (!this.waitForActiveState && !this.dialogActiveState) {
            this.removeCurrentPopup();
            this.waitForActiveState = true;
            this.lc.log(10000000, 1310793);
            instance.startSession();
        }
    }
    
    boolean isSDSAvailable() {
        final int sysConst = SysConst.getSysConst(33);
        switch (sysConst) {
            case 0: {
                return false;
            }
            case 1: {
                return true;
            }
            default: {
                this.lc.log(10000, 1310794, sysConst);
                return true;
            }
        }
    }
    
    void triggerSDSPause(final boolean sssPaused) {
        this.lc.log(10000000, 1310795, sssPaused);
        final ChoiceModelApp sdsStatusChoice = AppSDSManager.sysModels.sdsStatusChoice;
        this.sssPaused = sssPaused;
        if (sssPaused) {
            sdsStatusChoice.setValue(3);
            this.lc.log(10000000, 1310796, sdsStatusChoice.getValue());
        }
        else {
            this.lc.log(10000000, 1310797, sdsStatusChoice.getValue());
        }
    }
    
    public void fireTimer(final Timer timer) {
        final ChoiceModelApp sdsStatusChoice = AppSDSManager.sysModels.sdsStatusChoice;
        if (timer == this.pttTimer) {
            this.lc.log(10000000, 1310798);
            this.abortSDSSession();
        }
        else if (timer == this.helpPopupTimer) {
            this.lc.log(10000000, 1310799, sdsStatusChoice.getValue());
        }
        else if (timer == this.helpPopupFullwordTimer) {
            this.lc.log(10000000, 1310800, sdsStatusChoice.getValue());
        }
        else if (timer == this.statusBarTimer) {
            final int value = sdsStatusChoice.getValue();
            if (value == 1 || value == 5) {
                sdsStatusChoice.setValue(0);
            }
            this.lc.log(10000000, "AppSDSManager#fireTimer: SDS status bar timeout expired, sdsStatusChoice.value was %1, sdsStatusChoice.value=%2!", value, sdsStatusChoice.getValue());
        }
        else {
            this.lc.log(10000, 1310802, timer);
        }
    }
    
    public void cancelTimer(final Timer timer) {
        this.lc.log(10000000, 1310803, timer);
    }
    
    public void setLanguage(final int n) {
        this.lc.log(10000000, 1310804, n);
        this.language = I18NTarget.LANGUAGES[n].getCode();
        this.lc.log(10000000, "setLanguage: language=%1, languages=%2!", this.language, this.languages);
        this.languageName = I18NTarget.LANGUAGES[n].getName();
        this.setSDSLanguageModels();
        final SDSAdapter instance = SDSAdapter.getInstance();
        instance.sendSDSEvent(GCFContainer.LANGUAGE_CHANGE.id);
        instance.setLanguage(this.language);
    }
    
    public String getLanguage() {
        final String sdsLanguage = this.languageManager.getSDSLanguage();
        this.lc.log(10000000, "getLanguage: language=%1, languages=%2, sdsLanguage=%3!", this.language, this.languages, sdsLanguage);
        this.language = sdsLanguage;
        this.setSDSLanguageModels();
        return this.language;
    }
    
    void setLanguages(final String[] languages) {
        this.lc.log(10000000, 1310831, languages);
        this.languages = languages;
    }
    
    private void setSDSLanguageModels() {
        this.lc.log(10000000, "setSDSLanguageModels: called");
        final LabelModelApp sdsPttCurrentLanguageLabel = AppSDSManager.sysModels.sdsPttCurrentLanguageLabel;
        sdsPttCurrentLanguageLabel.setText(this.languageName);
        this.lc.log(10000000, "setSDSLanguageModels: sdsPttCurrentLanguageLabel.text=%1!", sdsPttCurrentLanguageLabel.getText());
        final ChoiceModelApp sdsDisabledForLanguageChoice = AppSDSManager.sysModels.sdsDisabledForLanguageChoice;
        this.lc.log(10000000, "setSDSLanguageModels: languages=%1, language=%2!", this.languages, this.language);
        if (!isSupported(this.language, this.languages)) {
            this.lc.log(10000000, "setSDSLanguageModels: Language %1 not supported, disabling SDS menu items!", this.language);
            sdsDisabledForLanguageChoice.setValue(1);
            this.lc.log(10000000, "setLanguage: sdsDisabledForLanguageChoice.value=%1!", sdsDisabledForLanguageChoice.getValue());
        }
        else {
            this.lc.log(10000000, "setSDSLanguageModels: Language %1 supported, enabling SDS menu items!", this.language);
            sdsDisabledForLanguageChoice.setValue(0);
            this.lc.log(10000000, "setSDSLanguageModels: sdsDisabledForLanguageChoice.value=%1!", sdsDisabledForLanguageChoice.getValue());
        }
    }
    
    static boolean isSupported(final String s, final String[] array) {
        if (array == null) {
            return false;
        }
        for (int length = array.length, i = 0; i < length; ++i) {
            if (s.equalsIgnoreCase(array[i])) {
                return true;
            }
        }
        return false;
    }
    
    boolean getDialogActiveState() {
        return this.dialogActiveState;
    }
    
    void setDialogActiveState(final boolean dialogActiveState) {
        this.lc.log(10000000, 1310810, dialogActiveState);
        this.dialogActiveState = dialogActiveState;
    }
    
    boolean setRecognition(final boolean b) {
        return b ? this.setRecognitionActive() : this.setRecognitionInactive();
    }
    
    private boolean setRecognitionActive() {
        final ChoiceModelApp sdsStatusChoice = AppSDSManager.sysModels.sdsStatusChoice;
        sdsStatusChoice.setValue(2);
        this.lc.log(10000000, 1310811, sdsStatusChoice.getValue());
        if (this.fullwordActive) {
            if (!this.helpPopupFullwordTimer.isRunning()) {
                this.helpPopupFullwordTimer.start();
            }
            this.lc.log(10000000, 1310812);
        }
        else {
            if (!this.helpPopupTimer.isRunning()) {
                this.helpPopupTimer.start();
            }
            this.lc.log(10000000, 1310813);
        }
        return true;
    }
    
    private boolean setRecognitionInactive() {
        final ChoiceModelApp sdsStatusChoice = AppSDSManager.sysModels.sdsStatusChoice;
        if (sdsStatusChoice.getValue() != 0) {
            sdsStatusChoice.setValue(4);
            this.lc.log(10000000, 1310814, sdsStatusChoice.getValue());
        }
        if (this.fullwordActive) {
            this.fullwordActive = false;
            if (this.helpPopupFullwordTimer.isRunning()) {
                this.helpPopupFullwordTimer.cancel();
            }
            this.lc.log(10000000, 1310815);
        }
        else {
            if (this.helpPopupTimer.isRunning()) {
                this.helpPopupTimer.cancel();
            }
            this.lc.log(10000000, 1310816);
        }
        return true;
    }
    
    void retrieveRecognizerMode(final int n, final String s) {
        this.lc.log(10000000, 1310817, s, n);
        if (n != SDSCallContainer.NAVI_FILEINFO.id) {
            this.lc.log(10000000, 1310818, n);
            this.fullwordActive = false;
            return;
        }
        final int id = GCFContainer.INPUT_MODE.getValue(s).id;
        this.lc.log(10000000, 1310819, id);
        if (id == GCFContainer.FULL_WORD.id) {
            this.lc.log(10000000, 1310820);
            this.fullwordActive = true;
        }
        else {
            this.lc.log(10000000, 1310821);
            this.fullwordActive = false;
        }
    }
    
    static boolean isAsiaVariant() {
        final int sysConst = SysConst.getSysConst(29);
        return sysConst == 2 || sysConst == 3 || sysConst == 4;
    }
    
    void removeSDSPopups() {
        this.removeADBPopups();
        this.lc.log(10000000, 1310824);
        this.hmiService.removePopup(40004);
        this.lc.log(10000000, 1310825);
        this.hmiService.removePopup(40006);
        this.lc.log(10000000, 1310826);
        this.hmiService.removePopup(4);
        this.lc.log(10000000, 1310827);
        this.hmiService.removePopup(5);
    }
    
    void removeADBPopups() {
        this.lc.log(10000000, "removeADBPopups: called");
        final int currentPopup = this.hmiService.getCurrentPopup();
        if (currentPopup == 70001) {
            this.lc.log(10000000, "removeADBPopups: Removing ADB popup and video context!");
            this.hmiService.removePopup(currentPopup);
            SDSAdapter.getInstance().removeVideoContext(36);
        }
        else if (currentPopup == 70003) {
            this.lc.log(10000000, "removeADBPopups: Removing ADB TEL main popup and video context!");
            this.hmiService.removePopup(currentPopup);
            SDSAdapter.getInstance().removeVideoContext(36);
        }
        else if (currentPopup == 70002) {
            this.lc.log(10000000, "removeADBMainPopups: Removing ADB NAV main popup and video context!");
            this.hmiService.removePopup(currentPopup);
            SDSAdapter.getInstance().removeVideoContext(0);
        }
    }
    
    void removeCurrentPopup() {
        this.lc.log(10000000, "removeCurrentPopup: called");
        final int currentPopup = this.hmiService.getCurrentPopup();
        if (currentPopup == -1) {
            this.lc.log(10000000, "removeCurrentPopup: No popup shown => NOP!");
            return;
        }
        if (!isWarningPopup(currentPopup)) {
            this.lc.log(10000000, "removeCurrentPopup: No warning popup shown => NOP!");
            return;
        }
        this.lc.log(10000000, "removeCurrentPopup: Removing popup with ID %1!", currentPopup);
        this.hmiService.removePopup(currentPopup);
    }
    
    private static boolean isWarningPopup(final int n) {
        return n == 16 || n == 20006;
    }
    
    boolean getWaitForActiveState() {
        return this.waitForActiveState;
    }
    
    void setWaitForActiveState(final boolean waitForActiveState) {
        this.lc.log(10000000, 1310830, waitForActiveState);
        this.waitForActiveState = waitForActiveState;
    }
    
    boolean isLanguageLoading() {
        return this.languageLoading;
    }
    
    void setLanguageLoading(final boolean languageLoading) {
        this.lc.log(10000000, "setLanguageLoading: value=%1", languageLoading);
        this.languageLoading = languageLoading;
    }
    
    boolean isADBLoading() {
        return this.adbLoading;
    }
    
    void setADBLoading(final boolean adbLoading) {
        this.adbLoading = adbLoading;
    }
    
    boolean isMPLoading() {
        return this.mpLoading;
    }
    
    void setMPLoading(final boolean mpLoading) {
        this.mpLoading = mpLoading;
    }
    
    boolean isSSSPaused() {
        return this.sssPaused;
    }
    
    static {
        AppSDSManager.sysModels = SysApp.getInstance().getModelBank();
    }
    
    class SDSModelBank extends AbstractModelBank
    {
        static final int PTT_BUTTON = 140001;
        static final int PTT_LONG_BUTTON = 140002;
        static final int PTT_DOUBLECLICK_BUTTON = 140003;
        ButtonModelApp pttButton;
        ButtonModelApp pttLongButton;
        ButtonModelApp pttDoubleClickButton;
        
        SDSModelBank() {
            super(14, 4, 3);
            this.pttButton = new ButtonModel(140001);
            this.pttLongButton = new ButtonModel(140002);
            this.pttDoubleClickButton = new ButtonModel(140003);
            this.pttButton.setButtonListener(AppSDSManager.this);
            this.pttLongButton.setButtonListener(AppSDSManager.this);
            this.pttDoubleClickButton.setButtonListener(AppSDSManager.this);
            super.models[1] = (HMIModel)this.pttButton;
            super.models[2] = (HMIModel)this.pttLongButton;
            super.models[3] = (HMIModel)this.pttDoubleClickButton;
        }
        
        HMIModel[] getModels() {
            return super.models;
        }
    }
}
