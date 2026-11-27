/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class CWResult {
    public int telCWStatus;
    public short telClass;

    public CWResult() {
        this.telCWStatus = 0;
        this.telClass = 0;
    }

    public CWResult(int n, short s) {
        this.telCWStatus = n;
        this.telClass = s;
    }

    public int getTelCWStatus() {
        return this.telCWStatus;
    }

    public short getTelClass() {
        return this.telClass;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CWResult(");
        stringWriter.write(String.valueOf(this.telCWStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telClass));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

