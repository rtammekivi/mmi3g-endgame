/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carservice;

import java.io.StringWriter;

public class SOilLevelData {
    public short oilRefill;
    public short oilLevel;
    public boolean oilSystemActive;
    public boolean notUnderHotRunningConditions;
    public boolean congestionWarningActive;
    public boolean indicationActive;
    public boolean minWarnActive;
    public boolean sensorErrorActive;
    public boolean tiltActive;
    public boolean underFillWarninActive;
    public boolean oilLevelNotAvailable;
    public boolean oilOk;
    public boolean runningMotorActive;
    public boolean motorAltActive;
    public boolean checkOilActive;

    public SOilLevelData() {
        this.oilRefill = 0;
        this.oilLevel = 0;
        this.oilSystemActive = false;
        this.notUnderHotRunningConditions = false;
        this.congestionWarningActive = false;
        this.indicationActive = false;
        this.minWarnActive = false;
        this.sensorErrorActive = false;
        this.tiltActive = false;
        this.underFillWarninActive = false;
        this.oilLevelNotAvailable = false;
        this.oilOk = false;
        this.runningMotorActive = false;
        this.motorAltActive = false;
        this.checkOilActive = false;
    }

    public SOilLevelData(short s, short s2, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12, boolean bl13) {
        this.oilRefill = s;
        this.oilLevel = s2;
        this.oilSystemActive = bl;
        this.notUnderHotRunningConditions = bl2;
        this.congestionWarningActive = bl3;
        this.indicationActive = bl4;
        this.minWarnActive = bl5;
        this.sensorErrorActive = bl6;
        this.tiltActive = bl7;
        this.underFillWarninActive = bl8;
        this.oilLevelNotAvailable = bl9;
        this.oilOk = bl10;
        this.runningMotorActive = bl11;
        this.motorAltActive = bl12;
        this.checkOilActive = bl13;
    }

    public short getOilRefill() {
        return this.oilRefill;
    }

    public short getOilLevel() {
        return this.oilLevel;
    }

    public boolean isOilSystemActive() {
        return this.oilSystemActive;
    }

    public boolean isNotUnderHotRunningConditions() {
        return this.notUnderHotRunningConditions;
    }

    public boolean isCongestionWarningActive() {
        return this.congestionWarningActive;
    }

    public boolean isIndicationActive() {
        return this.indicationActive;
    }

    public boolean isMinWarnActive() {
        return this.minWarnActive;
    }

    public boolean isSensorErrorActive() {
        return this.sensorErrorActive;
    }

    public boolean isTiltActive() {
        return this.tiltActive;
    }

    public boolean isUnderFillWarninActive() {
        return this.underFillWarninActive;
    }

    public boolean isOilLevelNotAvailable() {
        return this.oilLevelNotAvailable;
    }

    public boolean isOilOk() {
        return this.oilOk;
    }

    public boolean isRunningMotorActive() {
        return this.runningMotorActive;
    }

    public boolean isMotorAltActive() {
        return this.motorAltActive;
    }

    public boolean isCheckOilActive() {
        return this.checkOilActive;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SOilLevelData(");
        stringWriter.write(String.valueOf(this.oilRefill));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilLevel));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilSystemActive));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.notUnderHotRunningConditions));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.congestionWarningActive));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.indicationActive));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.minWarnActive));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.sensorErrorActive));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.tiltActive));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.underFillWarninActive));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilLevelNotAvailable));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilOk));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.runningMotorActive));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.motorAltActive));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.checkOilActive));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

