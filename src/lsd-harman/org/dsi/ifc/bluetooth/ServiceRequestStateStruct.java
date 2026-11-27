/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.bluetooth;

import java.io.StringWriter;

public class ServiceRequestStateStruct {
    public int btServiceRequestState;
    public String beDeviceAddress;
    public String btDeviceName;

    public ServiceRequestStateStruct() {
        this.btServiceRequestState = 0;
        this.beDeviceAddress = null;
        this.btDeviceName = null;
    }

    public ServiceRequestStateStruct(int n, String string, String string2) {
        this.btServiceRequestState = n;
        this.beDeviceAddress = string;
        this.btDeviceName = string2;
    }

    public int getBtServiceRequestState() {
        return this.btServiceRequestState;
    }

    public String getBeDeviceAddress() {
        return this.beDeviceAddress;
    }

    public String getBtDeviceName() {
        return this.btDeviceName;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ServiceRequestStateStruct(");
        stringWriter.write(String.valueOf(this.btServiceRequestState));
        stringWriter.write(",");
        stringWriter.write(this.beDeviceAddress);
        stringWriter.write(",");
        stringWriter.write(this.btDeviceName);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

