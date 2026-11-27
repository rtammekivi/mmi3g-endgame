/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carsuspensioncontrol;

import java.io.StringWriter;

public class AirSuspensionCapabilities {
    public int deviceInfo;
    public int modelInfo;
    public int trailermode;
    public int carJackMode;
    public int loadingMode;
    public int profileHighMode1;
    public int profileHighMode2;
    public int profileSportMode1;
    public int profileSportMode2;
    public int profileDynamicMode;
    public int profileComfortMode;
    public int profileAutomaticMode;
    public int profileDRC1;
    public int profileDRC2;
    public int profileDRC3;

    public AirSuspensionCapabilities() {
        this.deviceInfo = 0;
        this.modelInfo = 0;
        this.trailermode = 0;
        this.carJackMode = 0;
        this.loadingMode = 0;
        this.profileHighMode1 = 0;
        this.profileHighMode2 = 0;
        this.profileSportMode1 = 0;
        this.profileSportMode2 = 0;
        this.profileDynamicMode = 0;
        this.profileComfortMode = 0;
        this.profileAutomaticMode = 0;
        this.profileDRC1 = 0;
        this.profileDRC2 = 0;
        this.profileDRC3 = 0;
    }

    public AirSuspensionCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12, int n13, int n14, int n15) {
        this.deviceInfo = n;
        this.modelInfo = n2;
        this.trailermode = n3;
        this.carJackMode = n4;
        this.loadingMode = n5;
        this.profileHighMode1 = n6;
        this.profileHighMode2 = n7;
        this.profileSportMode1 = n8;
        this.profileSportMode2 = n9;
        this.profileDynamicMode = n10;
        this.profileComfortMode = n11;
        this.profileAutomaticMode = n12;
        this.profileDRC1 = n13;
        this.profileDRC2 = n14;
        this.profileDRC3 = n15;
    }

    public int getDeviceInfo() {
        return this.deviceInfo;
    }

    public int getModelInfo() {
        return this.modelInfo;
    }

    public int getTrailermode() {
        return this.trailermode;
    }

    public int getCarJackMode() {
        return this.carJackMode;
    }

    public int getLoadingMode() {
        return this.loadingMode;
    }

    public int getProfileHighMode1() {
        return this.profileHighMode1;
    }

    public int getProfileHighMode2() {
        return this.profileHighMode2;
    }

    public int getProfileSportMode1() {
        return this.profileSportMode1;
    }

    public int getProfileSportMode2() {
        return this.profileSportMode2;
    }

    public int getProfileDynamicMode() {
        return this.profileDynamicMode;
    }

    public int getProfileComfortMode() {
        return this.profileComfortMode;
    }

    public int getProfileAutomaticMode() {
        return this.profileAutomaticMode;
    }

    public int getProfileDRC1() {
        return this.profileDRC1;
    }

    public int getProfileDRC2() {
        return this.profileDRC2;
    }

    public int getProfileDRC3() {
        return this.profileDRC3;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("AirSuspensionCapabilities(");
        stringWriter.write(String.valueOf(this.deviceInfo));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.modelInfo));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.trailermode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.carJackMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.loadingMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileHighMode1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileHighMode2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileSportMode1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileSportMode2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileDynamicMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileComfortMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileAutomaticMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileDRC1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileDRC2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.profileDRC3));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

