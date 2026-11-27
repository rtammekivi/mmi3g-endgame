/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.VMOptions;
import de.audi.tghu.media.app.video.VideoContent;

public class DVDMenuTimer
implements TimerListener {
    private static final String LABEL = "[MC Video] DVDMenuTimer";
    private final VideoContent vc;
    private final Timer timer;

    DVDMenuTimer(VideoContent videoContent) {
        this.vc = videoContent;
        this.timer = new Timer("DVDMenuTimer", 5, this.vc.logger.main, this, VMOptions.dvdMenuTimeoutMillis, true);
    }

    void start() {
        if (this.vc.isVehicleMoving()) {
            this.timer.restart();
            this.vc.mediaPlayer.speedListener.updateVideoFullscreenContext();
        }
    }

    void stop() {
        if (this.isRunning()) {
            this.timer.cancel();
        }
    }

    boolean isRunning() {
        boolean bl = this.timer.isRunning();
        this.vc.logger.main.log(10000000, 132380, bl, (Object)LABEL);
        return bl;
    }

    void updatePlaybackState(int n) {
        if (n != 10 && this.isRunning()) {
            this.timer.cancel();
        }
    }

    public void fireTimer(Timer timer) {
        this.vc.mediaPlayer.speedListener.updateVideoFullscreenContext();
    }

    public void cancelTimer(Timer timer) {
        this.vc.mediaPlayer.speedListener.updateVideoFullscreenContext();
    }
}

