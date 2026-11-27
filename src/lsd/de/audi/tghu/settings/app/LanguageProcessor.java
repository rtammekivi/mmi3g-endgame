// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.settings.app;

import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.base.Framework;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.i18n.I18NTarget;
import de.audi.tghu.lang.LanguageManager;
import de.audi.atip.timer.Timer;
import org.dsi.ifc.tts.DSITTS;
import org.dsi.ifc.sss.DSISSS;
import org.dsi.ifc.navigation.DSINavigation;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.TimerListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.settings.app.Activator;
import de.audi.tghu.settings.app.AppSettings;
import de.audi.tghu.settings.app.AsiaNaviListener;
import de.audi.tghu.settings.app.NaviListener;
import de.audi.tghu.settings.app.SDSListener;
import de.audi.tghu.settings.app.TTSListener;
import de.audi.atip.sysapp.SystemModelBank;

public class LanguageProcessor implements ButtonListener, ListListener, TimerListener
{
    private static final long EVOLUTION_LANG_CHANGE_TIME = 60000L;
    private static final int[] ADDR_VISIBLE_LANGUAGES;
    private static final int NEITHER_NAVI_NOR_SDS_PRESENT = 0;
    private static final int NAVI_AND_SDS_PRESENT = 1;
    private static final int ONLY_NAVI_PRESENT = 2;
    private static final int ONLY_SDS_PRESENT = 3;
    private static final int MAX_COLS_LANGUAGE_LIST = 3;
    private static LanguageProcessor instance;
    AppSettings appSettings;
    LogChannel logMain;
    LogChannel logDSI;
    DSINavigation dsiNavi;
    NaviListener naviListener;
    AsiaNaviListener asiaNaviListener;
    DSISSS dsiSDS;
    SDSListener sdsListener;
    DSITTS dsiTTS;
    TTSListener ttsListener;
    boolean naviPresent;
    boolean sdsPresent;
    String[] availableNaviLanguages;
    String currentNaviLanguage;
    String[] availableSDSLanguages;
    String currentSDSLanguage;
    String[] availableTTSLanguages;
    String currentTTSLanguage;
    String systemLanguageCode;
    String naviSDSLanguageCode;
    String naviTTSLanguageCode;
    String[] languageCodes;
    protected Timer localeChangeTimer;
    protected String localeChangeTimerName;
    int newLocaleModelIndex;
    int newLanguageIndex;
    LanguageManager languageManager;
    boolean basicSystem;
    int basicVariant;
    private int settingsLangSDSNaviAvailableSavedValue;
    private boolean fireSecondLanguageEvent;
    
    public LanguageProcessor(final AppSettings appSettings, final LogChannel logMain, final LogChannel logDSI) {
        this.languageCodes = new String[] { I18NTarget.LANGUAGES[0].getCode(), I18NTarget.LANGUAGES[1].getCode(), I18NTarget.LANGUAGES[2].getCode(), I18NTarget.LANGUAGES[3].getCode(), I18NTarget.LANGUAGES[4].getCode(), I18NTarget.LANGUAGES[5].getCode(), I18NTarget.LANGUAGES[6].getCode(), I18NTarget.LANGUAGES[7].getCode() };
        this.localeChangeTimerName = "localeChangeTimerName";
        this.newLocaleModelIndex = -1;
        this.basicVariant = -1;
        LanguageProcessor.instance = this;
        this.appSettings = appSettings;
        this.logMain = logMain;
        this.logDSI = logDSI;
        if (SysConst.getSysConst(28) == 2) {
            this.basicSystem = true;
            this.basicVariant = SysConst.getSysConst(52);
        }
        this.naviListener = new NaviListener(this);
        this.asiaNaviListener = new AsiaNaviListener(this, logMain);
        this.sdsListener = new SDSListener(this);
        this.ttsListener = new TTSListener(this);
        appSettings.modelPool.languageList.setMaxColumns(3);
        appSettings.modelPool.languageList.setMaxRows(15);
        this.languageManager = Framework.getLanguageManager();
        this.systemLanguageCode = this.languageManager.getHMILanguage();
        this.naviSDSLanguageCode = this.languageManager.getSDSLanguage();
        this.naviTTSLanguageCode = this.languageManager.getTTSLanguage();
        this.languageCodes = Framework.getLanguageManager().getAvailableLanguages();
        if (this.languageCodes == null) {
            this.setDefaultLanguageCodes();
        }
        logMain.log(1000000, 720897);
        for (int i = 0; i < this.languageCodes.length; ++i) {
            logMain.log(1000000, 720898, this.languageCodes[i]);
        }
        appSettings.modelPool.settingsLangLoadedChoice.setValue(1);
        appSettings.modelPool.settingsLangStatusChoice.setValue(1);
        appSettings.modelPool.settingsLangStatusChoice.setStatus(1);
        this.sdsPresent = (SysConst.getSysConst(33) == 1);
        this.naviPresent = (SysConst.getSysConst(23) == 1);
        if (this.sdsPresent && this.naviPresent) {
            appSettings.modelPool.settingsLangSDSNaviAvailableChoice.setValue(1);
        }
        else if (this.naviPresent) {
            appSettings.modelPool.settingsLangSDSNaviAvailableChoice.setValue(2);
        }
        else if (this.sdsPresent) {
            appSettings.modelPool.settingsLangSDSNaviAvailableChoice.setValue(3);
        }
        else {
            appSettings.modelPool.settingsLangSDSNaviAvailableChoice.setValue(0);
        }
        this.settingsLangSDSNaviAvailableSavedValue = appSettings.modelPool.settingsLangSDSNaviAvailableChoice.getValue();
        if (this.languageManager.getPopupFlag() == 1 && !Framework.getStartupManager().isDownloadActive()) {
            final HMIService hmiService = Activator.hmiService;
            if (hmiService != null) {
                hmiService.showPopup(12);
            }
        }
    }
    
    public static void langFailureLeft() {
        Framework.getLanguageManager().finishLangChangeDownload();
    }
    
    public static void startLangChangeFromPopup() {
        LanguageProcessor languageProcessor = LanguageProcessor.getInstance();
        if (languageProcessor != null) {
            languageProcessor.logMain.log(10000000, 720899);
            ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getSysApp().getModel(298));
            choiceModelApp.setValue(1);
            languageProcessor.appSettings.modelPool.settingsLangStatusChoice.setValue(0);
            languageProcessor.appSettings.modelPool.settingsLangStatusChoice.setStatus(2);
            if (languageProcessor.basicSystem) {
                int n;
                languageProcessor.logMain.log(10000000, 720900);
                n = languageProcessor.getLocaleIndexInI18NTargetLanguages(languageProcessor.systemLanguageCode);
                languageProcessor.newLanguageIndex = n;
            } else {
                languageProcessor.logMain.log(10000000, 720901);
            }
        } else {
            System.err.println("LanguageProcessor.AP.startLangChangeFromPopup: no LanguageProcessor!!!");
        }
    }
    
    public static void settingsIncludesLeft() {
        SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(0);
    }
    
    public static LanguageProcessor getInstance() {
        return LanguageProcessor.instance;
    }
    
    public static void settingsLangBasicCdExit() {
        final LanguageProcessor instance = getInstance();
        if (instance != null) {
            instance.abortLanguageChanging();
        }
    }
    
    void processMessagelanguageChanged() {
        this.logMain.log(1000000, 720902);
        for (int i = 0; i < this.languageCodes.length; ++i) {
            if (this.languageCodes[i].equals(this.systemLanguageCode) && !this.isLanguageCompletelyChanged()) {
                ((IntegerListCell)this.appSettings.modelPool.languageList.getCell(i, 1)).setValue(1);
            }
            else {
                ((IntegerListCell)this.appSettings.modelPool.languageList.getCell(i, 1)).setValue(0);
            }
        }
    }
    
    private void setDefaultLanguageCodes() {
        int n = SysConst.getSysConst(29);
        switch (n) {
            case 0: {
                this.languageCodes = new String[]{I18NTarget.LANGUAGES[0].getCode(), I18NTarget.LANGUAGES[1].getCode(), I18NTarget.LANGUAGES[2].getCode(), I18NTarget.LANGUAGES[3].getCode(), I18NTarget.LANGUAGES[4].getCode(), I18NTarget.LANGUAGES[5].getCode(), I18NTarget.LANGUAGES[6].getCode(), I18NTarget.LANGUAGES[7].getCode(), I18NTarget.LANGUAGES[8].getCode()};
                break;
            }
            case 1: {
                this.languageCodes = new String[]{I18NTarget.LANGUAGES[9].getCode(), I18NTarget.LANGUAGES[10].getCode(), I18NTarget.LANGUAGES[11].getCode()};
                break;
            }
            case 3: {
                this.languageCodes = new String[]{I18NTarget.LANGUAGES[12].getCode(), I18NTarget.LANGUAGES[13].getCode()};
                break;
            }
            case 2: {
                this.languageCodes = new String[]{I18NTarget.LANGUAGES[14].getCode(), I18NTarget.LANGUAGES[15].getCode(), I18NTarget.LANGUAGES[16].getCode(), I18NTarget.LANGUAGES[17].getCode()};
                break;
            }
            case 4: {
                this.languageCodes = new String[]{I18NTarget.LANGUAGES[14].getCode(), I18NTarget.LANGUAGES[15].getCode(), I18NTarget.LANGUAGES[16].getCode(), I18NTarget.LANGUAGES[17].getCode()};
                break;
            }
            default:
        }
    }
    
    private void writeLanguageCodes() {
        try {
            int n = 0;
            for (int i = 0; i < this.languageCodes.length; ++i) {
                n += this.languageCodes[i].length();
            }
            final byte[] array = new byte[1 + n];
            array[0] = (byte)this.languageCodes.length;
            int j = 0;
            int n2 = 1;
            while (j < this.languageCodes.length) {
                System.arraycopy(this.languageCodes[j].getBytes(), 0, array, n2, this.languageCodes[j].length());
                n2 += this.languageCodes[j].length();
                ++j;
            }
            Framework.getStorageManager().setByteArray(LanguageProcessor.ADDR_VISIBLE_LANGUAGES, array);
        }
        catch (final Exception ex) {
            this.logMain.log(1000000, 720903, ex);
        }
    }
    
    public void setDSINavi(final DSINavigation dsiNavi) {
        this.dsiNavi = dsiNavi;
    }
    
    public DSINavigation getDSINavi() {
        return this.dsiNavi;
    }
    
    public void setDSISDS(final DSISSS dsiSDS) {
        this.dsiSDS = dsiSDS;
    }
    
    public DSISSS getDSISDS() {
        return this.dsiSDS;
    }
    
    public void setDSITTS(final DSITTS dsiTTS) {
        this.dsiTTS = dsiTTS;
    }
    
    public DSITTS getDSITTS() {
        return this.dsiTTS;
    }
    
    public String[] getLanguageCodesByMemCodes_ORIG(final byte[] array) {
        final byte b = array[0];
        final String[] array2 = new String[b];
        int n = 1;
        for (int b2 = 0; b2 < b; ++b2) {
            array2[b2] = new String(array, n, 5);
            n += 5;
        }
        return array2;
    }
    
    public String[] getLanguageCodesByMemCodes(final byte[] array) {
        int n = array[0];
        int n2;
        if (n > 32) {
            n = array.length / 5;
            n2 = 0;
        }
        else {
            n2 = 1;
        }
        final String[] array2 = new String[n];
        for (int i = 0; i < n; ++i) {
            array2[i] = new String(array, n2, 5);
            n2 += 5;
        }
        return array2;
    }
    
    private boolean isLanguageCompletelyChanged() {
        return this.languageManager.getPopupFlag() == 3;
    }
    
    void fillModels() {
        this.logMain.log(1000000, 720904, this.languageManager.getPopupFlag());
        this.appSettings.modelPool.languageList.clear();
        ListCell[] listCellArr;
        for (int i = 0; i < this.languageCodes.length; i++) {
            listCellArr = new ListCell[3];
            listCellArr[0] = new TextListCell(getNameFromCode(this.languageCodes[i]));
            if (this.languageCodes[i].equals(this.systemLanguageCode) && !isLanguageCompletelyChanged()) {
                listCellArr[1] = new IntegerListCell(1);
            } else {
                listCellArr[1] = new IntegerListCell(0);
            }
            listCellArr[2] = new IntegerListCell(1);
            this.appSettings.modelPool.languageList.addRow(listCellArr);
        }
    }
    
    private String getNameFromCode(final String s) {
        for (int i = 0; i < I18NTarget.LANGUAGES.length; ++i) {
            if (I18NTarget.LANGUAGES[i].getCode().equals(s)) {
                return I18NTarget.LANGUAGES[i].getName();
            }
        }
        return "???";
    }
    
    void setCurrentModelValues() {
        this.setLocaleModelValue(this.getLocaleIndexInLanguageCodes(this.systemLanguageCode));
    }
    
    void setLocaleModelValue(final int selected) {
        if (selected >= 0 && selected < this.appSettings.modelPool.languageList.getLength()) {
            this.appSettings.modelPool.languageList.setSelected(selected);
        }
    }
    
    private int getLocaleIndexInI18NTargetLanguages(final String s) {
        this.logMain.log(10000000, 720905, s);
        int n = 0;
        for (int i = 0; i < I18NTarget.LANGUAGES.length; ++i) {
            if (I18NTarget.LANGUAGES[i].getCode().equals(s)) {
                n = i;
                break;
            }
        }
        this.logMain.log(10000000, 720906, n);
        return n;
    }
    
    private int getLocaleIndexInLanguageCodes(final String s) {
        this.logMain.log(10000000, 720907, s);
        int n = 0;
        for (int i = 0; i < this.languageCodes.length; ++i) {
            if (this.languageCodes[i].equals(s)) {
                n = i;
                break;
            }
        }
        this.logMain.log(10000000, 720908, n);
        return n;
    }
    
    public void fireTimer(final Timer timer) {
        if (timer == this.localeChangeTimer) {
            this.extendedLanguageChangeFinished();
        }
    }
    
    public void cancelTimer(final Timer timer) {
    }
    
    private void extendedLanguageChangeFinished() {
        synchronized (this) {
            if (this.fireSecondLanguageEvent) {
                this.fireSecondLanguageEvent = false;
                this.logMain.log(10000000, 720909);
                ProgressTimer.cancel();
                this.appSettings.modelPool.settingsLangStatusChoice.setValue(1);
                this.appSettings.modelPool.settingsLangStatusChoice.setStatus(1);
            }
        }
    }
    
    public void languageChanged() {
        if (this.currentNaviLanguage != null && this.currentTTSLanguage != null) {
            if (this.localeChangeTimer != null) {
                this.localeChangeTimer.cancel();
            }
            this.extendedLanguageChangeFinished();
        }
    }
    
    public void keyPressed(final int n) {
        this.logMain.log(10000000, 720910, n);
        switch (n) {
            case 110107: {
                this.logMain.log(10000000, 720911);
                if (this.newLocaleModelIndex == -1) {
                    this.newLocaleModelIndex = this.appSettings.modelPool.languageList.getSelected();
                    this.logMain.log(10000000, "LanguageProcessor.keyPressed(): selected index = %1", this.newLocaleModelIndex);
                }
                this.appSettings.combiProcessor.setLanguage(this.newLanguageIndex);
                this.appSettings.modelPool.settingsLangStatusChoice.setValue(0);
                this.appSettings.modelPool.settingsLangStatusChoice.setStatus(0);
                if (this.basicSystem) {
                    this.logMain.log(10000000, 720912);
                    this.startLanguageChangingBasic();
                    final String code = I18NTarget.LANGUAGES[this.newLanguageIndex].getCode();
                    boolean b = false;
                    switch (this.basicVariant) {
                        case 1: {
                            this.logMain.log(10000000, 720913);
                            b = true;
                            break;
                        }
                        case 2:
                        case 3:
                        case 12: {
                            if (this.languageAvailable(this.availableSDSLanguages, code) && this.languageAvailable(this.availableTTSLanguages, code)) {
                                this.logMain.log(10000000, 720914);
                                b = true;
                                break;
                            }
                            break;
                        }
                        case 4:
                        case 10: {
                            if (this.languageAvailable(this.availableSDSLanguages, code) && this.languageAvailable(this.availableTTSLanguages, code)) {
                                this.logMain.log(10000000, 720915);
                                b = true;
                                break;
                            }
                            break;
                        }
                        case 11: {
                            if (this.languageAvailable(this.availableSDSLanguages, code) && this.languageAvailable(this.availableTTSLanguages, code)) {
                                this.logMain.log(10000000, 720916);
                                b = true;
                                break;
                            }
                            break;
                        }
                        default:
                    }
                    if (b) {
                        this.logMain.log(10000000, 720917);
                        this.setAllPersistenceFlags(this.newLanguageIndex);
                        this.languageManager.downloadCompleted(0, this.appSettings.modelPool.settingsLangStatusChoice, this.appSettings.modelPool.settingsLangLoadProgressChoice);
                        this.appSettings.modelPool.settingsLangLoadProgressChoice.fireEvent(0);
                        this.processMessagelanguageChanged();
                    }
                    else {
                        this.logMain.log(10000000, 720918);
                        this.languageManager.startDownload(I18NTarget.LANGUAGES[this.newLanguageIndex].getCode(), this.appSettings.modelPool.settingsLangStatusChoice, this.appSettings.modelPool.settingsLangLoadProgressChoice);
                    }
                }
                else {
                    this.logMain.log(10000000, 720919);
                    this.startLanguageChangingEvolution();
                }
                break;
            }
            case 110001: {
                this.logMain.log(10000000, 720920);
                this.appSettings.modelPool.abortSetLanguageButton.fireEvent(0);
                break;
            }
            case 110188: {
                this.logMain.log(10000000, 720921);
                this.languageManager.setPopupFlag(2);
                this.appSettings.modelPool.tempSettigsActiveNeverAskAgainButton.fireEvent(0);
                break;
            }
            case 110187: {
                this.logMain.log(10000000, 720922);
                this.appSettings.modelPool.tempSettingsActiveLoadNowButton.fireEvent(0);
                break;
            }
            default: {
                this.logMain.log(10000, 720923, n);
                break;
            }
        }
    }
    
    public void keyReleased(final int n) {
    }
    
    public void keyTyped(final int n) {
    }
    
    private boolean destinationLanguageAlreadyAvailable(final int n) {
        final String code = I18NTarget.LANGUAGES[n].getCode();
        boolean b = false;
        switch (this.basicVariant) {
            case 1: {
                this.logMain.log(10000000, "LanguageProcessor.destinationLanguageAlreadyAvailable(LANG_START_SWITCHING_BUTTON): BasicCD: avail");
                b = true;
                break;
            }
            case 2:
            case 3:
            case 12: {
                if (this.languageAvailable(this.availableSDSLanguages, code) && this.languageAvailable(this.availableTTSLanguages, code)) {
                    this.logMain.log(10000000, "LanguageProcessor.destinationLanguageAlreadyAvailable(LANG_START_SWITCHING_BUTTON): BasicBT: SDS avail, TTS avail");
                    b = true;
                    break;
                }
                break;
            }
            case 4:
            case 10: {
                if (this.languageAvailable(this.availableSDSLanguages, code) && this.languageAvailable(this.availableTTSLanguages, code)) {
                    this.logMain.log(10000000, "LanguageProcessor.destinationLanguageAlreadyAvailable(LANG_START_SWITCHING_BUTTON): BasicNav: SDS, TTS avail");
                    b = true;
                    break;
                }
                break;
            }
            case 11: {
                if (this.languageAvailable(this.availableSDSLanguages, code) && this.languageAvailable(this.availableTTSLanguages, code)) {
                    this.logMain.log(10000000, "LanguageProcessor.destinationLanguageAlreadyAvailable(LANG_START_SWITCHING_BUTTON): BasicNavPhone: SDS, TTS avail");
                    b = true;
                    break;
                }
                break;
            }
            default:
        }
        this.logMain.log(10000000, "LanguageProcessor.destinationLanguageAlreadyAvailable(): %1", b);
        return b;
    }
    
    public void itemReleased(final int n, final int n2, final int n3) {
    }
    
    public void itemSelected(final int n, final int newLocaleModelIndex, final int n2) {
        this.logMain.log(10000000, 720924, n, newLocaleModelIndex);
        this.appSettings.modelPool.settingsLangSDSNaviAvailableChoice.setValue(this.settingsLangSDSNaviAvailableSavedValue);
        if (newLocaleModelIndex == this.getLocaleIndexInLanguageCodes(this.systemLanguageCode) && this.isLanguageCompletelyChanged()) {
            this.logMain.log(10000000, 720925);
            return;
        }
        final int localeIndexInI18NTargetLanguages = this.getLocaleIndexInI18NTargetLanguages(this.languageCodes[newLocaleModelIndex]);
        if (this.appSettings.modelPool.settingsLangSDSNaviAvailableChoice.getValue() == 0) {
            this.logMain.log(10000000, 720926);
            this.appSettings.combiProcessor.setLanguage(localeIndexInI18NTargetLanguages);
            this.languageManager.setPopupFlag(3);
            this.setLanguageSimple(localeIndexInI18NTargetLanguages);
            this.setLocaleModelValue(newLocaleModelIndex);
        }
        else if (this.basicSystem && this.destinationLanguageAlreadyAvailable(localeIndexInI18NTargetLanguages)) {
            this.appSettings.modelPool.settingsLangSDSNaviAvailableChoice.setValue(0);
            this.logMain.log(10000000, "LanguageProcessor.itemSelected: NEITHER_NAVI_NOR_SDS_PRESENT --> no SWDL");
            this.appSettings.combiProcessor.setLanguage(localeIndexInI18NTargetLanguages);
            this.languageManager.setPopupFlag(3);
            this.setLanguageSimple(localeIndexInI18NTargetLanguages);
            this.setLocaleModelValue(newLocaleModelIndex);
        }
        else {
            this.newLocaleModelIndex = newLocaleModelIndex;
            this.newLanguageIndex = localeIndexInI18NTargetLanguages;
            if (!this.basicSystem) {
                this.logMain.log(10000000, 720927);
                this.appSettings.combiProcessor.setLanguage(localeIndexInI18NTargetLanguages);
                this.appSettings.modelPool.settingsLangStatusChoice.setValue(0);
                this.appSettings.modelPool.settingsLangStatusChoice.setStatus(0);
                this.setLanguageExtended(localeIndexInI18NTargetLanguages);
                this.startLanguageChangingEvolution();
            }
            else {
                this.logMain.log(10000000, 720928);
                this.setLanguageExtended(localeIndexInI18NTargetLanguages);
            }
        }
    }
    
    public void itemFocused(final int n, final int n2, final int n3) {
    }
    
    private void setLanguageSimple(final int n) {
        this.logMain.log(10000000, 720929, n);
        this.currentNaviLanguage = null;
        this.currentTTSLanguage = null;
        this.setAllPersistenceFlags(n);
        final HMIService hmiService = Activator.hmiService;
        if (hmiService != null) {
            ((I18NTarget)hmiService).setLanguage(n);
        }
        Framework.getMessageDistributor().sendMessage(2);
        this.logMain.log(10000000, 720930);
        this.appSettings.modelPool.languageList.fireEvent(0);
    }
    
    private void setLanguageExtended(final int n) {
        this.logMain.log(10000000, 720929, n);
        this.currentNaviLanguage = null;
        this.currentTTSLanguage = null;
        this.fireSecondLanguageEvent = true;
        final HMIService hmiService = Activator.hmiService;
        if (hmiService != null) {
            ((I18NTarget)hmiService).setLanguage((n == 0) ? -10000 : (-1 * n));
        }
        this.logMain.log(10000000, 720930);
        if (this.basicSystem) {
            this.appSettings.modelPool.languageList.fireEvent(0);
        }
    }
    
    private void abortLanguageChanging() {
        final int localeIndexInI18NTargetLanguages = this.getLocaleIndexInI18NTargetLanguages(this.systemLanguageCode);
        final HMIService hmiService = Activator.hmiService;
        if (hmiService != null) {
            ((I18NTarget)hmiService).setLanguage((localeIndexInI18NTargetLanguages == 0) ? -10000 : (-1 * localeIndexInI18NTargetLanguages));
        }
    }
    
    private void startLanguageChangingBasic() {
        this.setLocaleModelValue(this.newLocaleModelIndex);
        this.setHMIPersistenceFlag(this.newLanguageIndex);
    }
    
    private void startLanguageChangingEvolution() {
        this.setLocaleModelValue(this.newLocaleModelIndex);
        this.setAllPersistenceFlags(this.newLanguageIndex);
        this.logMain.log(10000000, 720931);
        ProgressTimer.start(this.appSettings.modelPool.settingsLangLoadProgressChoice);
        final HMIService hmiService = Activator.hmiService;
        if (hmiService != null) {
            ((I18NTarget)hmiService).setLanguage(this.newLanguageIndex);
        }
        Framework.getMessageDistributor().sendMessage(2);
        if (this.localeChangeTimer == null) {
            this.localeChangeTimer = new Timer(this.localeChangeTimerName, 5, null, new TimerSyncer(this), 60000L, true);
        }
        this.localeChangeTimer.restart();
    }
    
    private void setAllPersistenceFlags(final int n) {
        final String code = I18NTarget.LANGUAGES[n].getCode();
        this.systemLanguageCode = code;
        if (this.languageAvailable(this.availableSDSLanguages, code)) {
            this.logMain.log(10000000, 720932, code);
            this.naviSDSLanguageCode = code;
        }
        else {
            this.logMain.log(100000, 720933);
            this.naviSDSLanguageCode = "--OFF";
        }
        if (this.languageAvailable(this.availableNaviLanguages, code) && this.languageAvailable(this.availableTTSLanguages, code)) {
            this.logMain.log(10000000, 720934, code);
            this.naviTTSLanguageCode = code;
        }
        else {
            this.logMain.log(100000, 720935);
        }
        this.languageManager.setHMILanguage(this.systemLanguageCode);
        this.languageManager.setTTSLanguage(this.naviTTSLanguageCode);
        this.languageManager.setSDSLanguage(this.naviSDSLanguageCode);
        Framework.getStorageManager().flush();
    }
    
    private void setHMIPersistenceFlag(final int n) {
        this.systemLanguageCode = I18NTarget.LANGUAGES[n].getCode();
        this.languageManager.setHMILanguage(this.systemLanguageCode);
    }
    
    private boolean languageAvailable(final String[] array, final String s) {
        this.logMain.log(10000000, 720936, array, s);
        if (array == null || s == null) {
            return false;
        }
        for (int i = 0; i < array.length; ++i) {
            if (array[i].equals(s)) {
                this.logMain.log(10000000, 720937);
                return true;
            }
        }
        this.logMain.log(10000000, 720938);
        return false;
    }
    
    static {
        ADDR_VISIBLE_LANGUAGES = new int[] { 0, 0, 0, 0, 0, 0, 2, 1596 };
    }
    
    private static class ProgressTimer implements TimerListener
    {
        private static ProgressTimer instance;
        private ChoiceModelApp progressChoice;
        private Timer timer;
        
        private ProgressTimer(final ChoiceModelApp progressChoice) {
            this.progressChoice = null;
            this.timer = null;
            this.progressChoice = progressChoice;
            this.timer = new Timer("LanguageProgress", 600L, false, this);
        }
        
        static void start(final ChoiceModelApp progressChoice) {
            if (ProgressTimer.instance == null) {
                ProgressTimer.instance = new ProgressTimer(progressChoice);
            }
            else {
                ProgressTimer.instance.progressChoice = progressChoice;
            }
            progressChoice.setStatus(0);
            progressChoice.setValue(0);
            ProgressTimer.instance.timer.restart();
        }
        
        static void cancel() {
            if (ProgressTimer.instance != null) {
                ProgressTimer.instance.timer.cancel();
            }
        }
        
        public void cancelTimer(final Timer timer) {
        }
        
        public void fireTimer(final Timer timer) {
            int value = this.progressChoice.getValue() + 1;
            if (value > 100) {
                value = 0;
            }
            this.progressChoice.setValue(value);
        }
        
        static {
            ProgressTimer.instance = null;
        }
    }
}
