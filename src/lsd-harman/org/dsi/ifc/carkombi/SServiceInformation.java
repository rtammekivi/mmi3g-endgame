/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SServiceInformation {
    public int statusServiceDistance;
    public int distanceUnit;
    public long serviceDistance;
    public int statusServiceTime;
    public long serviceTime;

    public SServiceInformation() {
        this.statusServiceDistance = 0;
        this.distanceUnit = 0;
        this.serviceDistance = 0L;
        this.statusServiceTime = 0;
        this.serviceTime = 0L;
    }

    public SServiceInformation(int n, int n2, long l, int n3, long l2) {
        this.statusServiceDistance = n;
        this.distanceUnit = n2;
        this.serviceDistance = l;
        this.statusServiceTime = n3;
        this.serviceTime = l2;
    }

    public int getStatusServiceDistance() {
        return this.statusServiceDistance;
    }

    public int getDistanceUnit() {
        return this.distanceUnit;
    }

    public long getServiceDistance() {
        return this.serviceDistance;
    }

    public int getStatusServiceTime() {
        return this.statusServiceTime;
    }

    public long getServiceTime() {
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

