/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class RDKCurrentTemperatures {
    public int frontLeftTire;
    public int frontRightTire;
    public int rearLeftTire;
    public int rearRightTire;
    public int spareWheel;
    public int tempUnit;

    public RDKCurrentTemperatures() {
        this.frontLeftTire = 0;
        this.frontRightTire = 0;
        this.rearLeftTire = 0;
        this.rearRightTire = 0;
        this.spareWheel = 0;
        this.tempUnit = 0;
    }

    public RDKCurrentTemperatures(int n, int n2, int n3, int n4, int n5, int n6) {
        this.frontLeftTire = n;
        this.frontRightTire = n2;
        this.rearLeftTire = n3;
        this.rearRightTire = n4;
        this.spareWheel = n5;
        this.tempUnit = n6;
    }

    public int getFrontLeftTire() {
        return this.frontLeftTire;
    }

    public int getFrontRightTire() {
        return this.frontRightTire;
    }

    public int getRearLeftTire() {
        return this.rearLeftTire;
    }

    public int getRearRightTire() {
        return this.rearRightTire;
    }

    public int getSpareWheel() {
        return this.spareWheel;
    }

    public int getTempUnit() {
        return this.tempUnit;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RDKCurrentTemperatures(");
        stringWriter.write(String.valueOf(this.frontLeftTire));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.frontRightTire));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearLeftTire));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearRightTire));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.spareWheel));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.tempUnit));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

