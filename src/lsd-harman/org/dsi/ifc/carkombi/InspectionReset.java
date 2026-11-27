/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class InspectionReset {
    public boolean distOilReset;
    public boolean timeOilReset;
    public boolean inspectionDistanceReset;
    public boolean inspectionTimeReset;

    public InspectionReset() {
        this.distOilReset = false;
        this.timeOilReset = false;
        this.inspectionDistanceReset = false;
        this.inspectionTimeReset = false;
    }

    public InspectionReset(boolean bl, boolean bl2, boolean bl3, boolean bl4) {
        this.distOilReset = bl;
        this.timeOilReset = bl2;
        this.inspectionDistanceReset = bl3;
        this.inspectionTimeReset = bl4;
    }

    public boolean isDistOilReset() {
        return this.distOilReset;
    }

    public boolean isTimeOilReset() {
        return this.timeOilReset;
    }

    public boolean isInspectionDistanceReset() {
        return this.inspectionDistanceReset;
    }

    public boolean isInspectionTimeReset() {
        return this.inspectionTimeReset;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("InspectionReset(");
        stringWriter.write(String.valueOf(this.distOilReset));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timeOilReset));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.inspectionDistanceReset));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.inspectionTimeReset));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

