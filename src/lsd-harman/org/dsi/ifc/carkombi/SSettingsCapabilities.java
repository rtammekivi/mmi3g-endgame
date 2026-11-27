/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SSettingsCapabilities {
    public int date;
    public int dateFormat;
    public int clock;
    public int clockFormat;
    public int clockSource;
    public int language;
    public int temperatureUnit;
    public int distanceUnit;
    public int distanceSpeedUnit;
    public int pressureUnit;
    public int volumeUnit;
    public int consumptionUnit;

    public SSettingsCapabilities() {
        this.date = 0;
        this.dateFormat = 0;
        this.clock = 0;
        this.clockFormat = 0;
        this.clockSource = 0;
        this.language = 0;
        this.temperatureUnit = 0;
        this.distanceUnit = 0;
        this.distanceSpeedUnit = 0;
        this.pressureUnit = 0;
        this.volumeUnit = 0;
        this.consumptionUnit = 0;
    }

    public SSettingsCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12) {
        this.date = n;
        this.dateFormat = n2;
        this.clock = n3;
        this.clockFormat = n4;
        this.clockSource = n5;
        this.language = n6;
        this.temperatureUnit = n7;
        this.distanceUnit = n8;
        this.distanceSpeedUnit = n9;
        this.pressureUnit = n10;
        this.volumeUnit = n11;
        this.consumptionUnit = n12;
    }

    public int getDate() {
        return this.date;
    }

    public int getDateFormat() {
        return this.dateFormat;
    }

    public int getClock() {
        return this.clock;
    }

    public int getClockFormat() {
        return this.clockFormat;
    }

    public int getClockSource() {
        return this.clockSource;
    }

    public int getLanguage() {
        return this.language;
    }

    public int getTemperatureUnit() {
        return this.temperatureUnit;
    }

    public int getDistanceUnit() {
        return this.distanceUnit;
    }

    public int getDistanceSpeedUnit() {
        return this.distanceSpeedUnit;
    }

    public int getPressureUnit() {
        return this.pressureUnit;
    }

    public int getVolumeUnit() {
        return this.volumeUnit;
    }

    public int getConsumptionUnit() {
        return this.consumptionUnit;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SSettingsCapabilities(");
        stringWriter.write(String.valueOf(this.date));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.dateFormat));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clock));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clockFormat));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clockSource));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.language));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.temperatureUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.distanceUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.distanceSpeedUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.pressureUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.volumeUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.consumptionUnit));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

