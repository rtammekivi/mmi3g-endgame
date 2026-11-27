/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class WiperCapabilities {
    public int servicePosition;
    public int winterPosition;
    public int tearsWiping;
    public int rearWiping;
    public int rainSensor;
    public int rainSensorConfig;

    public WiperCapabilities() {
        this.servicePosition = 0;
        this.winterPosition = 0;
        this.tearsWiping = 0;
        this.rearWiping = 0;
        this.rainSensor = 0;
        this.rainSensorConfig = 0;
    }

    public WiperCapabilities(int n, int n2, int n3, int n4, int n5, int n6) {
        this.servicePosition = n;
        this.winterPosition = n2;
        this.tearsWiping = n3;
        this.rearWiping = n4;
        this.rainSensor = n5;
        this.rainSensorConfig = n6;
    }

    public int getServicePosition() {
        return this.servicePosition;
    }

    public int getWinterPosition() {
        return this.winterPosition;
    }

    public int getTearsWiping() {
        return this.tearsWiping;
    }

    public int getRearWiping() {
        return this.rearWiping;
    }

    public int getRainSensor() {
        return this.rainSensor;
    }

    public int getRainSensorConfig() {
        return this.rainSensorConfig;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("WiperCapabilities(");
        stringWriter.write(String.valueOf(this.servicePosition));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.winterPosition));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.tearsWiping));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearWiping));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rainSensor));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rainSensorConfig));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

