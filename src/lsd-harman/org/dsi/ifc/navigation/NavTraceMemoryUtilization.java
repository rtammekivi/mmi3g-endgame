/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class NavTraceMemoryUtilization {
    public long firstTrackpoint;
    public long numberOfTrackpoints;
    public short utilization;
    public int recordingDistance;
    public int remainingDistance;
    public int remainingTime;

    public NavTraceMemoryUtilization() {
        this.firstTrackpoint = 0L;
        this.numberOfTrackpoints = 0L;
        this.utilization = 0;
        this.recordingDistance = 0;
        this.remainingDistance = 0;
        this.remainingTime = 0;
    }

    public NavTraceMemoryUtilization(long l, long l2, short s, int n, int n2, int n3) {
        this.firstTrackpoint = l;
        this.numberOfTrackpoints = l2;
        this.utilization = s;
        this.recordingDistance = n;
        this.remainingDistance = n2;
        this.remainingTime = n3;
    }

    public long getFirstTrackpoint() {
        return this.firstTrackpoint;
    }

    public long getNumberOfTrackpoints() {
        return this.numberOfTrackpoints;
    }

    public short getUtilization() {
        return this.utilization;
    }

    public int getRecordingDistance() {
        return this.recordingDistance;
    }

    public int getRemainingDistance() {
        return this.remainingDistance;
    }

    public int getRemainingTime() {
        return this.remainingTime;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NavTraceMemoryUtilization(");
        stringWriter.write(String.valueOf(this.firstTrackpoint));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.numberOfTrackpoints));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.utilization));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.recordingDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.remainingDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.remainingTime));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

