/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.diaghmiattribs;

import java.io.StringWriter;

public class UnitTypes {
    public int temperatureUnit;
    public int distanceSpeedUnit;
    public int pressureUnit;
    public int volumeUnit;
    public int clockFormat;
    public int dateFormat;
    public int consumptionUnit;

    public UnitTypes() {
        this.temperatureUnit = 0;
        this.distanceSpeedUnit = 0;
        this.pressureUnit = 0;
        this.volumeUnit = 0;
        this.clockFormat = 0;
        this.dateFormat = 0;
        this.consumptionUnit = 0;
    }

    public UnitTypes(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        this.temperatureUnit = n;
        this.distanceSpeedUnit = n2;
        this.pressureUnit = n3;
        this.volumeUnit = n4;
        this.clockFormat = n5;
        this.dateFormat = n6;
        this.consumptionUnit = n7;
    }

    public int getTemperatureUnit() {
        return this.temperatureUnit;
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

    public int getClockFormat() {
        return this.clockFormat;
    }

    public int getDateFormat() {
        return this.dateFormat;
    }

    public int getConsumptionUnit() {
        return this.consumptionUnit;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("UnitTypes(");
        stringWriter.write(String.valueOf(this.temperatureUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.distanceSpeedUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.pressureUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.volumeUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clockFormat));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.dateFormat));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.consumptionUnit));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

