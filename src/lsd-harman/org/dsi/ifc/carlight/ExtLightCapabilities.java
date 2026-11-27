/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carlight;

import java.io.StringWriter;

public class ExtLightCapabilities {
    public int comingHome;
    public int leavingHome;
    public int switchOnSensitivity;
    public int fullBeam;
    public int dayLight;
    public int touristLight;

    public ExtLightCapabilities() {
        this.comingHome = 0;
        this.leavingHome = 0;
        this.switchOnSensitivity = 0;
        this.fullBeam = 0;
        this.dayLight = 0;
        this.touristLight = 0;
    }

    public ExtLightCapabilities(int n, int n2, int n3, int n4, int n5, int n6) {
        this.comingHome = n;
        this.leavingHome = n2;
        this.switchOnSensitivity = n3;
        this.fullBeam = n4;
        this.dayLight = n5;
        this.touristLight = n6;
    }

    public int getComingHome() {
        return this.comingHome;
    }

    public int getLeavingHome() {
        return this.leavingHome;
    }

    public int getSwitchOnSensitivity() {
        return this.switchOnSensitivity;
    }

    public int getFullBeam() {
        return this.fullBeam;
    }

    public int getDayLight() {
        return this.dayLight;
    }

    public int getTouristLight() {
        return this.touristLight;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ExtLightCapabilities(");
        stringWriter.write(String.valueOf(this.comingHome));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.leavingHome));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.switchOnSensitivity));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.fullBeam));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.dayLight));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.touristLight));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

