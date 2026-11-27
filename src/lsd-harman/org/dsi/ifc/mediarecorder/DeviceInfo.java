/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import java.io.StringWriter;

public class DeviceInfo {
    public long deviceID;
    public int deviceType;
    public int resources;
    public int numSlots;
    public int flags;

    public DeviceInfo() {
        this.deviceID = 0L;
        this.deviceType = 0;
        this.resources = 0;
        this.numSlots = 0;
        this.flags = 0;
    }

    public DeviceInfo(long l, int n, int n2, int n3, int n4) {
        this.deviceID = l;
        this.deviceType = n;
        this.resources = n2;
        this.numSlots = n3;
        this.flags = n4;
    }

    public long getDeviceID() {
        return this.deviceID;
    }

    public int getDeviceType() {
        return this.deviceType;
    }

    public int getResources() {
        return this.resources;
    }

    public int getNumSlots() {
        return this.numSlots;
    }

    public int getFlags() {
        return this.flags;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DeviceInfo(");
        stringWriter.write(String.valueOf(this.deviceID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.deviceType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.resources));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.numSlots));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.flags));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

