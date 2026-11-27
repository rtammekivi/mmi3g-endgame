/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.bluetooth;

import java.io.StringWriter;

public class TranslateElement {
    public String deviceAddress;
    public int serviceType;
    public int serviceActive;
    public String interfaceClassName;
    public String roleName;

    public TranslateElement() {
        this.deviceAddress = null;
        this.serviceType = 0;
        this.serviceActive = 0;
        this.interfaceClassName = null;
        this.roleName = null;
    }

    public TranslateElement(String string, int n, int n2, String string2, String string3) {
        this.deviceAddress = string;
        this.serviceType = n;
        this.serviceActive = n2;
        this.interfaceClassName = string2;
        this.roleName = string3;
    }

    public String getDeviceAddress() {
        return this.deviceAddress;
    }

    public int getServiceType() {
        return this.serviceType;
    }

    public int getServiceActive() {
        return this.serviceActive;
    }

    public String getInterfaceClassName() {
        return this.interfaceClassName;
    }

    public String getRoleName() {
        return this.roleName;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TranslateElement(");
        stringWriter.write(this.deviceAddress);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.serviceType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.serviceActive));
        stringWriter.write(",");
        stringWriter.write(this.interfaceClassName);
        stringWriter.write(",");
        stringWriter.write(this.roleName);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

