/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class RDKTireMask {
    public boolean frontLeftTire;
    public boolean frontRightTire;
    public boolean rearLeftTire;
    public boolean rearRightTire;
    public boolean spareWheel;

    public RDKTireMask() {
        this.frontLeftTire = false;
        this.frontRightTire = false;
        this.rearLeftTire = false;
        this.rearRightTire = false;
        this.spareWheel = false;
    }

    public RDKTireMask(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5) {
        this.frontLeftTire = bl;
        this.frontRightTire = bl2;
        this.rearLeftTire = bl3;
        this.rearRightTire = bl4;
        this.spareWheel = bl5;
    }

    public boolean isFrontLeftTire() {
        return this.frontLeftTire;
    }

    public boolean isFrontRightTire() {
        return this.frontRightTire;
    }

    public boolean isRearLeftTire() {
        return this.rearLeftTire;
    }

    public boolean isRearRightTire() {
        return this.rearRightTire;
    }

    public boolean isSpareWheel() {
        return this.spareWheel;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RDKTireMask(");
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

