/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.bluetooth;

import java.io.StringWriter;

public class DiscoveredDevice {
    public String deviceName;
    public String deviceAddress;
    public String deviceClass;
    public int[] ServiceList;

    public DiscoveredDevice() {
        this.deviceName = null;
        this.deviceAddress = null;
        this.deviceClass = null;
        this.ServiceList = null;
    }

    public DiscoveredDevice(String string, String string2, String string3, int[] nArray) {
        this.deviceName = string;
        this.deviceAddress = string2;
        this.deviceClass = string3;
        this.ServiceList = nArray;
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

    public int[] getServiceList() {
        return this.ServiceList;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DiscoveredDevice(");
        stringWriter.write(this.deviceName);
        stringWriter.write(",");
        stringWriter.write(this.deviceAddress);
        stringWriter.write(",");
        stringWriter.write(this.deviceClass);
        stringWriter.write(",");
        if (null == this.ServiceList) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.ServiceList.length; ++i) {
                stringWriter.write(String.valueOf(this.ServiceList[i]));
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

