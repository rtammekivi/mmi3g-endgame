/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carservice;

import java.io.StringWriter;

public class SServiceCapabilities {
    public int vIN;
    public int oilLevel;
    public int batteryChargeState;
    public int aPSAudioMute;
    public int displayTurnMechnic;

    public SServiceCapabilities() {
        this.vIN = 0;
        this.oilLevel = 0;
        this.batteryChargeState = 0;
        this.aPSAudioMute = 0;
        this.displayTurnMechnic = 0;
    }

    public SServiceCapabilities(int n, int n2, int n3, int n4, int n5) {
        this.vIN = n;
        this.oilLevel = n2;
        this.batteryChargeState = n3;
        this.aPSAudioMute = n4;
        this.displayTurnMechnic = n5;
    }

    public int getVIN() {
        return this.vIN;
    }

    public int getOilLevel() {
        return this.oilLevel;
    }

    public int getBatteryChargeState() {
        return this.batteryChargeState;
    }

    public int getAPSAudioMute() {
        return this.aPSAudioMute;
    }

    public int getDisplayTurnMechnic() {
        return this.displayTurnMechnic;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SServiceCapabilities(");
        stringWriter.write(String.valueOf(this.vIN));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilLevel));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.batteryChargeState));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.aPSAudioMute));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.displayTurnMechnic));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

