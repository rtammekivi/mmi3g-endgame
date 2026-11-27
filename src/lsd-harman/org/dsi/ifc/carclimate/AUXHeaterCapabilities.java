/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;

public class AUXHeaterCapabilities {
    public int auxHeater;
    public int auxVentilation;
    public int operationTime;
    public int timer;
    public int enginePreHeater;
    public int heater;
    public int quickheater;

    public AUXHeaterCapabilities() {
        this.auxHeater = 0;
        this.auxVentilation = 0;
        this.operationTime = 0;
        this.timer = 0;
        this.enginePreHeater = 0;
        this.heater = 0;
        this.quickheater = 0;
    }

    public AUXHeaterCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        this.auxHeater = n;
        this.auxVentilation = n2;
        this.operationTime = n3;
        this.timer = n4;
        this.enginePreHeater = n5;
        this.heater = n6;
        this.quickheater = n7;
    }

    public int getAuxHeater() {
        return this.auxHeater;
    }

    public int getAuxVentilation() {
        return this.auxVentilation;
    }

    public int getOperationTime() {
        return this.operationTime;
    }

    public int getTimer() {
        return this.timer;
    }

    public int getEnginePreHeater() {
        return this.enginePreHeater;
    }

    public int getHeater() {
        return this.heater;
    }

    public int getQuickheater() {
        return this.quickheater;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("AUXHeaterCapabilities(");
        stringWriter.write(String.valueOf(this.auxHeater));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.auxVentilation));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.operationTime));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timer));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.enginePreHeater));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.heater));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.quickheater));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

