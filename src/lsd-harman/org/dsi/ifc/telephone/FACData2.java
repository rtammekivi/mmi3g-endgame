/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class FACData2 {
    public int telFACStatus;
    public int telFacility;
    public short telClass;

    public FACData2() {
        this.telFACStatus = 0;
        this.telFacility = 0;
        this.telClass = 0;
    }

    public FACData2(int n, int n2, short s) {
        this.telFACStatus = n;
        this.telFacility = n2;
        this.telClass = s;
    }

    public int getTelFACStatus() {
        return this.telFACStatus;
    }

    public int getTelFacility() {
        return this.telFacility;
    }

    public short getTelClass() {
        return this.telClass;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("FACData2(");
        stringWriter.write(String.valueOf(this.telFACStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telFacility));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telClass));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

