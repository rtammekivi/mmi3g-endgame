/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.hmi.model.RangeListener;
import de.audi.tghu.media.app.tvbroadcast.TVContent;

public class VideoTextController
implements RangeListener {
    private final TVContent tv;
    private int terminalMode = 1;

    VideoTextController(TVContent tVContent) {
        this.tv = tVContent;
        this.tv.modelBank.tvVideoTextRange.setLimits(-100, 100, 1);
        this.tv.modelBank.tvVideoTextRange.setRangeListener(this);
    }

    void updateTerminalMode(int n) {
        this.terminalMode = n;
    }

    private boolean isVideotextActive() {
        if (this.terminalMode == 2) {
            return true;
        }
        this.tv.logger.main.log(100000, 132158, (long)this.terminalMode);
        return false;
    }

    public void decrement(int n, int n2) {
        this.tv.logger.hmi.log(10000000, 132159, (long)n2);
        if (this.isVideotextActive()) {
            this.tv.dsi.incMoved(-n2);
        }
    }

    public void increment(int n, int n2) {
        this.tv.logger.hmi.log(10000000, 132160, (long)n2);
        if (this.isVideotextActive()) {
            this.tv.dsi.incMoved(n2);
        }
    }

    public void keyPressed(int n) {
        this.tv.logger.hmi.log(10000000, 132161);
        if (this.isVideotextActive()) {
            this.tv.dsi.keyPressed(64, 2);
        }
    }

    public void keyReleased(int n) {
        this.tv.logger.hmi.log(10000000, 132162);
        if (this.isVideotextActive()) {
            this.tv.dsi.keyPressed(64, 1);
        }
    }

    public void keyTyped(int n) {
    }
}

