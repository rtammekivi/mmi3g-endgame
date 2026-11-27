/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.swdlprogress;

import java.io.StringWriter;

public class GeneralProgress {
    public short currentStage;
    public short maxStage;
    public short finishedDevicesWithoutError;
    public short updatingDevices;
    public short unavailableDevices;
    public short finishedDevicesWithError;
    public short activeDevices;

    public GeneralProgress() {
        this.currentStage = 0;
        this.maxStage = 0;
        this.finishedDevicesWithoutError = 0;
        this.updatingDevices = 0;
        this.unavailableDevices = 0;
        this.finishedDevicesWithError = 0;
        this.activeDevices = 0;
    }

    public GeneralProgress(short s, short s2, short s3, short s4, short s5, short s6, short s7) {
        this.currentStage = s;
        this.maxStage = s2;
        this.finishedDevicesWithoutError = s3;
        this.updatingDevices = s4;
        this.unavailableDevices = s5;
        this.finishedDevicesWithError = s6;
        this.activeDevices = s7;
    }

    public short getCurrentStage() {
        return this.currentStage;
    }

    public short getMaxStage() {
        return this.maxStage;
    }

    public short getFinishedDevicesWithoutError() {
        return this.finishedDevicesWithoutError;
    }

    public short getUpdatingDevices() {
        return this.updatingDevices;
    }

    public short getUnavailableDevices() {
        return this.unavailableDevices;
    }

    public short getFinishedDevicesWithError() {
        return this.finishedDevicesWithError;
    }

    public short getActiveDevices() {
        return this.activeDevices;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("GeneralProgress(");
        stringWriter.write(String.valueOf(this.currentStage));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.maxStage));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.finishedDevicesWithoutError));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.updatingDevices));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.unavailableDevices));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.finishedDevicesWithError));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.activeDevices));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

