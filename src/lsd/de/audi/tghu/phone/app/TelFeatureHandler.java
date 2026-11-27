/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.ModelAccess;

public class TelFeatureHandler {
    static final short[] features = new short[]{8, 64, 16, 128, 32, 1, 2, 129, 4, 0};
    private LogChannel app;
    private LogChannel phone;
    private short telFeat;

    TelFeatureHandler(LogChannel logChannel, LogChannel logChannel2) {
        this.app = logChannel;
        this.phone = logChannel2;
        this.app.log(10000000, 197700);
    }

    void updateTelFeat(short s, int n) {
        if (n != 1) {
            this.phone.log(10000000, 197701, (long)n);
            return;
        }
        this.phone.log(10000000, 197702, (long)s);
        this.telFeat = s;
        this.phone.log(10000000, 197703, (Object)this.displayFeatures(false));
        ModelAccess.setTelFeat3WayModel(this.supports3Way() ? 1 : 0);
        ModelAccess.setTelFeatAddCCModel(this.supportsAddToConference() ? 1 : 0);
        ModelAccess.setTelFeatEnhCallModel(this.supportsEnhancedCallHandling() ? 1 : 0);
        ModelAccess.setTelFeatEnhStatModel(this.supportsEnhancedCallStateInfo() ? 1 : 0);
        ModelAccess.setTelFeatRespHoldModel(this.supportsResponseAndHold() ? 1 : 0);
    }

    boolean supportsFeature(int n) {
        return (this.telFeat & n) == n;
    }

    public boolean supportsInbandRinging() {
        return this.supportsFeature(1);
    }

    boolean supports3Way() {
        return this.supportsFeature(8);
    }

    boolean supportsAddToConference() {
        return this.supportsFeature(64);
    }

    boolean supportsEnhancedCallHandling() {
        return this.supportsFeature(16);
    }

    boolean supportsCallTransferConfererence() {
        return this.supportsFeature(128);
    }

    boolean supportsEnhancedCallStateInfo() {
        return this.supportsFeature(32);
    }

    boolean supportsCallRejecting() {
        return this.supportsFeature(2);
    }

    boolean supportsResponseAndHold() {
        return this.supportsFeature(4);
    }

    String displayFeatures(boolean bl) {
        String string = bl ? ",\n\t" : ", ";
        return "Supported features: 3WayCalling " + (this.supports3Way() ? "ON" : "OFF") + string + "addToConference (CHLD=3) " + (this.supportsAddToConference() ? "ON" : "OFF") + string + "enhancedCallHandling " + (this.supportsEnhancedCallHandling() ? "ON" : "OFF") + string + "callTransferConference (CHLD=4) " + (this.supportsCallTransferConfererence() ? "ON" : "OFF") + string + "enhancedCallStateInfo " + (this.supportsEnhancedCallStateInfo() ? "ON" : "OFF") + string + "inbandRinging " + (this.supportsInbandRinging() ? "ON" : "OFF") + string + "callRejecting " + (this.supportsCallRejecting() ? "ON" : "OFF") + string + "responseAndHold " + (this.supportsResponseAndHold() ? "ON" : "OFF");
    }

    short getTelFeat() {
        return this.telFeat;
    }

    void setTelFeat(short s) {
        this.telFeat = s;
    }
}

