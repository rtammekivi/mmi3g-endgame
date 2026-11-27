/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.av;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.av.AVContentDSIListener;
import de.audi.tghu.media.app.av.AVFullscreenHandler;
import de.audi.tghu.media.app.av.AVSettings;
import de.audi.tghu.media.app.av.AVStorage;
import de.audi.tghu.media.app.source.AVSource;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.tvtuner.DSITVTuner;

public class AVContent
implements MediaContent,
ListListener {
    public static final boolean REGION_JAPAN = SysConst.getSysConst(29) == 3;
    public static final boolean REGION_CHINA = SysConst.getSysConst(29) == 2;
    public static final boolean REGION_ASIA = REGION_JAPAN || REGION_CHINA;
    static final byte INDEX_SOURCE_AV1 = 0;
    static final byte INDEX_SOURCE_AV2 = 1;
    final Logger logger;
    final MediaModelBank modelBank;
    final AVSettings settings;
    final AVStorage storage;
    final MediaPlayer mediaPlayer;
    private final AVFullscreenHandler fullscreenHandler;
    private final AVSource avSource;
    private boolean active = false;
    private int activeSource = 255;

    public AVContent(MediaPlayer mediaPlayer) {
        this.mediaPlayer = mediaPlayer;
        this.modelBank = mediaPlayer.getModelBank();
        this.logger = mediaPlayer.getLogger();
        this.fullscreenHandler = new AVFullscreenHandler(this);
        this.storage = new AVStorage(this, mediaPlayer.getStorage());
        this.settings = new AVSettings(this);
        this.avSource = (AVSource)mediaPlayer.sourceCtrl.getSource(8);
        this.avSource.setContentListener(new AVContentDSIListener(this));
        this.modelBank.avSourcesList.setListListener(this);
        this.modelBank.avSourcesList.setMaxRows(2);
        this.modelBank.avSourcesList.setMaxColumns(1);
        this.modelBank.avSourcesList.addRow(new TextListCell("AV1"));
        this.modelBank.avSourcesList.addRow(new TextListCell("AV2"));
        this.modelBank.avSourceLabel.setText("");
    }

    private void demute() {
        this.logger.av.log(10000000, 131500);
        this.mediaPlayer.getAudioManager().demute();
    }

    void setActiveSource(int n) {
        this.activeSource = n;
        this.storage.saveActiveAVSource(n);
        switch (n) {
            case 1: {
                if (this.active) {
                    this.mediaPlayer.getDisplayManager().setActiveVideoContext(2);
                }
                this.modelBank.avSourcesList.setSelected(0);
                this.modelBank.avSourceLabel.setText("1");
                this.settings.init(n);
                this.fullscreenHandler.startTimer();
                break;
            }
            case 2: {
                if (this.active) {
                    this.mediaPlayer.getDisplayManager().setActiveVideoContext(3);
                }
                this.modelBank.avSourcesList.setSelected(1);
                this.modelBank.avSourceLabel.setText("2");
                this.settings.init(n);
                this.fullscreenHandler.startTimer();
                break;
            }
            default:
        }
    }

    int getActiveSource() {
        return this.activeSource;
    }

    String getActiveSourceName() {
        return this.modelBank.avSourceLabel.getText();
    }

    DSITVTuner getDSI() {
        DSIBase dSIBase = this.avSource.getSourceDSI();
        if (dSIBase == null) {
            this.logger.av.log(1000000, 131501);
        }
        return (DSITVTuner)dSIBase;
    }

    void switchToFullScreen() {
        this.logger.av.log(10000000, 131502);
        this.modelBank.avSourcesList.fireEvent(0);
    }

    public String getContentName() {
        return "AV";
    }

    public int getContentType() {
        return 6;
    }

    public void setHMIVisible(int n, boolean bl) {
    }

    public void joinListCursors(int n) {
    }

    public ButtonListener getHardKeyListener() {
        return null;
    }

    public void activateAudio(MediaSource mediaSource) {
    }

    public void activate(MediaSource mediaSource) {
        try {
            this.logger.av.log(1000000, 131503);
            this.active = true;
        }
        catch (Exception exception) {
            this.logger.av.log(10000, exception);
        }
    }

    public void updateVolumelock() {
        this.logger.audio.log(1000000, 131504);
        this.mediaPlayer.getAudioManager().releaseVolumelock();
    }

    public void audioSuspended(int n) {
    }

    public void deactivate() {
        this.active = false;
    }

    public void resetData() {
    }

    public void resetSettings() {
        this.logger.av.log(10000000, 131505);
        try {
            this.storage.removeAVNorms();
            this.storage.removeVideoFormats();
            if (this.active) {
                this.getDSI().setAVNorm(this.activeSource, AVStorage.DEFAULT_AV_NORM);
                this.getDSI().setVideoFormat(2);
            }
        }
        catch (NullPointerException nullPointerException) {
            this.logger.av.log(10000, 131506);
        }
        catch (Exception exception) {
            this.logger.av.log(10000, 131507, (Throwable)exception);
        }
    }

    public void itemFocused(int n, int n2, int n3) {
        this.logger.av.log(10000000, 131508, (long)n, (long)n2);
        this.fullscreenHandler.startTimer();
    }

    public void itemSelected(int n, int n2, int n3) {
        this.logger.av.log(10000000, 131509, (long)n, (long)n2);
        this.fullscreenHandler.stopTimer();
        this.switchSource(n2);
        this.switchToFullScreen();
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void avListEntered() {
        block0 : switch (this.activeSource) {
            case 1: 
            case 2: {
                break;
            }
            default: {
                int n = this.storage.loadActiveAVSource();
                switch (n) {
                    case 1: {
                        this.switchSource(0);
                        break block0;
                    }
                    case 2: {
                        this.switchSource(1);
                        break block0;
                    }
                }
            }
        }
        this.fullscreenHandler.startTimer();
    }

    public void avListLeft() {
        this.fullscreenHandler.stopTimer();
    }

    public void setFullScreenMode(boolean bl) {
        if (bl) {
            ATIPServices.getHMIService().switchToDisplayContext(4, 0, 100, 0);
        } else {
            ATIPServices.getHMIService().switchToDisplayContext(0, 0, 100, 0);
        }
    }

    private void switchSource(int n) {
        DSITVTuner dSITVTuner = this.getDSI();
        if (dSITVTuner == null) {
            this.logger.av.log(100000, 131510);
            return;
        }
        try {
            switch (n) {
                case 0: {
                    this.demute();
                    this.logger.av.log(10000000, 131511);
                    dSITVTuner.switchSource(1);
                    break;
                }
                case 1: {
                    this.demute();
                    this.logger.av.log(10000000, 131512);
                    dSITVTuner.switchSource(2);
                    break;
                }
                default: {
                    this.logger.av.log(1000, 131513, (long)n);
                    break;
                }
            }
        }
        catch (Exception exception) {
            this.logger.av.log(10000, 131514, (Throwable)exception);
        }
    }

    public void disableControls() {
    }

    public void languageChanged(int n, String string) {
    }

    public void enableControls() {
    }

    public void initSettings() {
    }

    public void resetControls() {
    }

    public void audioAudible(int n) {
    }

    public void audioEstablished(int n) {
    }

    public void audioReleased(int n) {
    }

    public void audioResumed(int n) {
    }
}

