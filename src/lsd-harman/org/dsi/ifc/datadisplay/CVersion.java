/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.datadisplay;

import java.io.StringWriter;

public class CVersion {
    public int manufacturer;
    public byte productionSWYear;
    public byte productionSWCW;
    public String projectDescription;
    public int country;
    public int variant;
    public int language;
    public byte interfaceMinorVersion;
    public byte interfaceMajorVersion;
    public byte frameVersionNumber;
    public byte bitmapVersionNumber;
    public int colorDepth;

    public CVersion() {
        this.manufacturer = 0;
        this.productionSWYear = 0;
        this.productionSWCW = 0;
        this.projectDescription = null;
        this.country = 0;
        this.variant = 0;
        this.language = 0;
        this.interfaceMinorVersion = 0;
        this.interfaceMajorVersion = 0;
        this.frameVersionNumber = 0;
        this.bitmapVersionNumber = 0;
        this.colorDepth = 0;
    }

    public CVersion(int n, byte by, byte by2, String string, int n2, int n3, int n4, byte by3, byte by4, byte by5, byte by6, int n5) {
        this.manufacturer = n;
        this.productionSWYear = by;
        this.productionSWCW = by2;
        this.projectDescription = string;
        this.country = n2;
        this.variant = n3;
        this.language = n4;
        this.interfaceMinorVersion = by3;
        this.interfaceMajorVersion = by4;
        this.frameVersionNumber = by5;
        this.bitmapVersionNumber = by6;
        this.colorDepth = n5;
    }

    public int getManufacturer() {
        return this.manufacturer;
    }

    public byte getProductionSWYear() {
        return this.productionSWYear;
    }

    public byte getProductionSWCW() {
        return this.productionSWCW;
    }

    public String getProjectDescription() {
        return this.projectDescription;
    }

    public int getCountry() {
        return this.country;
    }

    public int getVariant() {
        return this.variant;
    }

    public int getLanguage() {
        return this.language;
    }

    public byte getInterfaceMinorVersion() {
        return this.interfaceMinorVersion;
    }

    public byte getInterfaceMajorVersion() {
        return this.interfaceMajorVersion;
    }

    public byte getFrameVersionNumber() {
        return this.frameVersionNumber;
    }

    public byte getBitmapVersionNumber() {
        return this.bitmapVersionNumber;
    }

    public int getColorDepth() {
        return this.colorDepth;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CVersion(");
        stringWriter.write(String.valueOf(this.manufacturer));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.productionSWYear));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.productionSWCW));
        stringWriter.write(",");
        stringWriter.write(this.projectDescription);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.country));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.variant));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.language));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.interfaceMinorVersion));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.interfaceMajorVersion));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.frameVersionNumber));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.bitmapVersionNumber));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.colorDepth));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

