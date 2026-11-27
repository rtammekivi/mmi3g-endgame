/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;
import org.dsi.ifc.navigation.SegmentID;

public class CalculatedRouteListElement {
    public long distance;
    public long eta;
    public long motorwayLength;
    public long tollLength;
    public boolean hasTunnel;
    public boolean hasFerry;
    public boolean isTimeRestricted;
    public boolean hasCarTrain;
    public boolean isSeasonalRestricted;
    public boolean needsVignette;
    public SegmentID[] segmentIDList;
    public int calculationState;

    public CalculatedRouteListElement() {
        this.distance = 0L;
        this.eta = 0L;
        this.motorwayLength = 0L;
        this.tollLength = 0L;
        this.hasTunnel = false;
        this.hasFerry = false;
        this.isTimeRestricted = false;
        this.hasCarTrain = false;
        this.isSeasonalRestricted = false;
        this.needsVignette = false;
        this.segmentIDList = null;
        this.calculationState = 0;
    }

    public CalculatedRouteListElement(long l, long l2, long l3, long l4, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, SegmentID[] segmentIDArray, int n) {
        this.distance = l;
        this.eta = l2;
        this.motorwayLength = l3;
        this.tollLength = l4;
        this.hasTunnel = bl;
        this.hasFerry = bl2;
        this.isTimeRestricted = bl3;
        this.hasCarTrain = bl4;
        this.isSeasonalRestricted = bl5;
        this.needsVignette = bl6;
        this.segmentIDList = segmentIDArray;
        this.calculationState = n;
    }

    public long getDistance() {
        return this.distance;
    }

    public long getEta() {
        return this.eta;
    }

    public long getMotorwayLength() {
        return this.motorwayLength;
    }

    public long getTollLength() {
        return this.tollLength;
    }

    public boolean isHasTunnel() {
        return this.hasTunnel;
    }

    public boolean isHasFerry() {
        return this.hasFerry;
    }

    public boolean isIsTimeRestricted() {
        return this.isTimeRestricted;
    }

    public boolean isHasCarTrain() {
        return this.hasCarTrain;
    }

    public boolean isIsSeasonalRestricted() {
        return this.isSeasonalRestricted;
    }

    public boolean isNeedsVignette() {
        return this.needsVignette;
    }

    public SegmentID[] getSegmentIDList() {
        return this.segmentIDList;
    }

    public int getCalculationState() {
        return this.calculationState;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CalculatedRouteListElement(");
        stringWriter.write(String.valueOf(this.distance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.eta));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.motorwayLength));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.tollLength));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hasTunnel));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hasFerry));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.isTimeRestricted));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hasCarTrain));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.isSeasonalRestricted));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.needsVignette));
        stringWriter.write(",");
        if (null == this.segmentIDList) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.segmentIDList.length; ++i) {
                stringWriter.write(this.segmentIDList[i].toString());
            }
        }
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.calculationState));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

