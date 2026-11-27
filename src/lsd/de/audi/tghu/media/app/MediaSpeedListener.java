/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.display.DisplayManager;

public class MediaSpeedListener
implements SpeedThresholdListener {
    private static final String DISABLE_PROPERTY = "media.disable.velocity.threshold";
    private static final int FULLSCREEN_ALLOWED = 0;
    private static final int FULLSCREEN_FORBIDDEN = 1;
    private final MediaPlayer mediaPlayer;
    private final DisplayManager displaySettings;
    private final ChoiceModelApp fullscreen;
    private final ChoiceModelApp tvContext;
    private final ChoiceModelApp videoContext;
    private final ChoiceModelApp dvdContext;
    private final ChoiceModelApp dataContext;
    private final boolean velocityThresholdEnabled = !Boolean.getBoolean("media.disable.velocity.threshold");
    private boolean drivingTooFast = false;
    private boolean dataVideoActive = false;

    public MediaSpeedListener(MediaPlayer mediaPlayer) {
        this.mediaPlayer = mediaPlayer;
        MediaModelBank mediaModelBank = mediaPlayer.getModelBank();
        this.displaySettings = mediaPlayer.getDisplayManager();
        this.fullscreen = mediaModelBank.videoDisabledChoice;
        this.tvContext = mediaModelBank.tvDisplayContextChoice;
        this.videoContext = mediaModelBank.videoFullscreenDisplayContextChoice;
        this.dvdContext = mediaModelBank.displayContextDvdHMIChoice;
        this.dataContext = mediaModelBank.mediaDisplayContextChoice;
        this.enableTvDvdVideoContexts();
    }

    public void belowLowerThreshold() {
        this.mediaPlayer.logger.main.log(10000000, 131348);
        this.drivingTooFast = false;
        this.enableTvDvdVideoContexts();
    }

    public void exceedsUpperThreshold() {
        this.mediaPlayer.logger.main.log(10000000, 131349);
        this.drivingTooFast = true;
        if (this.velocityThresholdEnabled) {
            this.updateVideoFullscreenContext();
            this.tvContext.setValue(0);
            this.dvdContext.setValue(0);
            this.dataContext.setValue(0);
            this.displaySettings.setActiveDisplayContexts(0, 0);
        } else {
            this.mediaPlayer.logger.main.log(1000000, 131350, (Object)DISABLE_PROPERTY, (Object)String.valueOf(Boolean.getBoolean(DISABLE_PROPERTY)));
        }
    }

    public void setDataVideoMode(boolean bl) {
        this.dataVideoActive = bl;
    }

    public int getActiveDataVideoContext() {
        if (this.drivingTooFast) {
            return 0;
        }
        return this.dataVideoActive ? 5 : 0;
    }

    public void updateVideoFullscreenContext() {
        int n;
        int n2;
        if (!this.drivingTooFast) {
            n2 = 0;
            n = 5;
        } else {
            n2 = 1;
            n = 0;
        }
        this.videoContext.setValue(n);
        this.fullscreen.setValue(n2);
    }

    private void enableTvDvdVideoContexts() {
        this.updateVideoFullscreenContext();
        this.tvContext.setValue(3);
        this.dvdContext.setValue(5);
        this.dataContext.setValue(this.getActiveDataVideoContext());
        this.displaySettings.setActiveDisplayContexts(3, 5);
    }
}

