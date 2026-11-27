/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carservice;

import java.io.StringWriter;

public class SBrightness {
    public short clamp_58S;
    public short clamp_58D;

    public SBrightness() {
        this.clamp_58S = 0;
        this.clamp_58D = 0;
    }

    public SBrightness(short s, short s2) {
        this.clamp_58S = s;
        this.clamp_58D = s2;
    }

    public short getClamp_58S() {
        return this.clamp_58S;
    }

    public short getClamp_58D() {
        return this.clamp_58D;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SBrightness(");
        stringWriter.write(String.valueOf(this.clamp_58S));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clamp_58D));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

