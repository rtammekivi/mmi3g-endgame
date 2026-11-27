/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;

public class ACConfiguration {
    public int vendor;
    public int numberOfZones;
    public boolean externalDisplay;

    public ACConfiguration() {
        this.vendor = 0;
        this.numberOfZones = 0;
        this.externalDisplay = false;
    }

    public ACConfiguration(int n, int n2, boolean bl) {
        this.vendor = n;
        this.numberOfZones = n2;
        this.externalDisplay = bl;
    }

    public int getVendor() {
        return this.vendor;
    }

    public int getNumberOfZones() {
        return this.numberOfZones;
    }

    public boolean isExternalDisplay() {
        return this.externalDisplay;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ACConfiguration(");
        stringWriter.write(String.valueOf(this.vendor));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.numberOfZones));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.externalDisplay));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

