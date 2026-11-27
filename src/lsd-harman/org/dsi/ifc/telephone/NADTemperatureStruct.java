/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class NADTemperatureStruct {
    public short telNADTemperature;
    public int telNADTemperatureLevel;

    public NADTemperatureStruct() {
        this.telNADTemperature = 0;
        this.telNADTemperatureLevel = 0;
    }

    public NADTemperatureStruct(short s, int n) {
        this.telNADTemperature = s;
        this.telNADTemperatureLevel = n;
    }

    public short getTelNADTemperature() {
        return this.telNADTemperature;
    }

    public int getTelNADTemperatureLevel() {
        return this.telNADTemperatureLevel;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NADTemperatureStruct(");
        stringWriter.write(String.valueOf(this.telNADTemperature));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telNADTemperatureLevel));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

