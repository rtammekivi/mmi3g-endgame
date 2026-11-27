/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mostinfo;

import java.io.StringWriter;

public class DeviceInfoData {
    public int sourceAddress;
    public short instID;
    public short deviceInfoID;

    public DeviceInfoData() {
        this.sourceAddress = 0;
        this.instID = 0;
        this.deviceInfoID = 0;
    }

    public DeviceInfoData(int n, short s, short s2) {
        this.sourceAddress = n;
        this.instID = s;
        this.deviceInfoID = s2;
    }

    public int getSourceAddress() {
        return this.sourceAddress;
    }

    public short getInstID() {
        return this.instID;
    }

    public short getDeviceInfoID() {
        return this.deviceInfoID;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DeviceInfoData(");
        stringWriter.write(String.valueOf(this.sourceAddress));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.instID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.deviceInfoID));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

