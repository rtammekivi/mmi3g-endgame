/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.tghu.tone.app.ATIPServices;
import de.audi.tghu.tone.app.ToneAppFull;

public class InputGainOffsetHandler
implements RangeListener {
    private final ToneAppFull tone;
    private final RangeModelApp mediaAuxLevelRange;
    private int activeConnection = 0;

    InputGainOffsetHandler(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
        this.mediaAuxLevelRange = ATIPServices.getSystemModelBank().mediaToneAuxLevelRange;
        this.mediaAuxLevelRange.setRangeListener(this);
    }

    void setActiveConnection(int n) {
        this.tone.logger.app.log(10000000, 655572, (long)n);
        if (n != this.activeConnection) {
            this.activeConnection = n;
            this.tone.dsi.getInputGainOffsetRange(n);
            this.tone.dsi.getInputGainOffset(n);
        }
    }

    void updateLimits(int n, int n2, int n3) {
        this.tone.logger.app.log(10000000, 655573, (long)n, (long)n2, (long)n3);
        if (this.isValid(n, "updateLimits")) {
            this.mediaAuxLevelRange.setLimits(n2, n3, 1);
        }
    }

    void updateValue(int n, int n2) {
        this.tone.logger.app.log(10000000, 655574, (long)n, (long)n2);
        if (this.isValid(n, "updateValue")) {
            this.mediaAuxLevelRange.setValue(n2);
        }
    }

    public void decrement(int n, int n2) {
        this.tone.logger.hmi.log(10000000, 655575, (long)n, (long)n2);
        this.tone.dsi.setInputGainOffset(this.activeConnection, this.mediaAuxLevelRange.getValue() - n2);
    }

    public void increment(int n, int n2) {
        this.tone.logger.hmi.log(10000000, 655576, (long)n, (long)n2);
        this.tone.dsi.setInputGainOffset(this.activeConnection, this.mediaAuxLevelRange.getValue() + n2);
    }

    public void keyTyped(int n) {
        this.tone.logger.hmi.log(10000000, 655577, (long)n);
        this.mediaAuxLevelRange.fireEvent(0);
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    private boolean isValid(int n, String string) {
        if (n == this.activeConnection) {
            return true;
        }
        this.tone.logger.app.log(100000, "InputGainOffsetHandler.%1() --> conn:%2 != active:%3", (Object)string, (long)n, (long)this.activeConnection);
        return false;
    }
}

