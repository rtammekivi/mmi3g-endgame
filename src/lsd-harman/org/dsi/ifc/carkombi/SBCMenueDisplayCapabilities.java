/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SBCMenueDisplayCapabilities {
    public int averageConsumption1;
    public int averageSpeed1;
    public int displayDistance1;
    public int drivingTime1;
    public int averageConsumption2;
    public int averageSpeed2;
    public int displayDistance2;
    public int drivingTime2;
    public int actualConsumption1;
    public int cruisingRange1;
    public int actualConsumption2;
    public int cruisingRange2;
    public int bCLevel;
    public int displayOilTemp;
    public int displayDigSpeed;
    public int displayStopWatch;

    public SBCMenueDisplayCapabilities() {
        this.averageConsumption1 = 0;
        this.averageSpeed1 = 0;
        this.displayDistance1 = 0;
        this.drivingTime1 = 0;
        this.averageConsumption2 = 0;
        this.averageSpeed2 = 0;
        this.displayDistance2 = 0;
        this.drivingTime2 = 0;
        this.actualConsumption1 = 0;
        this.cruisingRange1 = 0;
        this.actualConsumption2 = 0;
        this.cruisingRange2 = 0;
        this.bCLevel = 0;
        this.displayOilTemp = 0;
        this.displayDigSpeed = 0;
        this.displayStopWatch = 0;
    }

    public SBCMenueDisplayCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12, int n13, int n14, int n15, int n16) {
        this.averageConsumption1 = n;
        this.averageSpeed1 = n2;
        this.displayDistance1 = n3;
        this.drivingTime1 = n4;
        this.averageConsumption2 = n5;
        this.averageSpeed2 = n6;
        this.displayDistance2 = n7;
        this.drivingTime2 = n8;
        this.actualConsumption1 = n9;
        this.cruisingRange1 = n10;
        this.actualConsumption2 = n11;
        this.cruisingRange2 = n12;
        this.bCLevel = n13;
        this.displayOilTemp = n14;
        this.displayDigSpeed = n15;
        this.displayStopWatch = n16;
    }

    public int getAverageConsumption1() {
        return this.averageConsumption1;
    }

    public int getAverageSpeed1() {
        return this.averageSpeed1;
    }

    public int getDisplayDistance1() {
        return this.displayDistance1;
    }

    public int getDrivingTime1() {
        return this.drivingTime1;
    }

    public int getAverageConsumption2() {
        return this.averageConsumption2;
    }

    public int getAverageSpeed2() {
        return this.averageSpeed2;
    }

    public int getDisplayDistance2() {
        return this.displayDistance2;
    }

    public int getDrivingTime2() {
        return this.drivingTime2;
    }

    public int getActualConsumption1() {
        return this.actualConsumption1;
    }

    public int getCruisingRange1() {
        return this.cruisingRange1;
    }

    public int getActualConsumption2() {
        return this.actualConsumption2;
    }

    public int getCruisingRange2() {
        return this.cruisingRange2;
    }

    public int getBCLevel() {
        return this.bCLevel;
    }

    public int getDisplayOilTemp() {
        return this.displayOilTemp;
    }

    public int getDisplayDigSpeed() {
        return this.displayDigSpeed;
    }

    public int getDisplayStopWatch() {
        return this.displayStopWatch;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SBCMenueDisplayCapabilities(");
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

