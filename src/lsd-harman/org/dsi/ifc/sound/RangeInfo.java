/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class RangeInfo {
    public short minRange;
    public short maxRange;

    public RangeInfo() {
        this.minRange = 0;
        this.maxRange = 0;
    }

    public RangeInfo(short s, short s2) {
        this.minRange = s;
        this.maxRange = s2;
    }

    public short getMinRange() {
        return this.minRange;
    }

    public short getMaxRange() {
        return this.maxRange;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RangeInfo(");
        stringWriter.write(String.valueOf(this.minRange));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.maxRange));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

