/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.tvbroadcast.ServiceList;
import de.audi.tghu.media.app.tvbroadcast.TVContent;

public class TVFullscreenTimer
implements TimerListener {
    private final Timer timer;
    private final ServiceList serviceList;
    private final TVContent tv;

    TVFullscreenTimer(TVContent tVContent, ServiceList serviceList) {
        this.tv = tVContent;
        this.serviceList = serviceList;
        this.timer = new Timer("TVFullscreenTimer", 5, this.tv.logger.timer, this, 7000L, true);
    }

    void start() {
        this.timer.restart();
    }

    void stop() {
        this.timer.cancel();
    }

    public void fireTimer(Timer timer) {
        boolean bl;
        bl = this.tv.modelBank.videoDisabledChoice.getValue() != 1;
        if (bl) {
            this.serviceList.switchToFullScreen();
        }
    }

    public void cancelTimer(Timer timer) {
    }
}

