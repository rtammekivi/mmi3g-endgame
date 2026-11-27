/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.source.TVTunerSource;
import de.audi.tghu.media.app.tvbroadcast.DSIHandler;
import de.audi.tghu.media.app.tvbroadcast.DynamicList;
import de.audi.tghu.media.app.tvbroadcast.EPG;
import de.audi.tghu.media.app.tvbroadcast.FullScreenObserver;
import de.audi.tghu.media.app.tvbroadcast.FunctionWheel;
import de.audi.tghu.media.app.tvbroadcast.HardKeyListener;
import de.audi.tghu.media.app.tvbroadcast.MemoryList;
import de.audi.tghu.media.app.tvbroadcast.OSD;
import de.audi.tghu.media.app.tvbroadcast.TVLogger;
import de.audi.tghu.media.app.tvbroadcast.TVTunerContentListener;
import de.audi.tghu.media.app.tvbroadcast.VideoTextController;
import de.audi.tghu.media.app.tvbroadcast.asia.TVAsia;
import de.audi.tghu.media.app.tvbroadcast.settings.TVSettings;
import de.audi.tghu.media.app.tvbroadcast.storage.TVStorage;
import org.dsi.ifc.tvtuner.DSITVTuner;

public class TVContent
implements MediaContent {
    public static final int SEARCH_NEXT_STATION = 0;
    public static final int SEARCH_PREVIOUS_STATION = 1;
    public final MemoryList memoryList;
    public final TVLogger logger;
    public final HardKeyListener hardKeyListener;
    public final DynamicList dynamicList;
    public final DSIHandler dsi;
    public final MediaModelBank modelBank;
    public final TVStorage storage;
    final FunctionWheel functionWheel;
    public final TVSettings settings;
    final MediaPlayer mediaPlayer;
    public final EPG epg;
    final OSD osd;
    final FullScreenObserver fullscreenObserver;
    final VideoTextController videoTextController;
    private int currentlyActiveSource = 255;
    private boolean hidingSpeedDisclaimer = false;
    private boolean active = false;
    private TVAsia tvAsia;

    public TVContent(MediaPlayer mediaPlayer) {
        this.mediaPlayer = mediaPlayer;
        this.modelBank = mediaPlayer.getModelBank();
        this.logger = new TVLogger();
        this.logger.main.log(10000000, 132116);
        this.dsi = new DSIHandler(this);
        this.storage = new TVStorage(mediaPlayer.getStorage(), this);
        if (TVAsia.REGION_ASIA) {
            this.tvAsia = new TVAsia(this);
            this.dynamicList = this.tvAsia.dynamicList;
        } else {
            this.dynamicList = new DynamicList(this);
        }
        this.memoryList = new MemoryList(this);
        this.functionWheel = new FunctionWheel(this);
        this.settings = new TVSettings(this);
        this.hardKeyListener = new HardKeyListener(this);
        this.osd = new OSD(this);
        this.epg = new EPG(this);
        this.fullscreenObserver = new FullScreenObserver(this);
        this.videoTextController = new VideoTextController(this);
        TVTunerSource tVTunerSource = (TVTunerSource)this.mediaPlayer.sourceCtrl.getSource(7);
        DSITVTuner dSITVTuner = (DSITVTuner)tVTunerSource.getSourceDSI();
        if (dSITVTuner != null) {
            this.dsi.registerDSI(dSITVTuner);
            tVTunerSource.setContentListener(new TVTunerContentListener(this));
        }
    }

    public TVAsia getTVAsia() {
        return this.tvAsia;
    }

    void demute() {
        this.logger.main.log(10000000, 132117);
        this.mediaPlayer.getAudioManager().demute();
    }

    public void sdsSearchStation(int n) {
        switch (n) {
            case 0: {
                this.logger.main.log(10000000, 132118);
                this.hardKeyListener.tuneNextStation();
                break;
            }
            case 1: {
                this.logger.main.log(10000000, 132119);
                this.hardKeyListener.tunePreviousStation();
                break;
            }
            default: {
                this.logger.main.log(10000, 132120, (long)n);
            }
        }
    }

    public void resetDisplaySettings() {
        this.logger.main.log(10000000, "TVContent.resetDisplaySettings()");
        this.mediaPlayer.getDisplayManager().setActiveVideoContext(5);
        this.dsi.setVideoFormat(2);
    }

    public void restoreDisplaySettings() {
        this.logger.main.log(10000000, "TVContent.restoreDisplaySettings()");
        this.mediaPlayer.getDisplayManager().setActiveVideoContext(1);
        this.dsi.setVideoFormat(this.storage.loadAspectRatio());
    }

    public void enableTeletext(boolean bl) {
        if (TVAsia.REGION_ASIA) {
            this.logger.main.log(1000000, "[ASIA-DEBUG] TVContent.enableTeletext( %1 )", bl);
            int n = bl ? 7 : 1;
            this.dsi.setTerminalMode(n, 1);
        } else {
            this.logger.main.log(10000000, 132121, bl);
            this.dsi.setTeletextMode(bl, this.settings.isTeletextZoomEnabled());
        }
    }

    public void enableEPG(boolean bl) {
        this.epg.enable(bl);
    }

    public void showOSD() {
        if (!this.hidingSpeedDisclaimer) {
            this.osd.show();
            this.hidingSpeedDisclaimer = false;
        } else {
            this.logger.main.log(10000000, 132122);
        }
    }

    public void speedDisclaimerLeft() {
        this.hidingSpeedDisclaimer = true;
    }

    public String getContentName() {
        return "TV";
    }

    public int getContentType() {
        return 5;
    }

    public void setHMIVisible(int n, boolean bl) {
        this.logger.hmi.log(1000000, 132123, bl, (long)n);
    }

    public void joinListCursors(int n) {
    }

    public ButtonListener getHardKeyListener() {
        return this.hardKeyListener;
    }

    public void activateAudio(MediaSource mediaSource) {
        this.logger.main.log(10000000, 132124, (Object)mediaSource);
        this.activate(mediaSource);
    }

    public void activate(MediaSource mediaSource) {
        this.logger.main.log(1000000, 132125, (Object)mediaSource);
        try {
            this.mediaPlayer.getDisplayManager().setActiveVideoContext(1);
            this.enableControls();
            this.dsi.selectTVSource();
            this.active = true;
        }
        catch (Exception exception) {
            this.deactivate();
            this.logger.main.log(10000, exception);
        }
    }

    public void audioAudible(int n) {
        this.logger.main.log(10000000, 132126, (long)n);
    }

    public void audioEstablished(int n) {
        this.logger.main.log(10000000, 132127, (long)n);
    }

    public void audioReleased(int n) {
        this.logger.main.log(10000000, 132128, (long)n);
    }

    public void audioResumed(int n) {
        this.logger.main.log(10000000, 132129, (long)n);
    }

    public void audioSuspended(int n) {
        this.logger.main.log(10000000, 132130, (long)n);
    }

    public void deactivate() {
        this.logger.main.log(10000000, 132131);
        this.disableControls();
        this.active = false;
    }

    public void disableControls() {
        this.logger.main.log(10000000, 132132);
        this.modelBank.controlsEnabledChoice.setValue(0);
    }

    public void enableControls() {
        this.logger.main.log(10000000, 132133);
        this.modelBank.controlsEnabledChoice.setValue(1);
    }

    public void initSettings() {
    }

    public void resetControls() {
        this.logger.main.log(10000000, 132134);
        this.modelBank.tvChangeChannelRange.setPressed(false);
    }

    public void resetData() {
    }

    public void resetSettings() {
        this.logger.main.log(10000000, 132135);
        try {
            this.dsi.setNormArea(127);
            this.memoryList.deleteAllStoredServices();
            this.settings.resetSettings();
        }
        catch (Exception exception) {
            this.logger.main.log(10000, 132136, (Throwable)exception);
        }
    }

    void setTunerState(int n) {
        switch (n) {
            case 1: 
            case 2: {
                break;
            }
            default:
        }
    }

    public boolean isActive() {
        return this.active;
    }

    void setActiveSource(int n) {
        this.currentlyActiveSource = n;
    }

    int getActiveSource() {
        return this.currentlyActiveSource;
    }

    public void updateVolumelock() {
        if (this.isActive()) {
            switch (this.modelBank.tvMuteStatusChoice.getValue()) {
                case 0: {
                    this.logger.main.log(1000000, 132138);
                    this.mediaPlayer.getAudioManager().releaseVolumelock();
                    break;
                }
                default: {
                    this.logger.main.log(1000000, 132137);
                    this.mediaPlayer.getAudioManager().requestVolumelock();
                    break;
                }
            }
        } else {
            this.logger.main.log(10000000, 132139);
        }
    }

    public void languageChanged(int n, String string) {
    }
}

