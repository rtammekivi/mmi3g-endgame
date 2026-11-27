/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.bluetooth;

import java.io.StringWriter;

public class RequestIncomingService {
    public String btDeviceName;
    public String btDeviceAddress;
    public int btServiceType;

    public RequestIncomingService() {
        this.btDeviceName = null;
        this.btDeviceAddress = null;
        this.btServiceType = 0;
    }

    public RequestIncomingService(String string, String string2, int n) {
        this.btDeviceName = string;
        this.btDeviceAddress = string2;
        this.btServiceType = n;
    }

    public String getBtDeviceName() {
        return this.btDeviceName;
    }

    public String getBtDeviceAddress() {
        return this.btDeviceAddress;
    }

    public int getBtServiceType() {
        return this.btServiceType;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RequestIncomingService(");
        stringWriter.write(this.btDeviceName);
        stringWriter.write(",");
        stringWriter.write(this.btDeviceAddress);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.btServiceType));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

