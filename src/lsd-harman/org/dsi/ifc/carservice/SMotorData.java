/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carservice;

import java.io.StringWriter;

public class SMotorData {
    public int velocity;
    public int motorRevolution;
    public boolean stopFlag;

    public SMotorData() {
        this.velocity = 0;
        this.motorRevolution = 0;
        this.stopFlag = false;
    }

    public SMotorData(int n, int n2, boolean bl) {
        this.velocity = n;
        this.motorRevolution = n2;
        this.stopFlag = bl;
    }

    public int getVelocity() {
        return this.velocity;
    }

    public int getMotorRevolution() {
        return this.motorRevolution;
    }

    public boolean isStopFlag() {
        return this.stopFlag;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SMotorData(");
        stringWriter.write(String.valueOf(this.velocity));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.motorRevolution));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.stopFlag));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

