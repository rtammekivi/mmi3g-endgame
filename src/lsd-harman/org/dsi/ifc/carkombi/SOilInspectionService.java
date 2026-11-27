/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SOilInspectionService {
    public int oilTimeInspectionStatus;
    public long oilTimeInspection;
    public int oilInspectionStatus;
    public long oilDistanceInspection;
    public int oilDistanceInspectioUnit;

    public SOilInspectionService() {
        this.oilTimeInspectionStatus = 0;
        this.oilTimeInspection = 0L;
        this.oilInspectionStatus = 0;
        this.oilDistanceInspection = 0L;
        this.oilDistanceInspectioUnit = 0;
    }

    public SOilInspectionService(int n, long l, int n2, long l2, int n3) {
        this.oilTimeInspectionStatus = n;
        this.oilTimeInspection = l;
        this.oilInspectionStatus = n2;
        this.oilDistanceInspection = l2;
        this.oilDistanceInspectioUnit = n3;
    }

    public int getOilTimeInspectionStatus() {
        return this.oilTimeInspectionStatus;
    }

    public long getOilTimeInspection() {
        return this.oilTimeInspection;
    }

    public int getOilInspectionStatus() {
        return this.oilInspectionStatus;
    }

    public long getOilDistanceInspection() {
        return this.oilDistanceInspection;
    }

    public int getOilDistanceInspectioUnit() {
        return this.oilDistanceInspectioUnit;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SOilInspectionService(");
        stringWriter.write(String.valueOf(this.oilTimeInspectionStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilTimeInspection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilInspectionStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilDistanceInspection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilDistanceInspectioUnit));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

