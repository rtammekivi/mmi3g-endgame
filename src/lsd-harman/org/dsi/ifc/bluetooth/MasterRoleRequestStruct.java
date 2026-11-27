/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.bluetooth;

import java.io.StringWriter;

public class MasterRoleRequestStruct {
    public String DeviceAddress;
    public String DeviceName;
    public boolean Requested;

    public MasterRoleRequestStruct() {
        this.DeviceAddress = null;
        this.DeviceName = null;
        this.Requested = false;
    }

    public MasterRoleRequestStruct(String string, String string2, boolean bl) {
        this.DeviceAddress = string;
        this.DeviceName = string2;
        this.Requested = bl;
    }

    public String getDeviceAddress() {
        return this.DeviceAddress;
    }

    public String getDeviceName() {
        return this.DeviceName;
    }

    public boolean isRequested() {
        return this.Requested;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("MasterRoleRequestStruct(");
        stringWriter.write(this.DeviceAddress);
        stringWriter.write(",");
        stringWriter.write(this.DeviceName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Requested));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

