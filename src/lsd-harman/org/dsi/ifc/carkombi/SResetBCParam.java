/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SResetBCParam {
    public boolean drivingDistance1;
    public boolean currentConsumption1;
    public boolean averageConsumption1;
    public boolean averageSpeed1;
    public boolean displayDistance1;
    public boolean drivingTime1;
    public boolean averageConsumption2;
    public boolean averageSpeed2;
    public boolean displayDistance2;
    public boolean drivingTime2;
    public boolean drivingDistance2;
    public boolean currentConsumption2;

    public SResetBCParam() {
        this.drivingDistance1 = false;
        this.currentConsumption1 = false;
        this.averageConsumption1 = false;
        this.averageSpeed1 = false;
        this.displayDistance1 = false;
        this.drivingTime1 = false;
        this.averageConsumption2 = false;
        this.averageSpeed2 = false;
        this.displayDistance2 = false;
        this.drivingTime2 = false;
        this.drivingDistance2 = false;
        this.currentConsumption2 = false;
    }

    public SResetBCParam(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12) {
        this.drivingDistance1 = bl;
        this.currentConsumption1 = bl2;
        this.averageConsumption1 = bl3;
        this.averageSpeed1 = bl4;
        this.displayDistance1 = bl5;
        this.drivingTime1 = bl6;
        this.averageConsumption2 = bl7;
        this.averageSpeed2 = bl8;
        this.displayDistance2 = bl9;
        this.drivingTime2 = bl10;
        this.drivingDistance2 = bl11;
        this.currentConsumption2 = bl12;
    }

    public boolean isDrivingDistance1() {
        return this.drivingDistance1;
    }

    public boolean isCurrentConsumption1() {
        return this.currentConsumption1;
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

    public boolean isDrivingDistance2() {
        return this.drivingDistance2;
    }

    public boolean isCurrentConsumption2() {
        return this.currentConsumption2;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SResetBCParam(");
        stringWriter.write(String.valueOf(this.drivingDistance1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.currentConsumption1));
        stringWriter.write(",");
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
        stringWriter.write(String.valueOf(this.drivingDistance2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.currentConsumption2));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

