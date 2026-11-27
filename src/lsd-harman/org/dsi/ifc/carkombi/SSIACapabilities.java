/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SSIACapabilities {
    public int serviceDistance;
    public int serviceTime;
    public int oilDistance;
    public int oilTime;
    public int oilReset;
    public boolean sIAType;

    public SSIACapabilities() {
        this.serviceDistance = 0;
        this.serviceTime = 0;
        this.oilDistance = 0;
        this.oilTime = 0;
        this.oilReset = 0;
        this.sIAType = false;
    }

    public SSIACapabilities(int n, int n2, int n3, int n4, int n5, boolean bl) {
        this.serviceDistance = n;
        this.serviceTime = n2;
        this.oilDistance = n3;
        this.oilTime = n4;
        this.oilReset = n5;
        this.sIAType = bl;
    }

    public int getServiceDistance() {
        return this.serviceDistance;
    }

    public int getServiceTime() {
        return this.serviceTime;
    }

    public int getOilDistance() {
        return this.oilDistance;
    }

    public int getOilTime() {
        return this.oilTime;
    }

    public int getOilReset() {
        return this.oilReset;
    }

    public boolean isSIAType() {
        return this.sIAType;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SSIACapabilities(");
        stringWriter.write(String.valueOf(this.serviceDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.serviceTime));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilTime));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oilReset));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.sIAType));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

