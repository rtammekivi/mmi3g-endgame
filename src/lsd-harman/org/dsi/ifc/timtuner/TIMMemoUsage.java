/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.timtuner;

import java.io.StringWriter;

public class TIMMemoUsage {
    public short memoUsage;
    public short freeListRows;

    public TIMMemoUsage() {
        this.memoUsage = 0;
        this.freeListRows = 0;
    }

    public TIMMemoUsage(short s, short s2) {
        this.memoUsage = s;
        this.freeListRows = s2;
    }

    public short getMemoUsage() {
        return this.memoUsage;
    }

    public short getFreeListRows() {
        return this.freeListRows;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TIMMemoUsage(");
        stringWriter.write(String.valueOf(this.memoUsage));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.freeListRows));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

