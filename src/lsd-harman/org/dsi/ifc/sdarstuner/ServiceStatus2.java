/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sdarstuner;

import java.io.StringWriter;

public class ServiceStatus2 {
    public int AudioStatus;
    public int AntennaStatus;
    public int ListUpdateStatus;
    public short ListUpdatePercentage;
    public int Subsription;
    public int DataUpdateStatus;
    public int DataSubsription;

    public ServiceStatus2() {
        this.AudioStatus = 0;
        this.AntennaStatus = 0;
        this.ListUpdateStatus = 0;
        this.ListUpdatePercentage = 0;
        this.Subsription = 0;
        this.DataUpdateStatus = 0;
        this.DataSubsription = 0;
    }

    public ServiceStatus2(int n, int n2, int n3, short s, int n4, int n5, int n6) {
        this.AudioStatus = n;
        this.AntennaStatus = n2;
        this.ListUpdateStatus = n3;
        this.ListUpdatePercentage = s;
        this.Subsription = n4;
        this.DataUpdateStatus = n5;
        this.DataSubsription = n6;
    }

    public int getAudioStatus() {
        return this.AudioStatus;
    }

    public int getAntennaStatus() {
        return this.AntennaStatus;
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

    public int getDataUpdateStatus() {
        return this.DataUpdateStatus;
    }

    public int getDataSubsription() {
        return this.DataSubsription;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ServiceStatus2(");
        stringWriter.write(String.valueOf(this.AudioStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.AntennaStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ListUpdateStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ListUpdatePercentage));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Subsription));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.DataUpdateStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.DataSubsription));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

