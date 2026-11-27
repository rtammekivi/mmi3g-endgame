/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.tvbroadcast.ServiceList;

public class LongPressedTimer
implements TimerListener {
    public static final int DELAY = 2000;
    private final Timer timer = new Timer(2000L, true, this);
    private final ServiceList serviceList;

    LongPressedTimer(ServiceList serviceList) {
        this.serviceList = serviceList;
    }

    void start() {
        this.timer.restart();
    }

    void switchScreen() {
        if (this.timer.isRunning()) {
            this.timer.cancel();
            this.serviceList.switchToFullScreen();
        }
    }

    public void fireTimer(Timer timer) {
        this.serviceList.switchToMemorySaveScreen();
    }

    public void cancelTimer(Timer timer) {
    }
}

