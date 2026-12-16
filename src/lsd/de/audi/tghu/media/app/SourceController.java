// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app;

import de.audi.tghu.media.app.content.AbstractMultiMediaContent;
import de.audi.tghu.media.app.source.AVSource;
import de.audi.tghu.media.app.source.TVTunerSource;
import de.audi.tghu.media.app.source.HDDSource;
import de.audi.tghu.media.app.source.ExternalSource;
import de.audi.tghu.media.app.source.SDCardSource;
import de.audi.tghu.media.app.source.DiscPlayerSource;
import org.dsi.ifc.tvtuner.DSITVTuner;
import org.dsi.ifc.media.DSIMedia;
import org.dsi.ifc.base.DSIBase;
import java.io.File;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.TimerListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.AbstractMediaSource;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaChanger;
import de.audi.tghu.media.app.MediaController;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSlot;
import de.audi.tghu.fwhmi.AndroidAutoLink;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.tuner.app.TunerActionProxyImpl;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerStatus;

public class SourceController
{
    protected static final long TOGGLE_TIME = 2000L;
    static final int DSI_MP_INST_MAIN = 0;
    static final int DSI_TV_INST = 0;
    private MediaPlayer mediaPlayer;
    private Logger logger;
    private static SourceController instance;
    private MediaSource[] sourceList;
    private int activeSource;
    MediaController mediaCtrl;
    private int toggleSource;
    private int sourceBefore = -1;
    private boolean byPhone;
    private boolean tunerBefore;
    private boolean phoneWaits;
    private volatile boolean audioWaits;
    private volatile boolean ahead;
    private Timer audioTimer;
    private static volatile int phoneWant = -1;
    private volatile boolean radioWant;
    private volatile boolean keyWant;
    private volatile boolean playsWant;
    private boolean byKey;
    private Timer phoneTimer;
    private boolean fallback;
    private boolean covered;
    private boolean mediaAwaited;
    private boolean filled;
    private int toggleMedia;
    private ModelListener modelListener;
    final ModelGroup sourceListGroup;
    private ModelGroup activeMediaGroup;
    private TimerEventListener timerListener;
    private Timer toggleTimer;
    private boolean startUpUnfinished;
    private volatile boolean isStartupDSIMediaTriggered;
    private volatile boolean isStartupDSITVTriggered;
    
    SourceController() {
        this.sourceList = new MediaSource[13];
        this.activeSource = -1;
        this.toggleSource = -1;
        this.toggleMedia = -1;
        this.modelListener = new ModelListener();
        this.sourceListGroup = new ModelGroup();
        this.activeMediaGroup = new ModelGroup();
        this.timerListener = new TimerEventListener();
        this.toggleTimer = new Timer("mediaSourceToggleTimer", 5, null, this.timerListener, 2000L, true);
        this.phoneTimer = new Timer("mediaSourcePhoneTimer", 5, null, this.timerListener, 20L, true);
        this.audioTimer = new Timer("mediaSourceAudioTimer", 5, null, this.timerListener, 15000L, true);
        this.startUpUnfinished = true;
        this.isStartupDSIMediaTriggered = false;
        this.isStartupDSITVTriggered = false;
    }
    
    public SourceController(final MediaPlayer mediaPlayer) {
        this.sourceList = new MediaSource[13];
        this.activeSource = -1;
        this.toggleSource = -1;
        this.toggleMedia = -1;
        this.modelListener = new ModelListener();
        this.sourceListGroup = new ModelGroup();
        this.activeMediaGroup = new ModelGroup();
        this.timerListener = new TimerEventListener();
        this.toggleTimer = new Timer("mediaSourceToggleTimer", 5, null, this.timerListener, 2000L, true);
        this.phoneTimer = new Timer("mediaSourcePhoneTimer", 5, null, this.timerListener, 20L, true);
        this.audioTimer = new Timer("mediaSourceAudioTimer", 5, null, this.timerListener, 15000L, true);
        this.startUpUnfinished = true;
        this.isStartupDSIMediaTriggered = false;
        this.isStartupDSITVTriggered = false;
        this.mediaPlayer = mediaPlayer;
        this.logger = mediaPlayer.logger;
        this.mediaCtrl = new MediaController(mediaPlayer, this);
        instance = this;
    }

    public static int currentSourceType() {
        SourceController sourceController = instance;
        return sourceController == null ? -1 : sourceController.activeSource;
    }

    public static void phoneMedia(boolean bl) {
        phoneWant = bl ? 1 : 0;
        SourceController sourceController = instance;
        if (sourceController == null) {
            AndroidAutoLink.note("source: the phone " + (bl ? "plays" : "released the media focus") + ", the media application is not started yet");
            if (bl) {
                AndroidAutoLink.tell("SRC LOADING");
            }
            return;
        }
        sourceController.phoneTimer.restart();
    }

    public static boolean sourceLoaded() {
        SourceController sourceController = instance;
        return sourceController != null && sourceController.isSourceSelectable(12);
    }

    public static void mediaKey() {
        SourceController sourceController = instance;
        if (sourceController == null) {
            return;
        }
        sourceController.keyWant = true;
        sourceController.phoneTimer.restart();
    }

    public static String trackTitle() {
        SourceController sourceController = instance;
        String string = sourceController == null ? null : sourceController.mediaPlayer.modelBank.trackNameLabel.getText();
        return string == null ? "" : string;
    }

    public static boolean radioOperated() {
        SourceController sourceController = instance;
        if (sourceController == null || !TunerStatus.hmiActive || TunerStatus.hasAudioFocus || !sourceController.mediaPlayer.audioMgr.hasAudioFocus()) {
            return false;
        }
        sourceController.radioWant = true;
        sourceController.phoneTimer.restart();
        return true;
    }

    private void note(String string) {
        this.logger.main.log(1000000, "[SourceController] " + string);
        AndroidAutoLink.note("source: " + string);
    }

    private void lastSource() {
        if (this.activeSource != 12 && this.covered && this.isSourceSelectable(12) && this.mediaPlayer.audioMgr.hasAudioFocus()) {
            this.note("Android Auto is the last source and has its media again, selecting it");
            this.select(false);
        }
    }

    private void phonePlays() {
        if (!this.isSourceSelectable(12)) {
            this.phoneWaits = true;
            this.note("the phone plays, Android Auto source not loaded yet");
            AndroidAutoLink.tell("SRC LOADING");
            return;
        }
        this.phoneWaits = false;
        if (this.byKey && this.audioWaits && this.activeSource == 12) {
            this.note("the phone plays, MED selected Android Auto already");
            AndroidAutoLink.tell("SRC OK");
            return;
        }
        if (this.mediaPlayer.audioMgr.hasAudioFocus() && this.activeSource == 12) {
            this.note("the phone plays, Android Auto is the source already");
            AndroidAutoLink.tell("SRC OK");
            MediaContent mediaContent = this.mediaPlayer.contentMgr.getActiveContent();
            if (mediaContent instanceof AbstractMultiMediaContent) {
                ((AbstractMultiMediaContent)mediaContent).play();
            }
            return;
        }
        this.select(true);
    }

    private void keyPlays() {
        if (!this.isSourceSelectable(12)) {
            this.note("MED pressed, Android Auto source not loaded");
            return;
        }
        this.phoneWaits = false;
        if (this.mediaPlayer.audioMgr.hasAudioFocus() && this.activeSource == 12) {
            this.note("MED pressed, Android Auto is the source already");
            return;
        }
        this.select(false, true);
    }

    private void select(boolean bl3) {
        this.select(bl3, false);
    }

    private void select(boolean bl3, boolean bl5) {
        boolean bl = this.mediaPlayer.audioMgr.hasAudioFocus();
        boolean bl2 = !bl && TunerStatus.hasAudioFocus;
        this.byKey = bl5;
        this.note((bl5 ? "MED pressed" : bl3 ? "the phone plays" : "last source") + ": source " + this.activeSource + " -> 12, audio focus media " + bl + " tuner " + bl2);
        boolean bl4 = bl2 && !(this.activeSource == 12 && AbstractMultiMediaContent.ready());
        this.dropAhead();
        if (bl4) {
            this.audioWaits = true;
            this.audioTimer.restart();
            this.note("the tuner keeps the audio until source 12 is ready to play");
        } else if (!bl) {
            this.mediaTakesAudio();
        } else if (bl5) {
            this.keyLight(2);
        }
        AndroidAutoLink.keepShown();
        if (this.activeSource == 12) {
            this.reactivateSource();
        } else if (!this.activateSource(12)) {
            this.note("source 12 not activated");
        }
        this.byPhone = !bl5 && (bl3 || bl2);
        this.tunerBefore = bl2;
    }

    private void mediaTakesAudio() {
        if (TunerStatus.hasAudioFocus) {
            TunerActionProxyImpl.getInstance().audioFocusLost();
            TunerActionProxyImpl.getInstance().releaseAudio();
        }
        this.mediaPlayer.audioMgr.setAudioFocus(true);
        this.mediaPlayer.audioMgr.demute();
        ATIPServices.getSystemApp().getModelBank().combiCurrentAudioSourceChoice.setValue(1);
        this.keyLight(2);
    }

    public static void sourceReady() {
        SourceController sourceController = instance;
        if (sourceController == null || !sourceController.audioWaits) {
            return;
        }
        if (sourceController.activeSource != 12) {
            sourceController.audioAfterWait("is ready to play");
            return;
        }
        if (!sourceController.ahead) {
            sourceController.ahead = true;
            sourceController.note("source 12 is ready to play, it starts while the tuner keeps the audio");
            AndroidAutoLink.tell("SRC AHEAD");
        }
    }

    public static boolean playsAhead(int n) {
        SourceController sourceController = instance;
        return n == 12 && sourceController != null && sourceController.ahead && sourceController.activeSource == 12;
    }

    public static void playerPlays() {
        SourceController sourceController = instance;
        if (sourceController == null) {
            return;
        }
        sourceController.playsWant = true;
        sourceController.phoneTimer.restart();
    }

    private void dropAhead() {
        if (this.ahead) {
            this.ahead = false;
            AndroidAutoLink.tell("SRC BEHIND");
        }
    }

    public static void audioUp(int n) {
        if (n == 12) {
            if (instance != null) {
                instance.ahead = false;
            }
            AndroidAutoLink.tell("SRC AUDIO");
        }
    }

    private synchronized void audioAfterWait(String string) {
        if (!this.audioWaits) {
            return;
        }
        this.audioWaits = false;
        this.audioTimer.cancel();
        if (this.activeSource != 12 || this.mediaPlayer.audioMgr.hasAudioFocus()) {
            this.dropAhead();
            return;
        }
        this.note("source 12 " + string + ", media takes the audio");
        this.mediaTakesAudio();
        this.sourceList[12].establishAudio();
    }

    private void phoneReleased() {
        this.phoneWaits = false;
        if (!this.byPhone || this.activeSource != 12) {
            this.note("the phone released the media focus, source " + this.activeSource + " stays");
            return;
        }
        if (!this.tunerBefore && this.sourceBefore == 11) {
            this.note("the phone released the media focus, the source before is Bluetooth audio, source 12 stays");
            return;
        }
        this.leaveSource(12);
    }

    private boolean leaveSource(int n) {
        boolean bl = this.tunerBefore;
        boolean bl2 = this.audioWaits;
        this.audioWaits = false;
        this.dropAhead();
        this.byPhone = false;
        this.tunerBefore = false;
        if (bl && bl2) {
            this.note("source " + n + " ends before it had the audio, the tuner keeps it");
            return true;
        }
        if (bl) {
            this.note("source " + n + " ends, the tuner gets the audio back");
            this.tunerTakesAudio();
            return true;
        }
        int n2 = this.sourceBefore;
        if (n2 == -1 || n2 == n || !this.isSourceSelectable(n2)) {
            n2 = this.getNextSource(n, false);
        }
        this.note("source " + n + " ends, back to source " + n2 + (this.fallback ? ", Android Auto stays the last source" : ""));
        AndroidAutoLink.keepShown();
        return n2 != -1 && n2 != n && this.activateSource(n2);
    }

    private void tunerTakesAudio() {
        this.mediaPlayer.audioMgr.setAudioFocus(false);
        this.mediaPlayer.audioMgr.releaseAudio();
        TunerStatus.hasAudioFocus = true;
        TunerAudioMgmt tunerAudioMgmt = TunerAudioMgmt.getInstance();
        int n = tunerAudioMgmt.getConnectionForActiveTuner();
        this.note("tuner connection " + n + " requested");
        tunerAudioMgmt.requestAudioChannel(n);
        tunerAudioMgmt.demute();
        ATIPServices.getSystemApp().getModelBank().combiCurrentAudioSourceChoice.setValue(0);
        this.keyLight(1);
    }

    private void keyLight(int n) {
        boolean bl = n == 2 && this.byKey;
        boolean bl2 = n == 1 && this.byKey && !TunerStatus.hmiActive;
        if (!TunerStatus.hmiActive && !bl && !bl2) {
            return;
        }
        try {
            KbdService kbdService = Framework.getKeyboardService();
            if (kbdService != null) {
                int n2 = bl2 ? Framework.getStartupManager().getLastmode() : n;
                kbdService.setHKIlluminationExclusive(n2, true);
                this.note("key " + n2 + " lit, " + (bl ? "MED pressed" : bl2 ? "the stock application's key after MED" : "the radio is the stock application") + " and " + (n == 2 ? "media" : "the tuner") + " has the audio");
            }
        }
        catch (Throwable throwable) {
            this.note("key light: " + throwable);
        }
    }

    private void radioTakes() {
        if (TunerStatus.hasAudioFocus || !this.mediaPlayer.audioMgr.hasAudioFocus()) {
            return;
        }
        this.note("the radio is operated while source " + this.activeSource + " plays, the tuner takes the audio");
        this.byPhone = false;
        this.tunerBefore = false;
        this.phoneWaits = false;
        this.tunerTakesAudio();
    }

    void sourceFilled(int n) {
        if (n != 12 || !this.isSourceSelectable(12)) {
            return;
        }
        this.filled = true;
        if (this.mediaAwaited && this.activeSource == 12) {
            this.mediaAwaited = false;
            this.note("Android Auto is the last source and has its media now");
            AndroidAutoLink.keepShown();
        }
        if (this.phoneWaits) {
            this.note("Android Auto source loaded, the phone waits for it");
            this.phonePlays();
        } else {
            this.lastSource();
        }
    }

    void focusLost() {
        if (this.byPhone) {
            this.note("media lost the audio focus, source 12 is no longer the phone's choice");
        }
        this.byPhone = false;
        this.tunerBefore = false;
        this.phoneWaits = false;
        this.audioWaits = false;
        this.dropAhead();
    }

    void mediaShown() {
        this.tunerBefore = false;
        this.audioWaits = false;
        this.dropAhead();
        this.lastSource();
    }
    
    public void init() {
        this.logger.main.log(10000000, "[SourceController.init] Initialize media sources.");
        for (int i = 0; i < 13; ++i) {
            if (this.mediaPlayer.getConfiguration().isSourceInstalled(i)) {
                this.loadSource(i);
            }
        }
        if (phoneWant != -1) {
            this.note("the phone's wish " + phoneWant + " came before the media application, handling it now");
            this.phoneTimer.restart();
        }
        final int lastModeSource = this.getLastModeSource();
        this.logger.main.log(10000000, "[SourceController.init] Initialize last mode source %1.", lastModeSource);
        this.initModels(lastModeSource);
        this.activeSource = lastModeSource;
        if (lastModeSource == 12) {
            this.note("Android Auto is the last source, the media application waits for its media");
        }
        this.logger.main.log(10000000, "[SourceController.init] Start DSI service for last mode source '%1'.", lastModeSource);
        switch (this.activeSource) {
            case 7:
            case 8: {
                this.startTVTunerDSI();
                break;
            }
            default: {
                this.startMediaDSI();
                break;
            }
        }
    }
    
    private int getLastModeSource() {
        final int n = this.mediaPlayer.config.isSourceInstalled(2) ? 2 : 0;
        int loadSetting = this.mediaPlayer.storage.loadSetting(0, n);
        final String property = System.getProperty("media.lastmode", "variable");
        if (property.equalsIgnoreCase("fixed")) {
            if (SysConst.getSysConst(28) == 1) {
                loadSetting = 6;
            }
            else {
                loadSetting = n;
            }
        }
        else if (property.equalsIgnoreCase("TV")) {
            loadSetting = 7;
        }
        else if (property.equalsIgnoreCase("HDD")) {
            loadSetting = 6;
        }
        else if (property.equalsIgnoreCase("SD")) {
            loadSetting = 5;
        }
        else if (property.equalsIgnoreCase("DVD")) {
            loadSetting = 2;
        }
        else if (property.equalsIgnoreCase("CDC")) {
            loadSetting = 1;
        }
        else if (property.equalsIgnoreCase("AUX")) {
            loadSetting = 9;
        }
        else if (property.equalsIgnoreCase("USB")) {
            loadSetting = 10;
        }
        else if (property.equalsIgnoreCase("AV")) {
            loadSetting = 8;
        }
        this.logger.main.log(1000000, "[SourceController.getLastModeSource] Lastmode-Source = %1", loadSetting);
        if (!this.mediaPlayer.getConfiguration().isSourceInstalled(loadSetting)) {
            loadSetting = n;
        }
        return loadSetting;
    }
    
    private void startMediaDSI() {
        if (this.isStartupDSIMediaTriggered) {
            return;
        }
        this.isStartupDSIMediaTriggered = true;
        this.logger.main.log(10000000, "[SourceController.startMediaDSI] Start media DSI (instance='%1').", 0L);
        ATIPServices.getJDSIAdmin().startDSIService(DSIMedia.class.getName(), 0);
    }
    
    private void startTVTunerDSI() {
        if (this.isStartupDSITVTriggered) {
            return;
        }
        this.isStartupDSITVTriggered = true;
        int n = 0;
        this.logger.main.log(10000000, "[SourceController.startTunerDSI] Start TVTuner DSI service instance %1.", 0L);
        ATIPServices.getJDSIAdmin().startDSIService(DSITVTuner.class.getName(), 0);
    }
    
    public void fullStartupDSI() {
        if (!this.isStartupDSIMediaTriggered) {
            this.startMediaDSI();
        }
        if (!this.isStartupDSITVTriggered) {
            this.startTVTunerDSI();
        }
    }
    
    private void initModels(final int value) {
        this.mediaPlayer.modelBank.sourceChoice.setValue(value);
        this.mediaPlayer.modelBank.sourceChoice.setChoiceListener(this.modelListener);
        this.mediaPlayer.modelBank.activeMediaChangingChoice.setValue(0);
        this.mediaPlayer.modelBank.activeMediaChangingChoice.setStatus(1);
        final ListCell[] array = new ListCell[8];
        this.mediaPlayer.modelBank.hddList.setMaxColumns(8);
        this.mediaPlayer.modelBank.hddList.setMaxRows(1);
        this.mediaPlayer.modelBank.hddList.setListListener(this.modelListener);
        if (this.mediaPlayer.config.isSourceInstalled(6)) {
            array[0] = new IntegerListCell(11);
            array[1] = new TextListCell("Jukebox");
            array[2] = new IntegerListCell(1);
            array[3] = new IntegerListCell(2);
            array[4] = new IntegerListCell(1);
            array[5] = new IntegerListCell(0);
            array[6] = new IntegerListCell(0);
            array[7] = new IntegerListCell(0);
            this.mediaPlayer.modelBank.hddList.addRow(array);
        }
        this.mediaPlayer.modelBank.tvList.setMaxColumns(8);
        this.mediaPlayer.modelBank.tvList.setMaxRows(1);
        this.mediaPlayer.modelBank.tvList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.avList.setMaxColumns(8);
        this.mediaPlayer.modelBank.avList.setMaxRows(1);
        this.mediaPlayer.modelBank.avList.setListListener(this.modelListener);
        switch (value) {
            case 0:
            case 1: {
                this.mediaPlayer.modelBank.sourceLabel.setText("CD");
                break;
            }
            case 2: {
                this.mediaPlayer.modelBank.sourceLabel.setText("DVD");
                break;
            }
            case 4: {
                this.mediaPlayer.modelBank.sourceLabel.setText("MD");
                break;
            }
            case 5: {
                this.mediaPlayer.modelBank.sourceLabel.setText("SD");
                break;
            }
            case 6: {
                this.mediaPlayer.modelBank.sourceLabel.setText("interne Jukebox");
                break;
            }
            case 10: {
                this.mediaPlayer.modelBank.sourceLabel.setText("USB");
                break;
            }
            case 7: {
                this.mediaPlayer.modelBank.sourceLabel.setText("TV");
                break;
            }
            case 8: {
                this.mediaPlayer.modelBank.sourceLabel.setText("AV");
                break;
            }
            case 9: {
                this.mediaPlayer.modelBank.sourceLabel.setText("ext. Audio");
                break;
            }
            case 12: {
                this.mediaPlayer.modelBank.sourceLabel.setText("Android Auto");
                break;
            }
            default: {
                this.logger.main.log(1000, 131260);
                break;
            }
        }
        this.sourceListGroup.add(this.mediaPlayer.modelBank.cdDriveDiscList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.cdChangerDiscList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.dvdDriveDiscList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.dvdChangerDiscList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.hddList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.sdCardList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.usbDeviceList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.auxDevicesList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.btDevicesList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.aaDevicesList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.tvList);
        this.sourceListGroup.add(this.mediaPlayer.modelBank.avList);
        ATIPServices.getSystemModelBank().sourceIconChoice.setValue(AbstractMediaSource.getSourceIcon(value, -1, 0));
        this.activeMediaGroup.add(this.mediaPlayer.modelBank.activeMediaChoice);
        this.activeMediaGroup.add(this.mediaPlayer.modelBank.activeDiscLabel);
        this.activeMediaGroup.add(this.mediaPlayer.modelBank.activeMediaLabel);
        this.activeMediaGroup.add(ATIPServices.getSystemModelBank().sourceIconChoice);
        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(0);
        this.mediaPlayer.modelBank.activeDiscLabel.setText("");
        this.mediaPlayer.modelBank.activeMediaLabel.setText("");
        this.mediaPlayer.modelBank.schleuterSourceList.setMaxColumns(1);
        this.mediaPlayer.modelBank.schleuterSourceList.setMaxRows(1);
        this.mediaPlayer.modelBank.schleuterSourceList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.schleuterDisplayModeChoice.setValue(1);
        this.mediaPlayer.modelBank.schleuterDisplayModeChoice.setChoiceListener(this.modelListener);
    }
    
    public void flushSourceListGroup() {
        this.logger.hmi.log(10000000, 131261);
        this.sourceListGroup.flush();
    }
    
    public void flushActiveMediaGroup() {
        this.logger.hmi.log(10000000, 131262);
        this.mediaPlayer.combiHandler.updateTitleLines();
        this.activeMediaGroup.flush();
    }
    
    void initSources() {
        for (int i = 0; i < 13; ++i) {
            if (this.mediaPlayer.config.isSourceInstalled(i)) {
                this.loadSource(i);
            }
        }
    }
    
    void initSchleuterSlideshow() {
        File file = new File("/HBpersistence/xSlideshow.hmi");
        if (file.exists() && this.mediaPlayer.modelBank.schleuterSourceList.getLength() == 0) {
            int n = 0;
            MediaSource mediaSource = this.getSource(5);
            if (mediaSource != null) {
                n = mediaSource.isEmpty() ? 0 : 1;
            }
            this.mediaPlayer.modelBank.schleuterSourceList.addRow(new IntegerListCell(n));
        }
    }
    
    public void enableSchleuterSlideshow(final boolean b) {
        if (this.mediaPlayer.modelBank.schleuterSourceList.getLength() != 0) {
            final int value = b ? 1 : 0;
            final IntegerListCell integerListCell = (IntegerListCell)this.mediaPlayer.modelBank.schleuterSourceList.getCell(0, 0);
            if (integerListCell != null && value != integerListCell.getValue()) {
                integerListCell.setValue(value);
                this.mediaPlayer.modelBank.schleuterSourceList.setCell(0, 0, integerListCell);
            }
        }
    }
    
    boolean registerSourceDSI(DSIBase dSIBase, int n) {
        boolean bl = false;
        if (dSIBase instanceof DSIMedia) {
            if (n == 0) {
                bl |= this.registerSourceDSI(0, dSIBase);
                bl |= this.registerSourceDSI(1, dSIBase);
                bl |= this.registerSourceDSI(2, dSIBase);
                bl |= this.registerSourceDSI(3, dSIBase);
                bl |= this.registerSourceDSI(6, dSIBase);
                bl |= this.registerSourceDSI(10, dSIBase);
                bl |= this.registerSourceDSI(5, dSIBase);
                bl |= this.registerSourceDSI(9, dSIBase);
                bl |= this.registerSourceDSI(11, dSIBase);
                bl |= this.registerSourceDSI(12, dSIBase);
            }
            this.mediaPlayer.factorySettings.register((DSIMedia)dSIBase);
            this.mediaPlayer.languageController.register((DSIMedia)dSIBase);
        } else if (dSIBase instanceof DSITVTuner) {
            bl |= this.registerSourceDSI(7, dSIBase);
            bl |= this.registerSourceDSI(8, dSIBase);
        }
        return bl;
    }
    
    private boolean registerSourceDSI(final int n, final DSIBase dsiBase) {
        if (this.mediaPlayer.config.isSourceInstalled(n)) {
            this.loadSource(n);
            final MediaSource mediaSource = this.sourceList[n];
            mediaSource.registerSourceDSI(dsiBase);
            this.logger.dsi.log(10000000, 131263, mediaSource.getSourceName());
            return true;
        }
        return false;
    }
    
    void deregisterSourceDSI(final DSIBase dsiBase, final int n) {
        if (dsiBase instanceof DSIMedia) {
            if (n == 0) {
                this.deregisterSourceDSI(0, dsiBase);
                this.deregisterSourceDSI(1, dsiBase);
                this.deregisterSourceDSI(2, dsiBase);
                this.deregisterSourceDSI(3, dsiBase);
            }
        }
        else if (dsiBase instanceof DSITVTuner) {
            this.deregisterSourceDSI(7, dsiBase);
        }
    }
    
    void deregisterSourceDSI(final int n, final DSIBase dsiBase) {
        final MediaSource mediaSource = this.sourceList[n];
        if (mediaSource != null) {
            mediaSource.deregisterSourceDSI(dsiBase);
            if (this.activeSource == n) {
                this.activeSource = -1;
            }
            this.logger.dsi.log(10000000, 131264, mediaSource.getSourceName());
        }
    }
    
    void sourceStartUpFinished(final int n) {
        if (n == this.activeSource && this.startUpUnfinished) {
            this.startUpUnfinished = false;
            if (n == 12) {
                this.mediaAwaited = !this.sourceList[12].isLoaded();
                this.note("Android Auto is the last source, its startup wait is over with media " + (this.mediaAwaited ? "not loaded, it stays the source" : "loaded"));
                AndroidAutoLink.keepShown();
            }
            this.reactivateSource();
            final MediaSource source = this.getSource(this.activeSource);
            if (!source.isLoaded() || source.getError() != 0) {
                this.logger.benchmark.log(100000, "[Startup] send audio-ready event for media (no playable media)");
                ATIPServices.audioReady();
            }
        }
    }
    
    void sourceInitialised(final int n, final boolean value) {
        switch (n) {
            case 6: {
                final IntegerListCell integerListCell = (IntegerListCell)this.mediaPlayer.modelBank.hddList.getCell(0, 5);
                integerListCell.setValue(value ? 1 : 0);
                this.mediaPlayer.modelBank.hddList.setCell(0, 5, integerListCell);
                break;
            }
            case 7: {
                IntegerListCell integerListCell2;
                if (this.mediaPlayer.modelBank.tvList.getLength() == 0) {
                    if (value && this.mediaPlayer.config.isSourceInstalled(7) && this.mediaPlayer.modelBank.tvList.getLength() == 0) {
                        final ListCell[] tvRow = new ListCell[8];
                        tvRow[0] = new IntegerListCell(0);
                        tvRow[1] = new TextListCell("TV-Tuner");
                        tvRow[2] = new IntegerListCell(5);
                        tvRow[3] = new IntegerListCell(2);
                        tvRow[4] = new IntegerListCell(1);
                        tvRow[5] = new IntegerListCell(1);
                        tvRow[6] = new IntegerListCell(0);
                        tvRow[7] = new IntegerListCell(0);
                        this.mediaPlayer.modelBank.tvList.addRow(tvRow);
                        if (this.activeSource == 7) {
                            this.mediaPlayer.modelBank.tvList.setSelected(0);
                        }
                    }
                }
                else {
                    integerListCell2 = (IntegerListCell)this.mediaPlayer.modelBank.tvList.getCell(0, 5);
                    integerListCell2.setValue(value ? 1 : 0);
                    this.mediaPlayer.modelBank.tvList.setCell(0, 5, integerListCell2);
                }
                break;
            }
            case 8: {
                IntegerListCell integerListCell3;
                if (this.mediaPlayer.modelBank.avList.getLength() == 0) {
                    if (value && this.mediaPlayer.config.isSourceInstalled(8) && this.mediaPlayer.modelBank.avList.getLength() == 0) {
                        final ListCell[] row = new ListCell[8];
                        row[0] = new IntegerListCell(0);
                        row[1] = new TextListCell("AV-In");
                        row[2] = new IntegerListCell(6);
                        row[3] = new IntegerListCell(2);
                        row[4] = new IntegerListCell(1);
                        row[5] = new IntegerListCell(1);
                        row[6] = new IntegerListCell(0);
                        row[7] = new IntegerListCell(0);
                        this.mediaPlayer.modelBank.avList.addRow(row);
                        if (this.activeSource == 8) {
                            this.mediaPlayer.modelBank.avList.setSelected(0);
                        }
                    }
                }
                else {
                    integerListCell3 = (IntegerListCell)this.mediaPlayer.modelBank.avList.getCell(0, 5);
                    integerListCell3.setValue(value ? 1 : 0);
                    this.mediaPlayer.modelBank.avList.setCell(0, 5, integerListCell3);
                }
                break;
            }
        }
    }
    
    public boolean activateSource(final int activeSource) {
        if (activeSource == -1) {
            this.logger.main.log(10000, 131265);
            return false;
        }
        if (activeSource == this.activeSource) {
            return true;
        }
        if (!this.mediaPlayer.config.isSourceInstalled(activeSource)) {
            this.logger.main.log(10000, 131266, activeSource);
            return false;
        }
        if (!this.isSourceInitialised(activeSource)) {
            this.logger.main.log(100000, 131267, activeSource);
            return false;
        }
        this.sourceList[this.activeSource].deactivate();
        this.unmarkActiveSource();
        if (activeSource == 12) {
            this.sourceBefore = this.activeSource;
        } else {
            this.byPhone = false;
            this.tunerBefore = false;
        }
        this.activeSource = activeSource;
        this.mediaPlayer.modelBank.sourceChoice.setValue(this.activeSource);
        switch (this.activeSource) {
            case 0:
            case 1: {
                this.mediaPlayer.modelBank.sourceLabel.setText("CD");
                break;
            }
            case 2:
            case 3: {
                this.mediaPlayer.modelBank.sourceLabel.setText("DVD");
                break;
            }
            case 4: {
                this.mediaPlayer.modelBank.sourceLabel.setText("MD");
                break;
            }
            case 5: {
                this.mediaPlayer.modelBank.sourceLabel.setText("SD Card");
                break;
            }
            case 6: {
                this.mediaPlayer.modelBank.sourceLabel.setText("Jukebox");
                break;
            }
            case 10: {
                this.mediaPlayer.modelBank.sourceLabel.setText("USB");
                break;
            }
            case 7: {
                this.mediaPlayer.modelBank.sourceLabel.setText("TV");
                break;
            }
            case 8: {
                this.mediaPlayer.modelBank.sourceLabel.setText("AV");
                break;
            }
            case 9: {
                this.mediaPlayer.modelBank.sourceLabel.setText("external Audio");
                break;
            }
            case 11: {
                this.mediaPlayer.modelBank.sourceLabel.setText("BT");
                break;
            }
            case 12: {
                this.mediaPlayer.modelBank.sourceLabel.setText("Android Auto");
                break;
            }
            default:
        }
        this.sourceList[this.activeSource].activate();
        this.markActiveSource();
        this.sourceListGroup.flush();
        this.mediaPlayer.audioMgr.releaseTA();
        this.covered = this.fallback;
        this.mediaAwaited = false;
        if (!this.fallback) {
            this.mediaPlayer.storage.storeSetting(0, this.activeSource);
            this.mediaPlayer.storage.flush();
        }
        AndroidAutoLink.sourceChanged();
        return true;
    }
    
    void reactivateSourceAudio() {
        if (this.activeSource == -1) {
            this.activeSource = this.getNextSource(this.activeSource, false);
            if (this.activeSource == -1) {
                this.logger.main.log(100000, 131268);
                return;
            }
        }
        if (!this.sourceList[this.activeSource].activateAudio()) {
            if (!this.sourceList[this.activeSource].isStartUpFinished()) {
                this.startUpUnfinished = true;
                this.sourceList[this.activeSource].establishAudio();
            }
            else {
                this.activateNextSource();
            }
        }
        this.lastSource();
    }
    
    void reactivateSource() {
        if (this.activeSource == -1) {
            this.activeSource = this.getNextSource(this.activeSource, false);
            if (this.activeSource == -1) {
                this.logger.main.log(100000, 131268);
                return;
            }
        }
        if (!this.sourceList[this.activeSource].activate()) {
            if (!this.sourceList[this.activeSource].isStartUpFinished()) {
                this.startUpUnfinished = true;
                this.sourceList[this.activeSource].establishAudio();
            }
            else {
                this.activateNextSource();
            }
        }
        else {
            this.markActiveSource();
        }
        this.lastSource();
    }
    
    private void activateNextSource() {
        this.activateSource(this.getNextSource(this.activeSource, false));
    }
    
    private int getNextSource(final int n, final boolean b) {
        int n2 = n;
        int n3 = 0;
        for (int n4 = 0; n4 < 13 && n3 == 0; ++n4) {
            switch (n2) {
                case 6: {
                    n2 = 5;
                    break;
                }
                case 5: {
                    n2 = 2;
                    break;
                }
                case 2: {
                    n2 = 0;
                    break;
                }
                case 0: {
                    n2 = 3;
                    break;
                }
                case 3: {
                    n2 = 1;
                    break;
                }
                case 1: {
                    n2 = 4;
                    break;
                }
                case 4: {
                    n2 = 9;
                    break;
                }
                case 9: {
                    n2 = 10;
                    break;
                }
                case 10: {
                    n2 = 11;
                    break;
                }
                case 11: {
                    n2 = 12;
                    break;
                }
                case 12: {
                    n2 = (b ? 6 : 7);
                    break;
                }
                case 7: {
                    n2 = (b ? 6 : 8);
                    break;
                }
                case 8: {
                    n2 = 6;
                    break;
                }
                default: {
                    n2 = 2;
                    break;
                }
            }
            if (this.isSourceSelectable(n2)) {
                n3 = 1;
            }
        }
        if (n3 != 0) {
            return n2;
        }
        return -1;
    }
    
    private int getPrevSource(final int n, final boolean b) {
        int n2 = n;
        int n3 = 0;
        for (int n4 = 0; n4 < 13 && n3 == 0; ++n4) {
            switch (n2) {
                case 7: {
                    n2 = (b ? 12 : 8);
                    break;
                }
                case 6: {
                    n2 = (b ? 12 : 7);
                    break;
                }
                case 5: {
                    n2 = 6;
                    break;
                }
                case 2: {
                    n2 = 5;
                    break;
                }
                case 0: {
                    n2 = 2;
                    break;
                }
                case 3: {
                    n2 = 0;
                    break;
                }
                case 1: {
                    n2 = 3;
                    break;
                }
                case 4: {
                    n2 = 1;
                    break;
                }
                case 9: {
                    n2 = 4;
                    break;
                }
                case 10: {
                    n2 = 9;
                    break;
                }
                case 11: {
                    n2 = 10;
                    break;
                }
                case 12: {
                    n2 = 11;
                    break;
                }
                case 8: {
                    n2 = 12;
                    break;
                }
                default: {
                    n2 = 2;
                    break;
                }
            }
            if (this.isSourceSelectable(n2)) {
                n3 = 1;
            }
        }
        if (n3 != 0) {
            return n2;
        }
        return -1;
    }
    
    boolean nextMedia() {
        if (this.isMediaChanger(this.activeSource)) {
            final MediaChanger mediaChanger = (MediaChanger)this.sourceList[this.activeSource];
            final int changerID = mediaChanger.getChangerID();
            for (int slots = mediaChanger.slots(), i = mediaChanger.getActiveMedia() + 1; i < slots; ++i) {
                if (this.mediaCtrl.isReadable(mediaChanger.getChangerID(), i)) {
                    return this.mediaCtrl.setMedia(changerID, i);
                }
            }
        }
        int n = this.getNextSource(this.activeSource, true);
        for (int n2 = 0; n != -1 && n2 < 13; ++n2) {
            if (this.isMediaChanger(n)) {
                final MediaChanger mediaChanger2 = (MediaChanger)this.sourceList[n];
                final int changerID2 = mediaChanger2.getChangerID();
                for (int slots2 = mediaChanger2.slots(), j = 0; j < slots2; ++j) {
                    if (this.mediaCtrl.isReadable(mediaChanger2.getChangerID(), j)) {
                        return this.mediaCtrl.setMedia(changerID2, j);
                    }
                }
                n = this.getNextSource(n, true);
            }
            else {
                return this.activateSource(n);
            }
        }
        return false;
    }
    
    boolean prevMedia() {
        if (this.isMediaChanger(this.activeSource)) {
            MediaChanger mediaChanger = (MediaChanger)((Object)this.sourceList[this.activeSource]);
            int n = mediaChanger.getChangerID();
            for (int i = mediaChanger.getActiveMedia() - 1; i >= 0; --i) {
                if (this.mediaCtrl.isReadable(mediaChanger.getChangerID(), i)) {
                    return this.mediaCtrl.setMedia(n, i);
                }
            }
        }
        int n2 = this.getPrevSource(this.activeSource, true);
        for (int n = 0; n2 != -1 && n < 13; ++n) {
            if (this.isMediaChanger(n2)) {
                MediaChanger mediaChanger = (MediaChanger)((Object)this.sourceList[n2]);
                int n4 = mediaChanger.getChangerID();
                int n3;
                for (int i = n3 = mediaChanger.slots() - 1; i >= 0; --i) {
                    if (this.mediaCtrl.isReadable(mediaChanger.getChangerID(), i)) {
                        return this.mediaCtrl.setMedia(n4, i);
                    }
                }
                n2 = this.getPrevSource(n2, true);
            } else {
                return this.activateSource(n2);
            }
        }
        return false;
    }
    
    void toggleMedia() {
        this.toggleTimer.restart();
        int n = 0;
        if (this.toggleSource == -1) {
            this.toggleSource = this.getActiveSourceType();
            if (this.isMediaChanger(this.toggleSource)) {
                this.toggleMedia = ((MediaChanger)this.sourceList[this.toggleSource]).getActiveMedia();
            }
        }
        if (this.isMediaChanger(this.toggleSource)) {
            final MediaChanger mediaChanger = (MediaChanger)this.sourceList[this.toggleSource];
            final int slots = mediaChanger.slots();
            ++this.toggleMedia;
            if (this.toggleMedia == slots) {
                this.toggleMedia = -1;
            }
            else {
                for (int i = this.toggleMedia; i < slots; ++i) {
                    this.toggleMedia = -1;
                    if (this.mediaCtrl.isReadable(mediaChanger.getChangerID(), i)) {
                        this.toggleMedia = i;
                        n = mediaChanger.getMediaType(this.toggleMedia);
                        break;
                    }
                }
            }
        }
        if (this.toggleMedia == -1) {
            this.toggleSource = this.getNextSource(this.toggleSource, false);
            this.toggleMedia = -1;
            n = 0;
            for (int n2 = 0; this.toggleSource != -1 && n2 < 13 && this.isMediaChanger(this.toggleSource); ++n2) {
                final MediaChanger mediaChanger2 = (MediaChanger)this.sourceList[this.toggleSource];
                final int slots2 = mediaChanger2.slots();
                this.toggleMedia = -1;
                for (int j = 0; j < slots2; ++j) {
                    if (this.mediaCtrl.isReadable(mediaChanger2.getChangerID(), j)) {
                        this.toggleMedia = j;
                        n = mediaChanger2.getMediaType(this.toggleMedia);
                        break;
                    }
                }
                if (this.toggleMedia == -1) {
                    this.toggleSource = this.getNextSource(this.toggleSource, false);
                    n = 0;
                }
            }
        }
        final int sourceIcon = AbstractMediaSource.getSourceIcon(this.toggleSource, this.toggleMedia, n);
        this.mediaPlayer.modelBank.toggleSourceIconChoice.setValue(sourceIcon);
    }
    
    private boolean isMediaChanger(final int n) {
        switch (n) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 9:
            case 10: {
                return true;
            }
            default: {
                return false;
            }
        }
    }
    
    public MediaSource getActiveSource() {
        if (this.activeSource == -1) {
            return null;
        }
        return this.sourceList[this.activeSource];
    }
    
    public int getActiveSourceType() {
        return this.activeSource;
    }
    
    void markActiveSource() {
        switch (this.activeSource) {
            case 6: {
                if (this.mediaPlayer.modelBank.hddList.getLength() > 0) {
                    this.mediaPlayer.modelBank.hddList.setSelected(0);
                }
                this.updateActiveSourceInfo();
                break;
            }
            case 7: {
                if (this.mediaPlayer.modelBank.tvList.getLength() > 0) {
                    this.mediaPlayer.modelBank.tvList.setSelected(0);
                    break;
                }
                break;
            }
            case 8: {
                if (this.mediaPlayer.modelBank.avList.getLength() > 0) {
                    this.mediaPlayer.modelBank.avList.setSelected(0);
                    break;
                }
                break;
            }
            default:
        }
        this.mediaPlayer.combiHandler.updateTitleLines();
    }
    
    public void unmarkActiveSource() {
        switch (this.activeSource) {
            case 0: {
                this.mediaPlayer.modelBank.cdDriveDiscList.setSelected(-1);
                break;
            }
            case 1: {
                this.mediaPlayer.modelBank.cdChangerDiscList.setSelected(-1);
                break;
            }
            case 2: {
                this.mediaPlayer.modelBank.dvdDriveDiscList.setSelected(-1);
                break;
            }
            case 3: {
                this.mediaPlayer.modelBank.dvdChangerDiscList.setSelected(-1);
                break;
            }
            case 4: {
                break;
            }
            case 6: {
                this.mediaPlayer.modelBank.hddList.setSelected(-1);
                break;
            }
            case 5: {
                this.mediaPlayer.modelBank.sdCardList.setSelected(-1);
                break;
            }
            case 10: {
                this.mediaPlayer.modelBank.usbDeviceList.setSelected(-1);
                break;
            }
            case 9: {
                this.mediaPlayer.modelBank.auxDevicesList.setSelected(-1);
                break;
            }
            case 7: {
                this.mediaPlayer.modelBank.tvList.setSelected(-1);
                break;
            }
            case 8: {
                this.mediaPlayer.modelBank.avList.setSelected(-1);
                break;
            }
            case 11: {
                this.mediaPlayer.modelBank.btDevicesList.setSelected(-1);
                break;
            }
            case 12: {
                this.mediaPlayer.modelBank.aaDevicesList.setSelected(-1);
                break;
            }
            default:
        }
    }
    
    public void updateActiveSourceInfo() {
        switch (this.activeSource) {
            case 7:
            case 8: {
                break;
            }
            case 6: {
                final String mediaTypeName = MediaSlot.getMediaTypeName(11);
                this.mediaPlayer.modelBank.discNameLabel.setText(mediaTypeName);
                this.mediaPlayer.modelBank.mediaNameLabel.setText(mediaTypeName);
                this.mediaPlayer.modelBank.mediaNameAvailableChoice.setValue(0);
                break;
            }
            default: {
                this.mediaCtrl.updateActiveMediaInfo();
                break;
            }
        }
    }
    
    private void loadSource(final int n) {
        MediaSource mediaSource = null;
        synchronized (this.sourceList) {
            if (this.sourceList[n] != null) {
                return;
            }
            this.logger.main.log(10000000, 131269, n);
            switch (n) {
                case 0:
                    final DiscPlayerSource discPlayerSource = new DiscPlayerSource(this.mediaPlayer, n, "CD drive", 3);
                    mediaSource = discPlayerSource;
                    this.sourceList[n] = discPlayerSource;
                    this.mediaCtrl.addChanger(discPlayerSource);
                    break;
                case 1:
                    final DiscPlayerSource discPlayerSource2 = new DiscPlayerSource(this.mediaPlayer, n, "CD Changer", 1);
                    mediaSource = discPlayerSource2;
                    this.sourceList[n] = discPlayerSource2;
                    this.mediaCtrl.addChanger(discPlayerSource2);
                    break;
                case 2:
                    final DiscPlayerSource discPlayerSource3 = new DiscPlayerSource(this.mediaPlayer, n, "DVD drive", 2);
                    mediaSource = discPlayerSource3;
                    this.sourceList[n] = discPlayerSource3;
                    this.mediaCtrl.addChanger(discPlayerSource3);
                    break;
                case 3:
                    final DiscPlayerSource discPlayerSource4 = new DiscPlayerSource(this.mediaPlayer, n, "DVD Changer", 0);
                    mediaSource = discPlayerSource4;
                    this.sourceList[n] = discPlayerSource4;
                    this.mediaCtrl.addChanger(discPlayerSource4);
                    break;
                case 4:
                    return;
                case 5:
                    final SDCardSource sdCardSource = new SDCardSource(this.mediaPlayer);
                    mediaSource = sdCardSource;
                    this.sourceList[n] = sdCardSource;
                    this.mediaCtrl.addChanger(sdCardSource);
                    break;
                case 10:
                    final ExternalSource externalSource = new ExternalSource(this.mediaPlayer, n, "USB", 6);
                    mediaSource = externalSource;
                    this.sourceList[n] = externalSource;
                    this.mediaCtrl.addChanger(externalSource);
                    break;
                case 6:
                    final HDDSource newHDDSource = new HDDSource(this.mediaPlayer);
                    mediaSource = newHDDSource;
                    this.sourceList[n] = newHDDSource;
                    break;
                case 7:
                    final TVTunerSource newTVTunerSource = new TVTunerSource(this.mediaPlayer);
                    mediaSource = newTVTunerSource;
                    this.sourceList[n] = newTVTunerSource;
                    break;
                case 8:
                    final AVSource newAVSource = new AVSource(this.mediaPlayer);
                    mediaSource = newAVSource;
                    this.sourceList[n] = newAVSource;
                    break;
                case 9:
                    final ExternalSource externalSource2 = new ExternalSource(this.mediaPlayer, n, "AUX in", 7);
                    mediaSource = externalSource2;
                    this.sourceList[n] = externalSource2;
                    this.mediaCtrl.addChanger(externalSource2);
                    break;
                case 11:
                    final ExternalSource externalSource3 = new ExternalSource(this.mediaPlayer, n, "Bluetooth", 8);
                    mediaSource = externalSource3;
                    this.sourceList[n] = externalSource3;
                    this.mediaCtrl.addChanger(externalSource3);
                    break;
                case 12:
                    final ExternalSource externalSource4 = new ExternalSource(this.mediaPlayer, n, "Android Auto", 9);
                    mediaSource = externalSource4;
                    this.sourceList[n] = externalSource4;
                    this.mediaCtrl.addChanger(externalSource4);
                    break;
                default:
                    this.logger.main.log(10000, 131270, n);
                    return;
            }
        }
        mediaSource.initDSIListeners(this.mediaPlayer.serviceMgr);
    }
    
    boolean sourceEmptied(int n) {
        boolean bl2 = this.filled;
        this.filled = false;
        if (!bl2 || n != this.activeSource || !this.sourceList[n].isStartUpFinished()) {
            return false;
        }
        this.note("source " + n + " lost its media");
        this.fallback = true;
        boolean bl = this.leaveSource(n);
        this.fallback = false;
        return bl;
    }

    private boolean isSourceSelectable(int n) {
        if (!this.isSourceInitialised(n)) {
            return false;
        }
        if (n == 11 && !ExternalSource.isA2dpConnected()) {
            return false;
        }
        return n != 12 || this.sourceList[n].isLoaded();
    }

    boolean isSourceInitialised(int n) {
        MediaSource mediaSource = this.sourceList[n];
        if (mediaSource == null) {
            return false;
        }
        return mediaSource.isInitialised();
    }
    
    public MediaSource getSource(final int n) {
        return this.sourceList[n];
    }
    
    private class TimerEventListener implements TimerListener
    {
        public void cancelTimer(final Timer timer) {
        }
        
        public void fireTimer(final Timer timer) {
            if (timer == SourceController.this.audioTimer) {
                SourceController.this.audioAfterWait("is not ready after 15 s");
            }
            else if (timer == SourceController.this.phoneTimer) {
                if (SourceController.this.radioWant) {
                    SourceController.this.radioWant = false;
                    SourceController.this.radioTakes();
                }
                if (SourceController.this.keyWant) {
                    SourceController.this.keyWant = false;
                    SourceController.this.keyPlays();
                }
                if (SourceController.this.playsWant) {
                    SourceController.this.playsWant = false;
                    if (SourceController.this.ahead && SourceController.this.audioWaits) {
                        SourceController.this.audioAfterWait("plays");
                    }
                }
                int n = phoneWant;
                phoneWant = -1;
                if (n == 1) {
                    SourceController.this.phonePlays();
                } else if (n == 0) {
                    SourceController.this.phoneReleased();
                }
            }
            else if (timer == SourceController.this.toggleTimer) {
                SourceController.this.logger.main.log(1000000, 131271);
                if (SourceController.this.isMediaChanger(SourceController.this.toggleSource)) {
                    final MediaChanger mediaChanger = (MediaChanger)SourceController.this.sourceList[SourceController.this.toggleSource];
                    SourceController.this.mediaCtrl.setMedia(mediaChanger.getChangerID(), SourceController.this.toggleMedia);
                }
                else {
                    SourceController.this.activateSource(SourceController.this.toggleSource);
                }
                SourceController.this.logger.sm.log(1000000, 131272);
                ATIPServices.getHMIService().fireSMEvent(0, 20120);
                SourceController.this.toggleSource = -1;
                SourceController.this.toggleMedia = 0;
            }
            else {
                SourceController.this.logger.main.log(1000, 131273, timer.getName());
            }
        }
    }
    
    private class ModelListener implements ListListener, ChoiceListener
    {
        public void keyPressed(final int n) {
        }
        
        public void keyTyped(final int n) {
        }
        
        public void keyReleased(final int n) {
        }
        
        public void itemFocused(final int n, final int n2, final int n3) {
        }
        
        public void itemSelected(final int n, final int value, final int n2) {
            SourceController.this.logger.hmi.log(10000000, 131274, value, n);
            SourceController.this.mediaPlayer.modelBank.activeMediaChangingChoice.setStatus(1);
            switch (n) {
                case 20106: {
                    if (value == 0) {
                        if (SourceController.this.getActiveSourceType() != 6) {
                            if (SourceController.this.activateSource(6)) {
                                SourceController.this.mediaPlayer.contentMgr.setMixState(false);
                                SourceController.this.mediaPlayer.audioMgr.demute();
                                SourceController.this.logger.sm.log(1000000, "[Media Controller] trigger event of HDD list", n);
                                SourceController.this.mediaPlayer.modelBank.hddList.fireEvent(0);
                                SourceController.this.updateActiveSourceInfo();
                            }
                        }
                        else {
                            SourceController.this.mediaPlayer.audioMgr.demute();
                            SourceController.this.logger.sm.log(1000000, "[Media Controller] trigger event of HDD list", n);
                            SourceController.this.mediaPlayer.modelBank.hddList.fireEvent(0);
                        }
                    }
                    else {
                        SourceController.this.logger.hmi.log(10000, 131275, n, value);
                    }
                    break;
                }
                case 20182: {
                    if (value == 0) {
                        if (SourceController.this.activateSource(7)) {
                            SourceController.this.mediaPlayer.audioMgr.demute();
                            SourceController.this.mediaPlayer.modelBank.tvList.fireEvent(0);
                        }
                    }
                    else {
                        SourceController.this.logger.hmi.log(10000, 131275, n, value);
                    }
                    break;
                }
                case 20008: {
                    if (value == 0) {
                        if (SourceController.this.activateSource(8)) {
                            SourceController.this.mediaPlayer.audioMgr.demute();
                            SourceController.this.mediaPlayer.modelBank.avList.fireEvent(0);
                        }
                    }
                    else {
                        SourceController.this.logger.hmi.log(10000, 131275, n, value);
                    }
                    break;
                }
                case 20167: {
                    if (SourceController.this.activateSource(value)) {
                        SourceController.this.mediaPlayer.modelBank.sourceChoice.fireEvent(0);
                        break;
                    }
                    break;
                }
                case 20371: {
                    if (SourceController.this.mediaPlayer.modelBank.schleuterSourceList.getLength() != 0) {
                        final IntegerListCell integerListCell = (IntegerListCell)SourceController.this.mediaPlayer.modelBank.schleuterSourceList.getCell(0, 0);
                        if (integerListCell != null && integerListCell.getValue() == 1) {
                            SourceController.this.mediaPlayer.modelBank.schleuterSourceList.fireEvent(0);
                        }
                    }
                    break;
                }
                case 20372: {
                    SourceController.this.mediaPlayer.modelBank.schleuterDisplayModeChoice.setValue(value);
                    break;
                }
                default: {
                    SourceController.this.logger.hmi.log(100000, 131141, n);
                    break;
                }
            }
        }
        
        public void itemReleased(final int n, final int n2, final int n3) {
        }
    }
}
