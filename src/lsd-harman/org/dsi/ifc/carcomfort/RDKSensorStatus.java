/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class RDKSensorStatus {
    public boolean frontLeftSensor;
    public boolean frontRightSensor;
    public boolean rearLeftSensor;
    public boolean rearRightSensor;
    public boolean spareWheel;

    public RDKSensorStatus() {
        this.frontLeftSensor = false;
        this.frontRightSensor = false;
        this.rearLeftSensor = false;
        this.rearRightSensor = false;
        this.spareWheel = false;
    }

    public RDKSensorStatus(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5) {
        this.frontLeftSensor = bl;
        this.frontRightSensor = bl2;
        this.rearLeftSensor = bl3;
        this.rearRightSensor = bl4;
        this.spareWheel = bl5;
    }

    public boolean isFrontLeftSensor() {
        return this.frontLeftSensor;
    }

    public boolean isFrontRightSensor() {
        return this.frontRightSensor;
    }

    public boolean isRearLeftSensor() {
        return this.rearLeftSensor;
    }

    public boolean isRearRightSensor() {
        return this.rearRightSensor;
    }

    public boolean isSpareWheel() {
        return this.spareWheel;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RDKSensorStatus(");
        stringWriter.write(String.valueOf(this.frontLeftSensor));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.frontRightSensor));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearLeftSensor));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearRightSensor));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.spareWheel));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

