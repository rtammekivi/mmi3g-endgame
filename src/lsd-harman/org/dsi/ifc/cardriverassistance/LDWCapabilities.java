/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.cardriverassistance;

import java.io.StringWriter;

public class LDWCapabilities {
    public int system;
    public int warningTime;
    public int steeringWheelVibration;
    public int hCASteeringWheelVibration;
    public int hCASteeringWheelIntervention;
    public int device;

    public LDWCapabilities() {
        this.system = 0;
        this.warningTime = 0;
        this.steeringWheelVibration = 0;
        this.hCASteeringWheelVibration = 0;
        this.hCASteeringWheelIntervention = 0;
        this.device = 0;
    }

    public LDWCapabilities(int n, int n2, int n3, int n4, int n5, int n6) {
        this.system = n;
        this.warningTime = n2;
        this.steeringWheelVibration = n3;
        this.hCASteeringWheelVibration = n4;
        this.hCASteeringWheelIntervention = n5;
        this.device = n6;
    }

    public int getSystem() {
        return this.system;
    }

    public int getWarningTime() {
        return this.warningTime;
    }

    public int getSteeringWheelVibration() {
        return this.steeringWheelVibration;
    }

    public int getHCASteeringWheelVibration() {
        return this.hCASteeringWheelVibration;
    }

    public int getHCASteeringWheelIntervention() {
        return this.hCASteeringWheelIntervention;
    }

    public int getDevice() {
        return this.device;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("LDWCapabilities(");
        stringWriter.write(String.valueOf(this.system));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.warningTime));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.steeringWheelVibration));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hCASteeringWheelVibration));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hCASteeringWheelIntervention));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.device));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

