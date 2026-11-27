/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.cardriverassistance;

import java.io.StringWriter;

public class ACCCapabilities {
    public int gongVolume;
    public int timegap;
    public int drivingProgram;
    public boolean engineFlag;

    public ACCCapabilities() {
        this.gongVolume = 0;
        this.timegap = 0;
        this.drivingProgram = 0;
        this.engineFlag = false;
    }

    public ACCCapabilities(int n, int n2, int n3, boolean bl) {
        this.gongVolume = n;
        this.timegap = n2;
        this.drivingProgram = n3;
        this.engineFlag = bl;
    }

    public int getGongVolume() {
        return this.gongVolume;
    }

    public int getTimegap() {
        return this.timegap;
    }

    public int getDrivingProgram() {
        return this.drivingProgram;
    }

    public boolean isEngineFlag() {
        return this.engineFlag;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ACCCapabilities(");
        stringWriter.write(String.valueOf(this.gongVolume));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timegap));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.drivingProgram));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.engineFlag));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

