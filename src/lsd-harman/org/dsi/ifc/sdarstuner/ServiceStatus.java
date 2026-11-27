/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sdarstuner;

import java.io.StringWriter;

public class ServiceStatus {
    public int AudioStatus;
    public int SignalStatus;
    public int ListUpdateStatus;
    public short ListUpdatePercentage;
    public int Subsription;

    public ServiceStatus() {
        this.AudioStatus = 0;
        this.SignalStatus = 0;
        this.ListUpdateStatus = 0;
        this.ListUpdatePercentage = 0;
        this.Subsription = 0;
    }

    public ServiceStatus(int n, int n2, int n3, short s, int n4) {
        this.AudioStatus = n;
        this.SignalStatus = n2;
        this.ListUpdateStatus = n3;
        this.ListUpdatePercentage = s;
        this.Subsription = n4;
    }

    public int getAudioStatus() {
        return this.AudioStatus;
    }

    public int getSignalStatus() {
        return this.SignalStatus;
    }

    public int getListUpdateStatus() {
        return this.ListUpdateStatus;
    }

    public short getListUpdatePercentage() {
        return this.ListUpdatePercentage;
    }

    public int getSubsription() {
        return this.Subsription;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ServiceStatus(");
        stringWriter.write(String.valueOf(this.AudioStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SignalStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ListUpdateStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ListUpdatePercentage));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Subsription));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

