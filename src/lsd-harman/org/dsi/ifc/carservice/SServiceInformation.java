/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carservice;

import java.io.StringWriter;

public class SServiceInformation {
    public int statusServiceDistance;
    public boolean distanceUnit;
    public int serviceDistance;
    public int statusServiceTime;
    public int serviceTime;

    public SServiceInformation() {
        this.statusServiceDistance = 0;
        this.distanceUnit = false;
        this.serviceDistance = 0;
        this.statusServiceTime = 0;
        this.serviceTime = 0;
    }

    public SServiceInformation(int n, boolean bl, int n2, int n3, int n4) {
        this.statusServiceDistance = n;
        this.distanceUnit = bl;
        this.serviceDistance = n2;
        this.statusServiceTime = n3;
        this.serviceTime = n4;
    }

    public int getStatusServiceDistance() {
        return this.statusServiceDistance;
    }

    public boolean isDistanceUnit() {
        return this.distanceUnit;
    }

    public int getServiceDistance() {
        return this.serviceDistance;
    }

    public int getStatusServiceTime() {
        return this.statusServiceTime;
    }

    public int getServiceTime() {
        return this.serviceTime;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SServiceInformation(");
        stringWriter.write(String.valueOf(this.statusServiceDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.distanceUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.serviceDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.statusServiceTime));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.serviceTime));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

