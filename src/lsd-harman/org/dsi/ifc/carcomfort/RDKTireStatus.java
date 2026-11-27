/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class RDKTireStatus {
    public int frontLeftTire;
    public int frontRightTire;
    public int rearLeftTire;
    public int rearRightTire;
    public int spareWheel;

    public RDKTireStatus() {
        this.frontLeftTire = 0;
        this.frontRightTire = 0;
        this.rearLeftTire = 0;
        this.rearRightTire = 0;
        this.spareWheel = 0;
    }

    public RDKTireStatus(int n, int n2, int n3, int n4, int n5) {
        this.frontLeftTire = n;
        this.frontRightTire = n2;
        this.rearLeftTire = n3;
        this.rearRightTire = n4;
        this.spareWheel = n5;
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

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RDKTireStatus(");
        stringWriter.write(String.valueOf(this.frontLeftTire));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.frontRightTire));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearLeftTire));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearRightTire));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.spareWheel));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

