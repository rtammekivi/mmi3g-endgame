/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.bluetooth;

import java.io.StringWriter;

public class TrustedDevice {
    public String deviceName;
    public String deviceAddress;
    public String deviceClass;
    public int deviceSecurity;
    public int deviceConnection;
    public int linkMode;

    public TrustedDevice() {
        this.deviceName = null;
        this.deviceAddress = null;
        this.deviceClass = null;
        this.deviceSecurity = 0;
        this.deviceConnection = 0;
        this.linkMode = 0;
    }

    public TrustedDevice(String string, String string2, String string3, int n, int n2, int n3) {
        this.deviceName = string;
        this.deviceAddress = string2;
        this.deviceClass = string3;
        this.deviceSecurity = n;
        this.deviceConnection = n2;
        this.linkMode = n3;
    }

    public String getDeviceName() {
        return this.deviceName;
    }

    public String getDeviceAddress() {
        return this.deviceAddress;
    }

    public String getDeviceClass() {
        return this.deviceClass;
    }

    public int getDeviceSecurity() {
        return this.deviceSecurity;
    }

    public int getDeviceConnection() {
        return this.deviceConnection;
    }

    public int getLinkMode() {
        return this.linkMode;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TrustedDevice(");
        stringWriter.write(this.deviceName);
        stringWriter.write(",");
        stringWriter.write(this.deviceAddress);
        stringWriter.write(",");
        stringWriter.write(this.deviceClass);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.deviceSecurity));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.deviceConnection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.linkMode));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

