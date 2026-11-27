/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.bluetooth;

import java.io.StringWriter;

public class PasskeyStateStruct {
    public int btPasskeyState;
    public String btDeviceAddress;
    public String btDeviceName;
    public String btPasskey;

    public PasskeyStateStruct() {
        this.btPasskeyState = 0;
        this.btDeviceAddress = null;
        this.btDeviceName = null;
        this.btPasskey = null;
    }

    public PasskeyStateStruct(int n, String string, String string2, String string3) {
        this.btPasskeyState = n;
        this.btDeviceAddress = string;
        this.btDeviceName = string2;
        this.btPasskey = string3;
    }

    public int getBtPasskeyState() {
        return this.btPasskeyState;
    }

    public String getBtDeviceAddress() {
        return this.btDeviceAddress;
    }

    public String getBtDeviceName() {
        return this.btDeviceName;
    }

    public String getBtPasskey() {
        return this.btPasskey;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("PasskeyStateStruct(");
        stringWriter.write(String.valueOf(this.btPasskeyState));
        stringWriter.write(",");
        stringWriter.write(this.btDeviceAddress);
        stringWriter.write(",");
        stringWriter.write(this.btDeviceName);
        stringWriter.write(",");
        stringWriter.write(this.btPasskey);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

