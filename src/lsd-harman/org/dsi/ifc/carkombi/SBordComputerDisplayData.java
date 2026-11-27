/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SBordComputerDisplayData {
    public boolean averageConsumption1;
    public boolean averageSpeed1;
    public boolean displayDistance1;
    public boolean drivingTime1;
    public boolean averageConsumption2;
    public boolean averageSpeed2;
    public boolean displayDistance2;
    public boolean drivingTime2;
    public boolean actualConsumption1;
    public boolean cruisingRange1;
    public boolean actualConsumption2;
    public boolean cruisingRange2;
    public boolean bCLevel;
    public boolean displayOilTemp;
    public boolean displayDigSpeed;
    public boolean displayStopWatch;

    public SBordComputerDisplayData() {
        this.averageConsumption1 = false;
        this.averageSpeed1 = false;
        this.displayDistance1 = false;
        this.drivingTime1 = false;
        this.averageConsumption2 = false;
        this.averageSpeed2 = false;
        this.displayDistance2 = false;
        this.drivingTime2 = false;
        this.actualConsumption1 = false;
        this.cruisingRange1 = false;
        this.actualConsumption2 = false;
        this.cruisingRange2 = false;
        this.bCLevel = false;
        this.displayOilTemp = false;
        this.displayDigSpeed = false;
        this.displayStopWatch = false;
    }

    public SBordComputerDisplayData(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12, boolean bl13, boolean bl14, boolean bl15, boolean bl16) {
        this.averageConsumption1 = bl;
        this.averageSpeed1 = bl2;
        this.displayDistance1 = bl3;
        this.drivingTime1 = bl4;
        this.averageConsumption2 = bl5;
        this.averageSpeed2 = bl6;
        this.displayDistance2 = bl7;
        this.drivingTime2 = bl8;
        this.actualConsumption1 = bl9;
        this.cruisingRange1 = bl10;
        this.actualConsumption2 = bl11;
        this.cruisingRange2 = bl12;
        this.bCLevel = bl13;
        this.displayOilTemp = bl14;
        this.displayDigSpeed = bl15;
        this.displayStopWatch = bl16;
    }

    public boolean isAverageConsumption1() {
        return this.averageConsumption1;
    }

    public boolean isAverageSpeed1() {
        return this.averageSpeed1;
    }

    public boolean isDisplayDistance1() {
        return this.displayDistance1;
    }

    public boolean isDrivingTime1() {
        return this.drivingTime1;
    }

    public boolean isAverageConsumption2() {
        return this.averageConsumption2;
    }

    public boolean isAverageSpeed2() {
        return this.averageSpeed2;
    }

    public boolean isDisplayDistance2() {
        return this.displayDistance2;
    }

    public boolean isDrivingTime2() {
        return this.drivingTime2;
    }

    public boolean isActualConsumption1() {
        return this.actualConsumption1;
    }

    public boolean isCruisingRange1() {
        return this.cruisingRange1;
    }

    public boolean isActualConsumption2() {
        return this.actualConsumption2;
    }

    public boolean isCruisingRange2() {
        return this.cruisingRange2;
    }

    public boolean isBCLevel() {
        return this.bCLevel;
    }

    public boolean isDisplayOilTemp() {
        return this.displayOilTemp;
    }

    public boolean isDisplayDigSpeed() {
        return this.displayDigSpeed;
    }

    public boolean isDisplayStopWatch() {
        return this.displayStopWatch;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SBordComputerDisplayData(");
        stringWriter.write(String.valueOf(this.averageConsumption1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.averageSpeed1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.displayDistance1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.drivingTime1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.averageConsumption2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.averageSpeed2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.displayDistance2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.drivingTime2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.actualConsumption1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.cruisingRange1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.actualConsumption2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.cruisingRange2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.bCLevel));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.displayOilTemp));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.displayDigSpeed));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.displayStopWatch));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

