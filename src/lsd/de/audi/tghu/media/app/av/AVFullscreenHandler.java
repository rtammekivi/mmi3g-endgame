/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.av;

import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.av.AVContent;

public class AVFullscreenHandler
implements TimerListener,
RangeListener {
    private final Timer timer;
    private final AVContent av;

    AVFullscreenHandler(AVContent aVContent) {
        this.av = aVContent;
        this.av.modelBank.avPlayUserActionRange.setLimits(-10, 10, 1);
        this.av.modelBank.avPlayUserActionRange.setRangeListener(this);
        this.timer = new Timer("AVFullscreenTimer", 5, this.av.logger.av, this, 7000L, true);
    }

    void startTimer() {
        this.timer.restart();
    }

    void stopTimer() {
        this.timer.cancel();
    }

    public void fireTimer(Timer timer) {
        int n = this.av.getActiveSource();
        switch (n) {
            case 1: 
            case 2: {
                this.av.switchToFullScreen();
                break;
            }
            default: {
                this.av.logger.av.log(10000000, 131527, (long)n);
            }
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void decrement(int n, int n2) {
        this.av.modelBank.avPlayUserActionRange.fireEvent(0);
    }

    public void increment(int n, int n2) {
        this.av.modelBank.avPlayUserActionRange.fireEvent(0);
    }

    public void keyTyped(int n) {
        this.av.modelBank.avPlayUserActionRange.fireEvent(0);
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }
}

