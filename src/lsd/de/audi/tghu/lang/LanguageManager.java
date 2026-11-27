// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.lang;

import de.audi.atip.sysapp.SysConst;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import java.util.ArrayList;
import de.audi.atip.swdl.CustomerUpdate;
import de.audi.atip.log.LogChannel;

public class LanguageManager
{
    public static final String OFF = "--OFF";
    public static final int SHOW_POPUP = 1;
    public static final int NO_POPUP = 2;
    public static final int LANG_CHANGE_COMPLETE = 3;
    public static final int ERROR_OK = 0;
    public static final int ERROR_NO_DISK = 1;
    public static final int ERROR_NO_RELEASE = 2;
    public static final int ERROR_TTS_LANG_MISSING = 3;
    public static final int ERROR_TTS_DOWNLOAD_FAILED = 4;
    public static final int ERROR_SWDL_NOT_READY = 5;
    public static final int ERROR_NO_TTS_DEVICE = 6;
    public static final int ERROR_CONSISTENCY = 7;
    public static final int ERROR_NO_SDS_DEVICE = 8;
    public static final int ERROR_SDS_LANG_MISSING = 3;
    public static final int ERROR_SDS_DOWNLOAD_FAILED = 4;
    public static final int PROGRESS_SELECTION = 0;
    public static final int PROGRESS_DOWNLOADING = 1;
    public static final int PROGRESS_SUMMARY = 2;
    private static final int[] ADDR_HMI_SYSTEM;
    private static final int[] ADDR_NAVI_TTS;
    private static final int[] ADDR_NAVI_SDS;
    private static final int[] ADDR_INCOMPLETE_POPUP_FLAG;
    private static final long LANG_LIST_TIMEOUT = 2000L;
    private static LanguageManager instance;
    private LogChannel logLangManager;
    private CustomerUpdate swdl;
    private boolean swdlActive;
    private int error;
    private int progressStage;
    private int progress;
    private ArrayList toDownload;
    private int[] downloadProgress;
    private String[] availableLanguages;
    ChoiceModelApp settingsLangStatusChoice;
    ChoiceModelApp settingsLangLoadProgressChoice;
    private String currentHMILanguage;
    private String currentTTSLanguage;
    private String currentSDSLanguage;
    private int currentPopupFlag;
    
    private LanguageManager() {
        this.logLangManager = null;
        this.swdl = null;
        this.swdlActive = false;
        this.error = 0;
        this.progressStage = 0;
        this.progress = 0;
        this.toDownload = null;
        this.downloadProgress = null;
        this.availableLanguages = null;
        this.settingsLangStatusChoice = null;
        this.settingsLangLoadProgressChoice = null;
        this.currentHMILanguage = null;
        this.currentTTSLanguage = null;
        this.currentSDSLanguage = null;
        this.currentPopupFlag = -1;
        this.logLangManager = Framework.getLogChannel("Fw.I18n.Swdl");
    }
    
    public static LanguageManager getInstance() {
        return LanguageManager.instance;
    }
    
    private int getLocaleIndex(final String s) {
        int n = 0;
        for (int i = 0; i < I18NTarget.LANGUAGES.length; ++i) {
            if (I18NTarget.LANGUAGES[i].getCode().equals(s)) {
                n = i;
                break;
            }
        }
        return n;
    }
    
    public int getHMILanguageIndex() {
        String string = this.getHMILanguage();
        return this.getLocaleIndex(string);
    }
    
    public void init() {
        this.getAvailableLanguages();
        AbstractScreenFactory.setDefaultLanguage(this.getHMILanguageIndex());
    }
    
    private CustomerUpdate getCustomerUpdate() {
        return this.swdl;
    }
    
    private ChoiceModelApp getSwdlInProgressChoice() {
        return Framework.getSysApp().getModelBank().swdlInProgressChoice;
    }
    
    void setCustomerUpdate(final CustomerUpdate swdl) {
        this.swdl = swdl;
    }
    
    public boolean isSwdlAvailable() {
        return this.getCustomerUpdate() != null;
    }
    
    public boolean isSwdlActive() {
        return this.swdlActive;
    }
    
    public final int getProgressStage() {
        return this.progressStage;
    }
    
    public final void setProgressStage(final int progressStage) {
        this.logLangManager.log(1000000, 2032592, progressStage);
        this.progressStage = progressStage;
    }
    
    public final int getProgress() {
        return this.progress;
    }
    
    public final void addDownloadDevice(final String s) {
        this.logLangManager.log(1000000, 2032593, s);
        if (this.toDownload != null && s != null) {
            this.toDownload.add(s);
        }
    }
    
    public final void setProgress(final String s, final int progress) {
        this.logLangManager.log(1000000, 2032594, progress);
        if (this.toDownload != null && this.toDownload.size() > 0) {
            if (this.downloadProgress == null) {
                this.downloadProgress = new int[this.toDownload.size()];
            }
            int n = 0;
            for (int i = 0; i < this.toDownload.size(); ++i) {
                if (this.toDownload.get(i).equals(s)) {
                    this.downloadProgress[i] = progress;
                }
                n += this.downloadProgress[i];
            }
            this.progress = n / this.toDownload.size();
        }
        else {
            this.progress = progress;
        }
        if (this.settingsLangLoadProgressChoice != null) {
            this.settingsLangLoadProgressChoice.setValue(this.progress);
        }
    }
    
    public void startDownload(String string, ChoiceModelApp choiceModelApp, ChoiceModelApp choiceModelApp2) {
        this.settingsLangStatusChoice = choiceModelApp;
        this.settingsLangLoadProgressChoice = choiceModelApp2;
        if (choiceModelApp2 != null) {
            choiceModelApp2.setStatus(0);
            choiceModelApp2.setValue(0);
        }
        this.logLangManager.log(1000000, 2032595, (Object)string);
        if (this.isSwdlAvailable()) {
            this.error = 0;
            this.setProgressStage(0);
            this.setPopupFlag(1);
            this.setSDSLanguage(OFF);
            Framework.getStorageManager().flush();
            this.logLangManager.log(1000000, 2032596, (Object)string);
            this.swdlActive = true;
            this.getSwdlInProgressChoice().setValue(2);
            this.toDownload = new ArrayList();
            this.downloadProgress = null;
            this.getCustomerUpdate().startLanguageChange(string);
        } else {
            this.downloadCompleted(5);
        }
    }
    
    public int getErrorCode() {
        return this.error;
    }
    
    public void setErrorCode(final int error) {
        this.logLangManager.log(1000000, "LanguageManager.setErrorCode( %1 )", error);
        this.error = error;
    }
    
    public void finishLangChangeDownload() {
        if (this.swdlActive) {
            Framework.getMessageDistributor().sendMessage(2);
            this.swdlActive = false;
            this.getSwdlInProgressChoice().setValue(0);
            this.getCustomerUpdate().finishLangChangeDownload();
            this.setErrorCode(0);
        }
        if (this.settingsLangStatusChoice != null) {
            this.settingsLangStatusChoice.setValue(1);
            this.settingsLangStatusChoice.setStatus(1);
        }
        else {
            this.logLangManager.log(100000, 2032597);
        }
    }
    
    public void downloadCompleted(final int n, final ChoiceModelApp settingsLangStatusChoice, final ChoiceModelApp settingsLangLoadProgressChoice) {
        this.settingsLangStatusChoice = settingsLangStatusChoice;
        this.settingsLangLoadProgressChoice = settingsLangLoadProgressChoice;
        this.downloadCompleted(n);
    }
    
    public void downloadCompleted(final int errorCode) {
        this.logLangManager.log(1000000, 2032598, errorCode);
        final HMIService hmiService = Framework.getHMIService();
        if (this.getErrorCode() == 0 || errorCode != 0) {
            this.setErrorCode(errorCode);
        }
        if (hmiService != null) {
            ((I18NTarget)hmiService).setLanguage(this.getLocaleIndex(this.getHMILanguage()));
        }
        if (errorCode == 0) {
            this.setPopupFlag(3);
            Framework.getStorageManager().flush();
            this.logLangManager.log(1000000, 2032599, errorCode);
            this.logLangManager.log(1000000, 2032600);
            this.finishLangChangeDownload();
        }
        else {
            this.logLangManager.log(1000000, 2032601);
            if (this.settingsLangStatusChoice != null) {
                this.settingsLangStatusChoice.setValue(-1);
                this.settingsLangStatusChoice.setStatus(1);
            }
            else {
                this.logLangManager.log(100000, 2032602);
            }
        }
    }
    
    public int getPopupFlag() {
        if (this.currentPopupFlag > 0) {
            return this.currentPopupFlag;
        }
        this.logLangManager.log(1000000, 2032603);
        try {
            this.currentPopupFlag = Framework.getStorageManager().getInt(LanguageManager.ADDR_INCOMPLETE_POPUP_FLAG);
        }
        catch (final Exception ex) {
            this.logLangManager.log(1000000, 2032604, ex);
            this.currentPopupFlag = 3;
        }
        this.logLangManager.log(1000000, 2032605, this.currentPopupFlag);
        return this.currentPopupFlag;
    }
    
    public void setPopupFlag(final int currentPopupFlag) {
        this.logLangManager.log(1000000, 2032606, currentPopupFlag);
        try {
            this.currentPopupFlag = currentPopupFlag;
            Framework.getStorageManager().setInt(LanguageManager.ADDR_INCOMPLETE_POPUP_FLAG, currentPopupFlag);
        }
        catch (final Exception ex) {
            this.logLangManager.log(1000000, 2032607, ex);
        }
    }
    
    public void initAvailableLanguages(final String s) {
        this.logLangManager.log(1000000, 2032608);
        try {
            if (s != null && s.length() > 0) {
                this.logLangManager.log(100000000, 2032609, s.length());
                int char1 = s.charAt(0);
                int n = 1;
                if (s.length() <= char1 * 5) {
                    char1 = s.length() / 5;
                    n = 0;
                }
                this.logLangManager.log(10000000, 2032610, char1, n);
                final String[] availableLanguages = new String[char1];
                for (int i = 0; i < availableLanguages.length; ++i) {
                    availableLanguages[i] = s.substring(i * 5 + n, i * 5 + n + 5);
                    this.logLangManager.log(100000000, 2032611, availableLanguages[i]);
                }
                this.availableLanguages = availableLanguages;
                this.logLangManager.log(1000000, 2032612, this.availableLanguages);
            }
            else {
                this.logLangManager.log(10000, 2032613);
                this.availableLanguages = new String[0];
            }
        }
        catch (final Exception ex) {
            this.logLangManager.log(10000, 2032614, ex);
            this.availableLanguages = new String[0];
        }
        synchronized (this) {
            this.notifyAll();
        }
    }
    
    private synchronized void waitForAvailableLanguages() {
        if (this.availableLanguages == null) {
            try {
                this.logLangManager.log(1000000, "LanguageManager: waiting for initial language list ...");
                this.wait(2000L);
            }
            catch (final InterruptedException ex) {
                Thread.interrupted();
            }
            if (this.availableLanguages == null) {
                this.logLangManager.log(10000, "LanguageManager: no initial language list available!");
            }
        }
    }
    
    public String[] getAvailableLanguages() {
        this.waitForAvailableLanguages();
        return this.availableLanguages;
    }
    
    private String getDefaultLanguageByCurrentRegion() {
        String string;
        int n = SysConst.getSysConst(29);
        this.logLangManager.log(1000000, "LanguageManager.getDefaultLanguageByCurrentRegion: region = %1", (long)n);
        switch (n) {
            case 0: {
                string = I18NTarget.LANGUAGES[0].getCode();
                break;
            }
            case 1: {
                string = I18NTarget.LANGUAGES[9].getCode();
                break;
            }
            case 3: {
                string = I18NTarget.LANGUAGES[12].getCode();
                break;
            }
            case 2: {
                string = I18NTarget.LANGUAGES[14].getCode();
                break;
            }
            case 4: {
                string = I18NTarget.LANGUAGES[16].getCode();
                break;
            }
            default: {
                string = "de_DE";
            }
        }
        this.logLangManager.log(1000000, "LanguageManager.getDefaultLanguageByCurrentRegion: default language = %1", (Object)string);
        return string;
    }
    
    private String checkLanguageValidity(final String s) {
        boolean b = false;
        final String[] availableLanguages = this.getAvailableLanguages();
        if (availableLanguages != null) {
            for (int i = 0; i < availableLanguages.length; ++i) {
                if (availableLanguages[i] != null && availableLanguages[i].equals(s)) {
                    b = true;
                    break;
                }
            }
        }
        this.logLangManager.log(1000000, "LanguageManager.checkLanguageValidity: language = %1, validity = %2", s, b ? "valid" : "invalid");
        if (!b) {
            return this.getDefaultLanguageByCurrentRegion();
        }
        return s;
    }
    
    public String getHMILanguage() {
        if (this.currentHMILanguage != null) {
            return this.currentHMILanguage;
        }
        this.logLangManager.log(1000000, 2032615);
        try {
            this.currentHMILanguage = new String(Framework.getStorageManager().getByteArray(LanguageManager.ADDR_HMI_SYSTEM));
            this.logLangManager.log(1000000, "LanguageManager: got HMI language: %1", this.currentHMILanguage);
            this.currentHMILanguage = this.checkLanguageValidity(this.currentHMILanguage);
        }
        catch (final Exception ex) {
            this.logLangManager.log(1000000, 2032616, ex);
            this.currentHMILanguage = this.getDefaultLanguageByCurrentRegion();
        }
        this.logLangManager.log(1000000, 2032617, this.currentHMILanguage);
        return this.currentHMILanguage;
    }
    
    public void setHMILanguage(final String currentHMILanguage) {
        try {
            this.currentHMILanguage = currentHMILanguage;
            Framework.getStorageManager().setByteArray(LanguageManager.ADDR_HMI_SYSTEM, currentHMILanguage.getBytes());
        }
        catch (final Exception ex) {
            this.logLangManager.log(1000000, 2032618, ex);
        }
    }
    
    public String getTTSLanguage() {
        if (this.currentTTSLanguage != null) {
            return this.currentTTSLanguage;
        }
        this.logLangManager.log(1000000, 2032619);
        try {
            this.currentTTSLanguage = new String(Framework.getStorageManager().getByteArray(LanguageManager.ADDR_NAVI_TTS));
        }
        catch (final Exception ex) {
            this.logLangManager.log(1000000, 2032620, ex);
            this.currentTTSLanguage = this.getDefaultLanguageByCurrentRegion();
        }
        this.logLangManager.log(1000000, 2032621, this.currentTTSLanguage);
        return this.currentTTSLanguage;
    }
    
    public void setTTSLanguage(final String currentTTSLanguage) {
        this.logLangManager.log(1000000, 2032622, currentTTSLanguage);
        try {
            this.currentTTSLanguage = currentTTSLanguage;
            Framework.getStorageManager().setByteArray(LanguageManager.ADDR_NAVI_TTS, currentTTSLanguage.getBytes());
        }
        catch (final Exception ex) {
            this.logLangManager.log(1000000, 2032623, ex);
        }
    }
    
    public String getSDSLanguage() {
        if (this.currentSDSLanguage != null) {
            return this.currentSDSLanguage;
        }
        this.logLangManager.log(1000000, 2032624);
        try {
            this.currentSDSLanguage = new String(Framework.getStorageManager().getByteArray(LanguageManager.ADDR_NAVI_SDS));
        }
        catch (final Exception ex) {
            this.logLangManager.log(1000000, 2032625, ex);
            this.currentSDSLanguage = this.getDefaultLanguageByCurrentRegion();
        }
        this.logLangManager.log(1000000, 2032626, this.currentSDSLanguage);
        return this.currentSDSLanguage;
    }
    
    public void setSDSLanguage(final String currentSDSLanguage) {
        this.logLangManager.log(1000000, 2032627, currentSDSLanguage);
        try {
            this.currentSDSLanguage = currentSDSLanguage;
            Framework.getStorageManager().setByteArray(LanguageManager.ADDR_NAVI_SDS, currentSDSLanguage.getBytes());
        }
        catch (final Exception ex) {
            this.logLangManager.log(1000000, 2032628, ex);
        }
    }
    
    static {
        ADDR_HMI_SYSTEM = new int[] { 0, 0, 0, 0, 0, 0, 2, 1593 };
        ADDR_NAVI_TTS = new int[] { 0, 0, 0, 0, 0, 0, 2, 1594 };
        ADDR_NAVI_SDS = new int[] { 0, 0, 0, 0, 0, 0, 2, 1595 };
        ADDR_INCOMPLETE_POPUP_FLAG = new int[] { 0, 0, 0, 0, 0, 0, 2, 1598 };
        LanguageManager.instance = new LanguageManager();
    }
}
