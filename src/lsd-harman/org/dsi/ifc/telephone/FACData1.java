/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class FACData1 {
    public int telFACMode;
    public int telFacility;
    public String telFACPwd;
    public short telClass;

    public FACData1() {
        this.telFACMode = 0;
        this.telFacility = 0;
        this.telFACPwd = null;
        this.telClass = 0;
    }

    public FACData1(int n, int n2, String string, short s) {
        this.telFACMode = n;
        this.telFacility = n2;
        this.telFACPwd = string;
        this.telClass = s;
    }

    public int getTelFACMode() {
        return this.telFACMode;
    }

    public int getTelFacility() {
        return this.telFacility;
    }

    public String getTelFACPwd() {
        return this.telFACPwd;
    }

    public short getTelClass() {
        return this.telClass;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("FACData1(");
        stringWriter.write(String.valueOf(this.telFACMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telFacility));
        stringWriter.write(",");
        stringWriter.write(this.telFACPwd);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telClass));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

