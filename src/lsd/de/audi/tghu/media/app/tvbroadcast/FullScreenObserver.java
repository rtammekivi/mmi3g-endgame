/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.hmi.model.RangeListener;
import de.audi.tghu.media.app.tvbroadcast.TVContent;

public class FullScreenObserver
implements RangeListener {
    private final TVContent tv;

    FullScreenObserver(TVContent tVContent) {
        this.tv = tVContent;
        this.tv.modelBank.tvPlayUserActionRange.setLimits(-10, 10, 1);
        this.tv.modelBank.tvPlayUserActionRange.setRangeListener(this);
    }

    void leaveFullScreenMode() {
        this.tv.modelBank.tvPlayUserActionRange.fireEvent(0);
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        this.tv.logger.hmi.log(10000000, 132186);
        this.leaveFullScreenMode();
    }

    public void decrement(int n, int n2) {
        this.tv.logger.hmi.log(10000000, 132187);
        this.leaveFullScreenMode();
    }

    public void increment(int n, int n2) {
        this.tv.logger.hmi.log(10000000, 132188);
        this.leaveFullScreenMode();
    }
}

