/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import java.io.StringWriter;

public class FormatStatus {
    public long deviceID;
    public long mediaID;
    public int formatStatus;

    public FormatStatus() {
        this.deviceID = 0L;
        this.mediaID = 0L;
        this.formatStatus = 0;
    }

    public FormatStatus(long l, long l2, int n) {
        this.deviceID = l;
        this.mediaID = l2;
        this.formatStatus = n;
    }

    public long getDeviceID() {
        return this.deviceID;
    }

    public long getMediaID() {
        return this.mediaID;
    }

    public int getFormatStatus() {
        return this.formatStatus;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("FormatStatus(");
        stringWriter.write(String.valueOf(this.deviceID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.mediaID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.formatStatus));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

