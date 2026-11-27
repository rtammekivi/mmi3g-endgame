/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tim;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.info.app.tim.AppTIMTuner;

public abstract class AbstractButtonEventHandler
implements TimerListener,
ButtonListener {
    static final long LONG_PRESS_TIME = 1500L;
    protected LogChannel logCh;
    private Timer timer;
    protected AppTIMTuner appTim;

    public AbstractButtonEventHandler(AppTIMTuner appTIMTuner, LogChannel logChannel) {
        this.appTim = appTIMTuner;
        this.logCh = logChannel;
        this.timer = new Timer(1500L, true, this);
    }

    protected abstract void longPressedStarted();

    protected abstract void longPressedFinished();

    protected abstract void shortPressed();

    public void cancelTimer(Timer timer) {
        this.logCh.log(10000000, 327911);
    }

    public void fireTimer(Timer timer) {
        this.logCh.log(10000000, 327912);
        this.longPressedStarted();
    }

    public void keyReleased(int n) {
        this.logCh.log(10000000, 327913);
        if (this.timer.isRunning()) {
            this.logCh.log(10000000, 327914);
            this.timer.cancel();
            this.shortPressed();
        } else {
            this.logCh.log(10000000, 327915);
            this.longPressedFinished();
        }
    }

    public void keyPressed(int n) {
        this.logCh.log(10000000, 327916);
        this.timer.restart();
    }

    public void keyTyped(int n) {
        this.logCh.log(10000000, 327917);
    }
}

